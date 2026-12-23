/* The clean edition: the game. See docs/CLEAN.md.
 *
 * The start and the restart ($6C00, $6C27), the main loop (read a line,
 * split it into tokens, parse and carry out each sentence), the screen
 * clearing ($6FD3), and the commands of their own: QUIT, HELP, SCORE,
 * PAUSE, LOAD and SAVE ($8391-$8575).
 *
 * The random seed: the original took it from the refresh register R; here
 * it is any byte the machine gives (hardware_random_byte), and the host may
 * replace it (seed_chosen: the test machine's --seed).
 *
 * The saved game is four data blocks on tape (flag $FF, no headers):
 * the variables, the objects, the timed events and the locations. A save
 * first copies the 3 bytes at $C9E2 over the start of the variables, so
 * they are what is saved there; a load copies them back to $C9E2. */
#include "game.h"

uint8_t *mem;
int original_bugs;

#include "characters.h"
#include "executor.h"
#include "objects.h"
#include "parser.h"
#include "screen.h"
#include "text.h"

#include <string.h>
#include "vid.h"

/* ---------- the game's memory ---------- */

#define GAME_VARS 0xB6EB       /* the variables a game changes */
#define GAME_VARS_LEN 0x001D
#define GAME_OBJECTS 0xC11B
#define GAME_OBJECTS_LEN 0x0615
#define GAME_EVENTS TIMED_EVENTS /* and what follows them */
#define GAME_EVENTS_LEN 0x00BF
#define GAME_LOCATIONS 0xBA8A
#define GAME_LOCATIONS_LEN 0x05D9
#define SAVED_VARS_HEAD 0xC9E2 /* 3 bytes saved in place of the variables' first 3 */

#define LOCATION_GFX 0xCC00    /* [location][graphics data] triples */
#define FIRST_LOCATION 0x05    /* whose graphics' border and paper are reset */
#define SQUIGGLE_GFX R_6DCC    /* the line between the picture and the text */
#define FONT R_8822          /* the game's proportional font, from space */
#define BORDCR R_5C48          /* the ROM's border colour variable */

#define INPUT_LOOK R_6FF2      /* "> LOOK" and CR, typed for a new game */
#define INPUT_BUFFER R_6FF9
#define TOKENS R_709C          /* the command as tokens: 2 bytes a word, $40 bytes */
#define TOKENS_LEN 0x40
#define TOKEN_PTR 0xB6DC       /* where the parser reads tokens */
#define WORD_START 0xB6DA      /* where the last word read starts */
#define HELP_TABLE R_83CD      /* [location][message] triples */
#define YOUR_LOCATION_OBJ 0xC12B /* your location, in your object record */

/* Variables. */
#define V_PLAYER_STATE 0xB6F2
#define V_SCORE 0xB6F7         /* in tenths of a percent (word) */
#define V_B700 0xB700
#define V_DIGITS_DONE 0xB704   /* cleared after the score's digits */
#define V_MORE_SENTENCES 0xB705 /* the command has more sentences to carry out */
#define V_NEW_GAME 0xB706      /* $FF at the start: set up a new game (also the parser's) */
#define V_B716 0xB716          /* $11 when the screen is set up, $09 before each line */
#define V_869F R_869F          /* text window state */
#define V_86A0 R_86A0
#define PERCENT_BUFFER R_85B3  /* printing state, set up at the start */
#define TEXT_WINDOW R_869B

/* Messages (PrintMsg). */
#define MSG_UNKNOWN_WORD 0xAD93 /* "i do not know the word "" */
#define MSG_MASTERED 0xB454     /* "you have mastered " */
#define MSG_OF_ADVENTURE 0xB462 /* "% of this adventure" */
#define MSG_DOING_FINE 0xB467   /* "you're doing fine" */
#define MSG_START_TAPE 0xB342   /* "start tape then press any key" */
#define MSG_TAPE_RESTART 0xB357 /* "tape error - hit any key to restart program" */
#define MSG_TAPE_CONTINUE 0xB381 /* "tape error - hit any key to continue" */
#define MSG_REWIND 0xB3A4       /* "rewind and prepare tape for verification ..." */

/* Word classes (GetWord). */
enum { CLASS_QUOTE = 0x90, CLASS_COMMA = 0xA0, CLASS_STOP = 0xB0, CLASS_END = 0xC0, CLASS_UNKNOWN = 0xD0 };

static const struct {
  uint16_t start, len;
} SAVE_BLOCKS[] = {
    {GAME_VARS, GAME_VARS_LEN},
    {GAME_OBJECTS, GAME_OBJECTS_LEN},
    {GAME_EVENTS, GAME_EVENTS_LEN},
    {GAME_LOCATIONS, GAME_LOCATIONS_LEN},
};
#define NBLOCKS (sizeof SAVE_BLOCKS / sizeof SAVE_BLOCKS[0])


/* ---------- other modules' routines ---------- */

/* Find id in a table of [id][word] triples: the entry's word, or false if
 * it is not there. */
static bool table_lookup(uint16_t table, uint8_t id, uint16_t *word) {
  uint16_t e = find_entry(table, id);
  if (entry_key(e) == 0xFF) return false;
  *word = entry_word(e);
  return true;
}

/* A message, in the text window (to_input 0) or on the input line (1). */
static void say(uint16_t msg, uint8_t to_input) {
  mem[V_PRINT_TO_INPUT] = to_input;
  print_message(msg, NULL);
}

/* The next word of the input line from *at (moved past it): its class,
 * and its token (class + dictionary offset). */
static uint8_t next_word(uint16_t *at, uint16_t *token) {
  Token t = get_word(at);
  *token = (uint16_t)((t.cls << 8) + t.offset);
  return t.cls;
}

/* The next sentence from TOKEN_PTR: false if there is none to carry out.
 * (The original's ParseSentence ends with A = $B71B - 1 when there is
 * nothing left: Z, so on to Execute, if a quote is open.) */
static bool next_sentence(void) {
  switch (parse_sentence()) {
  case PARSED: return true;
  case PARSE_NOTHING: return mem[V_IN_QUOTES] == 1;
  default: return false;
  }
}

/* ---------- the start and the restart ---------- */

/* The tables a game changes (the objects, the locations, the variables,
 * the timed events) as the tape has them: read from the data again. */
static void reload_tables(void) {
  int i;
  for (i = 0; i < (int)NBLOCKS; i++) plat_reload(SAVE_BLOCKS[i].start, SAVE_BLOCKS[i].len);
}

/* Set up a new game: the tables as new, a key to start (N held for text
 * only), the printing state, nobody told anything yet, the seed, the
 * score. */
static void new_session(void) {
  uint16_t gfx;
  /* The first location's border and paper go black (the original does
   * not check that it is found: it is). */
  table_lookup(LOCATION_GFX, FIRST_LOCATION, &gfx);
  mem[gfx] = 0x00;
  mem[(uint16_t)(gfx + 1)] = 0x00;
  reload_tables();
  plat_border(0);
  mem[BORDCR] = 0x38;

  mem[V_GRAPHICS] = plat_title_wait() ? 0 : 0x08; /* N: text only */

  set_word_at(PERCENT_BUFFER + 1, 0x50E0);
  mem[PERCENT_BUFFER + 3] = 0x2B;
  set_word_at(TEXT_WINDOW + 1, 0x5020);
  mem[TEXT_WINDOW + 3] = 0x01;
  mem[PERCENT_BUFFER] = 0x20;
  mem[TEXT_WINDOW] = 0x2A;
  memset(&mem[SPEECH_SLOTS], 0, 0xC8);

  mem[V_RANDOM] = plat_random_byte();
  plat_trace(AT_SEED, mem[V_RANDOM]); /* the test machine may replace it */

  mem[V_869F] = 0;
  mem[V_86A0] = 0;
  mem[V_QUESTION] = 0;
  mem[V_B700] = 0;
  mem[V_PLAYER_STATE] = 0;
  mem[V_OUTPUT_ON] = 1;
  mem[V_DOING] = 1;
  mem[V_DIGITS_DONE] = 1;
  set_word_at(V_SCORE, 0);
}

/* $6FD3 */
void clear_screen(void) {
  plat_border(7);
  vid_clear();
}

/* Clear the screen and draw the line between the text and the input. */
static void draw_screen(void) {
  clear_screen();
  vid_font(&mem[FONT]);
  vid_squiggle(&mem[SQUIGGLE_GFX]);
}

/* ---------- the main loop ---------- */

/* "i do not know the word "..."": the word, up to a space (printed), a
 * quote or the end of the line. */
static void unknown_word(void) {
  uint16_t at;
  say(MSG_UNKNOWN_WORD, 1);
  for (at = word_at(WORD_START);; at++) {
    uint8_t ch = mem[at];
    if (ch == '\r' || ch == '"') break;
    print_char(ch);
    if (ch == ' ') break;
  }
  print_char('"');
  print_newline();
}

/* Split the input line into tokens at TOKENS (2 bytes a word, high byte
 * first: the class and dictionary offset), adding a full stop before a
 * closing quote unless one (or a comma) is there. False (after saying
 * why) for an unknown word or a quote left open. */
/* Add a token at *out. A line of more words than the tokens have room
 * for is refused (false, after "what ?"). (The original's bug writes on,
 * over PrintMsg's variables and its own code.) */
static bool put_token(uint16_t *out, uint16_t token) {
  if (*out + 2 > TOKENS + TOKENS_LEN && !original_bugs) {
    mem[V_IN_QUOTES] = 0;
    say_what();
    return false;
  }
  mem[*out] = token >> 8;
  mem[(uint16_t)(*out + 1)] = (uint8_t)token;
  *out += 2;
  return true;
}

static bool tokenize(void) {
  uint16_t at = INPUT_BUFFER, out = TOKENS;
  memset(&mem[TOKENS], 0, TOKENS_LEN);
  for (;;) {
    uint16_t token;
    uint8_t cls = next_word(&at, &token);
    if (cls == CLASS_UNKNOWN) {
      unknown_word();
      return false;
    }
    if (cls == CLASS_QUOTE && (token & 0x0FFF) == 0) { /* a quote mark */
      if (!mem[V_IN_QUOTES]) {
        mem[V_IN_QUOTES] = 1;
      } else {
  uint8_t before;
        mem[V_IN_QUOTES] = 0;
        before = mem[(uint16_t)(out - 2)] & 0xF0;
        if (before != CLASS_STOP && before != CLASS_COMMA && !put_token(&out, CLASS_STOP << 8)) return false;
      }
    }
    if (!put_token(&out, token)) return false;
    if (cls == CLASS_END) break;
  }
  if (mem[V_IN_QUOTES]) {
    mem[V_IN_QUOTES] = 0;
    say_what();
    return false;
  }
  return true;
}

/* Parse and carry out each sentence of the command in TOKENS. */
static void run_command(void) {
  set_word_at(TOKEN_PTR, TOKENS);
  do {
    if (!next_sentence()) return;
    execute_sentences();
  } while (mem[V_MORE_SENTENCES]);
}

/* Play the game set up by new_session: the screen, then (if $B706 is $FF,
 * as the clean variables have it) a new game, with "LOOK" as if typed,
 * and command after command. Never returns (a restart goes through the
 * host). */
static void play(void) {
  bool typed;
  bool repeatable;
  draw_screen();
  mem[V_B716] = 0x11;
  typed = false;
  if (mem[V_NEW_GAME] == 0xFF) {
  uint16_t at;
    new_game_characters();
    for (at = INPUT_LOOK;; at++) {
      input_line_put(mem[at]);
      if (mem[at] == '\r') break;
    }
    memcpy(&mem[INPUT_BUFFER], &mem[INPUT_LOOK + 2], 5); /* "LOOK" and CR */
    typed = true;
  }
  repeatable = true; /* the last line was taken (or there was none) */
  for (;;) {
    if (!typed) {
      mem[V_MORE_SENTENCES] = 1;
      mem[V_B716] = 0x09;
      typed = read_line();
      if (!typed) { /* nothing new: the same tokens again */
        /* A line that was refused is refused again. (The original's bug
         * runs its tokens without the checks: a quote left open crashes
         * the parser.) */
        if (!repeatable && !original_bugs) {
          say_what();
          continue;
        }
        run_command();
        continue;
      }
    }
    typed = false;
    repeatable = tokenize();
    if (repeatable) run_command();
  }
}

/* $6C27 */
void game_restart(void) {
  new_session();
  play();
}

/* $6C00 */
void game_start(void) {
  game_restart();
}


/* ---------- the commands of their own ---------- */

/* $84B9 */
void wait_for_new_key(void) {
  while (plat_key_down(AT_ALL_UP)) continue;
  plat_wait_key(AT_ANY);
}

/* $842E: the next digit of the score: '0' + *value / unit, and *value
 * keeps the remainder. (Past '9', the original goes on to ':'...) */
static uint8_t score_digit(uint16_t *value, uint16_t unit) {
  uint8_t digit = (uint8_t)('0' + *value / unit);
  *value %= unit;
  return digit;
}

/* $83F5 */
void show_score(void) {
  uint8_t tens;
  uint16_t score = word_at(V_SCORE); /* tenths of a percent */
  say(MSG_MASTERED, 0);
  tens = score_digit(&score, 100);
  if (tens != '0') print_char(tens);
  print_char(score_digit(&score, 10));
  print_char('.');
  print_char((uint8_t)('0' + score));
  mem[V_DIGITS_DONE] = 0;
  print_message(MSG_OF_ADVENTURE, NULL);
}

/* $8391 */
CommandResult cmd_quit(void) {
  show_score();
  plat_wait_key(AT_QUIT);
  return CMD_RESTART;
}

/* $83A0: only for you; when a character is told HELP, the word is
 * skipped. */
CommandResult cmd_help(void) {
  uint16_t msg;
  if (mem[V_ACTOR] != YOU) return CMD_SKIP;
  
  if (!table_lookup(HELP_TABLE, mem[YOUR_LOCATION_OBJ], &msg)) msg = MSG_DOING_FINE;
  say(msg, 1);
  return CMD_CONTINUE;
}

/* $83EF */
CommandResult cmd_score(void) {
  show_score();
  return CMD_CONTINUE;
}

/* $843A */
CommandResult cmd_pause(void) {
  plat_border(4);
  wait_for_new_key();
  while (plat_key_down(AT_PAUSE_UP)) continue;
  plat_border(7);
  return CMD_CONTINUE;
}

/* $84B3: the 3 bytes kept in place of the variables' first 3. */
static void copy3(uint16_t from, uint16_t to) { memcpy(&mem[to], &mem[from], 3); }

/* $8498: load a block; on a tape error, say so and wait for a key (the
 * game then restarts), and return false. */
static bool load_block(uint16_t start, uint16_t len) {
  if (plat_tape_block(TAPE_LOAD, start, len)) return true;
  say(MSG_TAPE_RESTART, 1);
  plat_wait_key(AT_TAPE_ERROR);
  return false;
}

/* $8451 */
CommandResult cmd_load(void) {
  size_t i;
  for (i = 0; i < NBLOCKS; i++)
    if (!load_block(SAVE_BLOCKS[i].start, SAVE_BLOCKS[i].len)) return CMD_RESTART;
  copy3(GAME_VARS, SAVED_VARS_HEAD);
  return CMD_CONTINUE;
}

/* $855A: verify a block; on an error, say so, wait for a key and return
 * false. */
static bool verify_block(uint16_t start, uint16_t len) {
  if (plat_tape_block(TAPE_VERIFY, start, len)) return true;
  say(MSG_TAPE_CONTINUE, 1);
  plat_wait_key(AT_VERIFY_ERROR);
  return false;
}

/* $84CC: save, then verify (a verify error ends it). */
CommandResult cmd_save(void) {
  size_t i;
  copy3(SAVED_VARS_HEAD, GAME_VARS);
  say(MSG_START_TAPE, 1);
  wait_for_new_key();
  for (i = 0; i < NBLOCKS; i++) plat_tape_block(TAPE_SAVE, SAVE_BLOCKS[i].start, SAVE_BLOCKS[i].len);
  print_message(MSG_REWIND, NULL);
  wait_for_new_key();
  for (i = 0; i < NBLOCKS; i++)
    if (!verify_block(SAVE_BLOCKS[i].start, SAVE_BLOCKS[i].len)) break;
  return CMD_CONTINUE;
}
