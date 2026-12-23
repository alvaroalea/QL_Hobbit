/* The text window, the input line: the logic. See screen.h. */
#include "screen.h"
#include "vid.h"

/* Variables in the game's data (others read some of them). */
#define DRUNK 0xB700      /* after the wine: an "h" after each "s" */
#define CAPITAL 0xB704    /* nonzero: capitalise the next letter */
#define MORE_LINES 0xB716 /* lines to scroll before pausing */
#define IN_COLS R_85B3    /* input line: columns left on the row */
#define IN_CURSOR R_85B6  /* input line: the cursor character */
#define TW_LEFT R_869B    /* text window: characters left on the line */
#define TW_INDENT R_869F  /* text window: spaces to start a line with */
#define TW_LAST R_86A0    /* text window: last character printed, 0 after a new line */

int can_print(void) { return (mem[V_DOING] & mem[V_OUTPUT_ON]) != 0; }

/* ---------- the input line ---------- */

/* The column of the cursor. */
static int in_col(void) { return INPUT_ROW_CHARS - mem[IN_COLS]; }

static void input_char(uint8_t ch) { vid_input_char(in_col(), VID_INPUT_ROWS - 1, ch); }

void input_line_put(uint8_t ch) {
  plat_trace(AT_INPUT_CHAR, ch);
  if (ch == 0x08) {
    /* Rub out the cursor and step back, into the row above if need be. */
    input_char(' ');
    mem[IN_COLS]++;
    if (mem[IN_COLS] == INPUT_ROW_CHARS + 1) {
      mem[IN_COLS] = 1;
      vid_input_scroll_down();
    }
  } else {
    int new_row = ch == '\r';
    if (new_row) ch = ' '; /* rub out the cursor */
    else if (ch >= 'a' && ch <= 'z') ch &= 0x5F;
    input_char(ch);
    mem[IN_COLS]--;
    if (new_row || mem[IN_COLS] == 0) {
      mem[IN_COLS] = INPUT_ROW_CHARS;
      vid_input_scroll_up();
    }
  }
  input_char(mem[IN_CURSOR]);
}

/* ---------- the text window ---------- */

/* The pixel where the next character goes. */
static int text_x(void) { return 1 + 6 * (TEXT_LINE_CHARS - mem[TW_LEFT]); }

static void put_glyph(uint8_t ch) { vid_text_char(text_x(), ch); }

void scroll_text_window(void) { vid_text_scroll(); }

/* The end of a line: pause after MORE_LINES more lines (until a key goes
 * down or a while, then until it comes up), and scroll. */
static void end_text_line(void) {
  int wait_key_up = 1;
  mem[TW_LAST] = 0;
  if (mem[MORE_LINES] != 0) mem[MORE_LINES]--;
  else wait_key_up = plat_reader_pause();
  if (wait_key_up)
    while (plat_key_down(AT_PAUSE_HELD)) {
    }
  scroll_text_window();
  mem[TW_LEFT] = TEXT_LINE_CHARS;
}

/* A line starts with TW_INDENT spaces; capitals become small letters,
 * except the first letter after a CR or a full stop. */
void text_window_put(uint8_t ch) {
  int n;
  plat_trace(AT_WINDOW_CHAR, ch);
  if (mem[TW_LAST] == 0)
    for (n = mem[TW_INDENT]; n > 0; n--) {
      put_glyph(' ');
      mem[TW_LEFT]--;
    }
  if (ch == '\r') {
    mem[CAPITAL] = 1;
    end_text_line();
  } else if (ch == 0x08) {
    mem[TW_LEFT]++;
    put_glyph(' ');
  } else {
    if (ch >= 'A' && ch <= 'Z') ch |= 0x20;
    if (mem[CAPITAL] != 0 && ch >= 'a' && ch <= 'z') {
      ch &= ~0x20;
      mem[CAPITAL] = 0;
    }
    if (ch == '.') mem[CAPITAL]++;
    put_glyph(ch);
    mem[TW_LAST] = ch;
    if (--mem[TW_LEFT] == 0) end_text_line();
  }
}

/* After the wine, an "h" is printed after each "s". */
void print_char(uint8_t ch) {
  if (!can_print()) return;
  if (mem[V_PRINT_TO_INPUT]) {
    input_line_put(ch);
    return;
  }
  text_window_put(ch);
  if (mem[DRUNK] && (ch == 'S' || ch == 's')) text_window_put('H');
}

void print_newline(void) { print_char('\r'); }

/* ---------- waits ---------- */

void wait_key_after_picture(void) {
  plat_wait_key(AT_PICTURE_WAIT);
  plat_border(7);
}

void wait_key_after_death(void) { plat_wait_key(AT_DEATH); }
