/* The clean edition: text. See docs/CLEAN.md and text.h.
 *
 * Words are printed through the output buffer at $74A6 (20 bytes, game
 * memory: a longer word runs on over the code after it, as in the
 * original), after a space unless at the start of a line, and on a new
 * line if they do not fit. */
#include "text.h"

#include "characters.h"
#include "objects.h"
#include "parser.h"
#include "screen.h"


/* Game memory used here. */
#define IN_ACTION R_70DF     /* set while describe_action prints: articles become "the" */
#define WAIT_TEXT R_7291     /* "WAIT", typed by the idle timer */
#define OUT_BUF R_74A6       /* the word being printed */
#define OUT_BUF_LEN 20
#define DICTIONARY R_6000    /* tokens are offsets from here */
#define ACTIONS 0xAB4B       /* action records, 8 bytes each */
#define ARTICLES 0xAD2D      /* 8 tokens, picked by bits 4-6 of a noun token */
#define ARTICLES_DEFINITE 0xAD35 /* the same, on the input line and in actions */
#define COMMON_WORDS 0xAD3D  /* 32 tokens (high byte less $50) */
#define MATCHED_FIRST 0xB6DF /* set when a phrase's first word matches */
#define TOKEN_ARG 0xB6FC     /* the token control code $03 prints */
#define OBJ1_IS_PLACE 0xB6FE /* V_OBJECT1 is a location */
#define OBJ2_IS_PLACE 0xB6FF /* V_OBJECT2 is a location */
#define ARTICLE 0xB703       /* print an article before the next noun */
#define CAPITAL 0xB704       /* the next word starts a sentence */
#define IDLE_TIMER 0xB714    /* keyboard scans before WAIT is typed */
#define ACTION_FLAGS1 0xB71D /* from the action record: bytes 1 and 3 */
#define ACTION_FLAGS2 0xB71E /* bytes 5 and 7 */
#define INFLECTIONS 0xB71F   /* 8 suffixes of 4 bytes: s es ies \bies d ing */
#define ROOM_INPUT R_85B3    /* room left on the input line */
#define ROOM_WINDOW R_869B   /* room left on the text window's line */
#define MID_LINE R_86A0      /* nonzero when not at the start of a line */

/* Tokens. */
enum {
  TOK_CANNOT = 0x00EE,
  TOK_SOMEONE = 0x0AE3,
  TOK_SOMEWHERE = 0x0AEA,
  TOK_HIS = 0x0990,
  TOK_YOUR = 0x0BEA,
  TOK_IS = 0x039B,
  TOK_ARE = 0x0065,
  TOK_YOU = 0x07A8
};

/* ---------- other modules ---------- */

static void put_char(uint8_t ch) { print_char(ch); }
static void newline(void) { print_newline(); }

/* ---------- tables and lookups ---------- */

void zero_bytes(uint16_t addr, unsigned n) {
  unsigned i;
  for (i = 0; i < n; i++) mem[(uint16_t)(addr + i)] = 0;
}

uint16_t action_record(uint8_t action) { return (uint16_t)(ACTIONS + 8 * action); }

/* The flags of an action are the high nibbles of its record's bytes 1
 * and 3 (into $B71D, low and high) and 5 and 7 (into $B71E). */
uint8_t load_action_flags(uint16_t record) {
  const uint8_t *r = &mem[record];
  mem[ACTION_FLAGS2] = (uint8_t)((r[7] & 0xF0) | r[5] >> 4);
  mem[ACTION_FLAGS1] = (uint8_t)((r[3] & 0xF0) | r[1] >> 4);
  return mem[ACTION_FLAGS1];
}

/* The name of location `loc` (for a location that does not exist, the
 * original's lookup leaves its pointer as it was: here 0, so the name is
 * at 2). */
uint16_t location_name(uint8_t loc) {
  LocationRecord *l = location_record(loc);
  return (uint16_t)((l ? addr_of(l) : 0) + 2);
}

uint16_t object_name(uint8_t obj) { return (uint16_t)(object_record_addr(obj) + 8); }

/* $722E: does word a (of an action) match word b (of a phrase)? An empty
 * word matches anything; otherwise their 12-bit offsets must be equal. */
static bool word_matches(uint16_t a, uint16_t b) {
  uint16_t wa = word_at(a), wb = word_at(b);
  return wa == 0 || ((wa ^ wb) & 0x0FFF) == 0;
}

bool phrase_matches(uint16_t a, uint16_t b, bool *swapped) {
  *swapped = false;
  if (!word_matches(a, b)) return false;
  mem[MATCHED_FIRST] = 1;
  if (word_matches(a + 2, b + 2) && word_matches(a + 4, b + 4)) return true;
  *swapped = true;
  return word_matches(a + 2, b + 4) && word_matches(a + 4, b + 2);
}

/* ---------- tokens ---------- */

/* Decode the letters of dictionary entry `entry` into the output buffer
 * from `out`; returns where they end. Each byte holds a letter in its low
 * 5 bits ($00 ends the entry early); bit 7 marks the last, except that an
 * entry runs to at least 3 letters (or 4, when the 2nd is marked too). */
/* (Only a word read from garbage can be longer than the buffer's 20
 * bytes; the original's bug writes on, over its code: it is stopped at
 * the end of the buffer.) */
static bool buffer_full(uint16_t out) { return out >= OUT_BUF + OUT_BUF_LEN && !original_bugs; }

static uint16_t decode_letters(uint16_t entry, uint16_t out) {
  uint16_t p = entry;
  uint8_t n = 0;
  for (;;) {
    uint8_t b = mem[p++];
    if ((b & 0x1F) == 0 || buffer_full(out)) break;
    n++;
    mem[out++] = (uint8_t)((b & 0x1F) + 0x60);
    if (!(b & 0x80)) continue;
    if (n == 2) continue;
    if (n == 3 && (mem[(uint16_t)(p - 2)] & 0x80)) continue;
    break;
  }
  return out;
}

/* Append the entry's inflection, if it has one (bit 7 of its second
 * byte; bits 5-7 of the third pick the suffix), to the buffer at `out`. */
static uint16_t add_inflection(uint16_t entry, uint16_t out) {
  uint16_t suffix;
  int i;
  if (!(mem[(uint16_t)(entry + 1)] & 0x80)) return out;
  suffix = (uint16_t)(INFLECTIONS + ((mem[(uint16_t)(entry + 2)] & 0xE0) >> 3));
  for (i = 0; i < 4 && mem[(uint16_t)(suffix + i)] && !buffer_full(out); i++) mem[out++] = mem[(uint16_t)(suffix + i)];
  return out;
}

/* Is a token of this kind (its high nibble) printed inflected? $5x
 * never, $4x always, $1x if there is a first object, others if the actor
 * is a character (a verb agreeing with its subject). */
static bool inflected(uint8_t kind) {
  if (kind == 0x50) return false;
  if (kind == 0x40) return true;
  return mem[kind == 0x10 ? V_OBJECT1 : V_ACTOR] != 0;
}

/* Print the word in the output buffer (len letters; 0 means 256, as in
 * the original): after a space unless at the start of a line, on a new
 * line if it does not fit; with $7x tokens the next word starts a
 * sentence. */
static void print_word(uint8_t len, uint8_t kind) {
  uint8_t room;
  uint16_t p;
  unsigned n;
  bool to_input = mem[V_PRINT_TO_INPUT] != 0;
  if (to_input || mem[MID_LINE]) put_char(' ');
  room = mem[to_input ? ROOM_INPUT : ROOM_WINDOW];
  if (room < len) {
    uint8_t capital = mem[CAPITAL];
    newline();
    mem[CAPITAL] = capital;
  }
  if (kind == 0x70) mem[CAPITAL] = 1;
  p = OUT_BUF;
  n = len ? len : 256;
  while (n--) put_char(mem[p++]);
}

void print_token(uint16_t token) {
  uint8_t kind;
  uint16_t entry;
  uint16_t end;
  if ((token & 0x0FFF) == 0) return;
  kind = (token >> 8) & 0xF0;
  entry = (uint16_t)(DICTIONARY + (token & 0x0FFF));
  end = decode_letters(entry, OUT_BUF);
  if (inflected(kind)) end = add_inflection(entry, end);
  print_word((uint8_t)(end - OUT_BUF), kind);
}

/* $74BA: print the action word at `at` (its low 12 bits; inflected if
 * the actor is a character). */
static void print_action_word(uint16_t at) { print_token(word_at(at) & 0x0FFF); }

void print_article(uint16_t token) {
  uint16_t table;
  if (token & 0x8000) { /* a proper noun: a capital, except for "you" */
    if ((token & 0x0FFF) != TOK_YOU) mem[CAPITAL] = 1;
    return;
  }
  table = (mem[V_PRINT_TO_INPUT] | mem[IN_ACTION]) ? ARTICLES_DEFINITE : ARTICLES;
  print_token(word_at((uint16_t)(table + ((token >> 11) & 0x1E))));
}

void print_noun_token(uint16_t token) {
  if (mem[ARTICLE]) print_article(token);
  print_token(token & 0x0FFF);
}

/* ---------- names ---------- */

/* Print thing `id`: a location's name if `place`, else an object's. For
 * a location that does not exist, the original's lookup leaves its
 * pointer as it was: at, the message (or record) being printed, whose
 * bytes from at + 2 are then taken for the name. */
static void print_thing(uint8_t id, bool place, uint16_t at) {
  LocationRecord *l;
  if (!place) {
    print_name(object_name(id));
    return;
  }
  l = location_record(id);
  print_name((uint16_t)((l ? addr_of(l) : at) + 2));
}

void print_character(uint8_t who) {
  if (who == OBJECT_NONE)
    print_token(TOK_SOMEONE);
  else
    print_thing(who, false, 0);
}

/* $73A7, $73B4, $73C7: the actor, the first object, the second object. */
static void print_actor(void) { print_character(mem[V_ACTOR]); }
static void print_object1(uint16_t at) { print_thing(mem[V_OBJECT1], mem[OBJ1_IS_PLACE] != 0, at); }
static void print_object2(uint16_t at) { print_thing(mem[V_OBJECT2], mem[OBJ2_IS_PLACE] != 0, at); }

/* $740C, $7425, $7430: "X is", or "you are" for character 0 (X with its
 * article if `article`). */
static void print_is_are(uint8_t who, bool article) {
  mem[ARTICLE] = article;
  print_character(who);
  print_token(who ? TOK_IS : TOK_ARE);
}

/* $73FC: "his", or "your" for character 0. */
static void print_his_your(uint8_t who) { print_token(who ? TOK_HIS : TOK_YOUR); }

/* $72C3: print a character; a new line ends the sentence's capital. */
static void print_char_cr(uint8_t ch) {
  put_char(ch);
  if (ch == 0x0D) mem[CAPITAL] = 0;
}

/* ---------- messages ---------- */

typedef struct {
  const uint16_t *v; /* the arguments, in order */
  int used;
  /* For the adapters: if set, stop at the first argument code (outside
   * sub-messages) and leave its address here. */
  uint16_t *stop_at_arg;
} Args;

static uint16_t next_arg(Args *a) { return a->v ? a->v[a->used++] : 0; }

/* The end of a message: after a $3x token or code $15, '.' and a new
 * line; after a $6x token or code $14, a new line. */
static void end_message(uint8_t kind) {
  if (kind & 0x40) {
    newline();
  } else if (kind & 0x10) {
    put_char('.');
    newline();
  }
}

/* Print the message at p (codes: see text.h). */
static void run_message(uint16_t p, Args *args, bool sub) {
  for (;;) {
    uint8_t b = mem[p];
    if (b & 0x80) { /* a token; some end the message */
      uint16_t token = (uint16_t)((b & 0x7F) << 8 | mem[(uint16_t)(p + 1)]);
      uint8_t kind = b & 0x70;
      print_token(token);
      if (kind == 0x20 || kind == 0x30 || kind == 0x60) {
        end_message(kind);
        return;
      }
      p += 2;
      continue;
    }
    if (b >= 0x60) { /* a common word */
      uint16_t w = word_at((uint16_t)(COMMON_WORDS + 2 * (b - 0x60)));
      print_token((uint16_t)(w + 0x5000));
      p++;
      continue;
    }
    if (b >= 0x20) {
      print_char_cr(b);
      p++;
      continue;
    }
    if (args->stop_at_arg && !sub && (b == 0x00 || b == 0x01 || b == 0x04 || b == 0x13)) {
      *args->stop_at_arg = p;
      return;
    }
    switch (b) { /* a control code */
    case 0x00: {
  uint16_t name; /* the name at the argument's address */
      mem[ARTICLE] = 0;
      name = next_arg(args);
      if (name) print_name(name);
      break;
    }
    case 0x01: print_token(next_arg(args)); break;
    case 0x02: p += (int8_t)mem[(uint16_t)(p + 1)]; break; /* jump */
    case 0x03: print_token(word_at(TOKEN_ARG)); break;
    case 0x04:
      mem[ARTICLE] = 1;
      print_noun_token(next_arg(args));
      break;
    case 0x06:
      mem[ARTICLE] = 0;
      print_actor();
      break;
    case 0x07:
      mem[ARTICLE] = 1;
      print_object1(p);
      break;
    case 0x08: put_char(0x08); break; /* delete */
    case 0x09:
      mem[ARTICLE] = 1;
      print_object2(p);
      break;
    case 0x0B: /* a sub-message, at the offset in the next byte */
      p++;
      run_message((uint16_t)(p + (int8_t)mem[p]), args, true);
      break;
    case 0x0C: print_his_your(mem[V_ACTOR]); break;
    case 0x0D: print_char_cr(0x0D); break;
    case 0x0E: print_his_your(mem[V_OBJECT1]); break;
    case 0x10: print_is_are(mem[V_ACTOR], false); break;
    case 0x11: print_is_are(mem[V_OBJECT1], true); break;
    case 0x13: print_is_are(next_arg(args) >> 8, true); break;
    case 0x14: end_message(0x60); return;
    case 0x15: end_message(0x30); return;
    case 0x05: case 0x0A: case 0x0F: case 0x12: break; /* nothing */
    default: return; /* $16 ends; $17-$1F jumped into code in the original */
    }
    p++;
  }
}

static int message(uint16_t msg, const uint16_t *args, uint16_t *stop_at_arg) {
  Args a;
  if (!mem[V_DOING]) mem[V_DONE] = 0;
  a.v = args, a.used = 0, a.stop_at_arg = stop_at_arg;
  run_message(msg, &a, false);
  return a.used;
}

int print_message(uint16_t msg, const uint16_t *args) { return message(msg, args, NULL); }

int print_message_quoted(uint16_t msg, const uint16_t *args) {
  if (mem[V_IN_QUOTES]) mem[V_DOING] = 0;
  return print_message(msg, args);
}

void print_cannot_do_that(void) { print_message(MSG_CANNOT_DO_THAT, NULL); }

/* ---------- describing an action ---------- */

/* The sentence is built from the action record's four words (here w0-w3)
 * and its flags: "<actor> [cannot] <w3> [<w0>|somewhere] [<w1> <w2>
 * <object 1>] [<w1>/<w2> <object 2>]." on a line of its own; an action
 * that could not be done ($B6FB clear) goes on the input line. */
void describe_action(void) {
  bool done;
  uint16_t record;
  uint8_t flags;
  mem[IN_ACTION] = 1;
  mem[ARTICLE] = 0;
  done = mem[V_DONE] != 0;
  mem[V_PRINT_TO_INPUT] = !done;
  record = action_record(mem[V_ACTION]);
  if (done && mem[V_ACTOR] == YOU) newline();
  flags = load_action_flags(record);
  if (!(flags & 0x10)) {
  uint16_t word;
    print_actor();
    if (!done) print_token(TOK_CANNOT);
    print_action_word(record + 6);
    word = record;
    if (player_in_dark() && mem[V_ACTION] < 0x0B)
      print_token(TOK_SOMEWHERE); /* the player cannot see what */
    else
      print_action_word(word);
    word += 2;
    if (flags & 0x08) {
      if (flags & 0x20) print_action_word(word), word += 2;
      if (mem[ACTION_FLAGS2] & 0x80) print_action_word(word), word += 2;
      print_object1(record);
    }
    if (mem[V_OBJECT2] != OBJECT_NONE && (flags & 0x04)) {
      if (!(flags & 0x20)) print_action_word(word), word += 2;
      if (!(mem[ACTION_FLAGS2] & 0x80)) print_action_word(word), word += 2;
      print_object2(record);
    }
    put_char('.');
    newline();
  }
  mem[IN_ACTION] = 0;
}

void describe_failed_action(void) {
  mem[V_DONE] = 0;
  mem[V_DOING] = 1;
  if (!mem[V_IN_QUOTES]) describe_action();
}

/* ---------- the keyboard ---------- */

/* The idle timer counts keyboard scans down; each key gives it 500 more,
 * up to 3000 (and typing WAIT sets it to 3000). */
uint8_t input_key(uint16_t *end, uint8_t *room) {
  uint16_t timer = word_at(IDLE_TIMER);
  uint8_t key;
  while ((key = get_key()) == 0) {
  InputLine line;
  uint16_t at;
  int i;
    if (timer > plat_scan_weight()) {
      timer -= plat_scan_weight();
      continue;
    }
    /* Idle: type WAIT for the player, and ENTER. */
    line.end = *end, line.room = *room;
    clear_line(&line);
    at = line.end;
    for (i = 0; i < 4; i++) {
      mem[at] = mem[WAIT_TEXT + i];
      put_char(mem[at++]);
    }
    *end = at;
    *room = 0x7C;
    set_word_at(IDLE_TIMER, 3000);
    return 0x0D;
  }
  set_word_at(IDLE_TIMER, timer + 500u >= 3000 ? 3000 : (uint16_t)(timer + 500));
  return key;
}
