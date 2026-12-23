/* The text window, the input line and the keys (the logic; the drawing is
 * in vid.h).
 *
 * The text window is printed on its bottom row in the game's proportional
 * font (6 pixels a character, 42 to a line) and a new line scrolls the
 * window up. The input line is 5 rows of 32 characters, printed on the
 * bottom one. */
#ifndef HOBBIT_SCREEN_H
#define HOBBIT_SCREEN_H

#include "data.h"
#include "platform.h"

#define TEXT_LINE_CHARS 42
#define INPUT_ROW_CHARS 32

/* Is printing on? (Off while a command is only being tried.) */
int can_print(void);

/* $858B: print a character, if printing is on. */
void print_char(uint8_t ch);
/* $8583 */
void print_newline(void);
/* $85B8: print on the input line (13: a new row; 8: delete). */
void input_line_put(uint8_t ch);
/* $86A1: print in the text window. */
void text_window_put(uint8_t ch);
/* $876B */
void scroll_text_window(void);

/* $8B93 */
#define get_key() plat_get_key()
/* $969A: wait for a key after a picture, then set the border white. */
void wait_key_after_picture(void);
/* $90DF */
void wait_key_after_death(void);

#endif
