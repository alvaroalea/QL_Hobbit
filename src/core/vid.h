/* Drawing on the QL screen (mode 8, 256 x 256, 8 colours). Colours are
 * numbered as the Spectrum's: bit 2 green, bit 1 red, bit 0 blue.
 *
 * Layout: the text window is rows 0-199 (the picture, 128 rows, is drawn
 * over its top and then scrolls away with the text); the squiggle at 201;
 * the input line, 5 rows of 8, from 208. */
#ifndef HOBBIT_VID_H
#define HOBBIT_VID_H

#include "types.h"

#define VID_TEXT_ROWS 200
#define VID_SQUIGGLE_Y 201
#define VID_INPUT_Y 208
#define VID_INPUT_ROWS 5
#define VID_PIC_ROWS 128

/* The 768-byte font of the game (8 bytes a character from space). */
void vid_font(const uint8_t *font);
/* The whole screen white. */
void vid_clear(void);
/* A colour strip on the bottom 7 rows (the pause indicator). */
void vid_strip(int colour);
/* The line between the text window and the input line: 5 rows of a
 * 16-pixel pattern. */
void vid_squiggle(const uint8_t *pattern);

/* A character (6 pixels wide) on the text window's bottom row at pixel x. */
void vid_text_char(int x, uint8_t ch);
/* The text window up 8 rows, the bottom row blank. */
void vid_text_scroll(void);
/* A character (8 pixels wide) on the input line: col 0-31, row 0-4. */
void vid_input_char(int col, int row, uint8_t ch);
void vid_input_scroll_up(void);   /* rows 1-4 to 0-3, row 4 blank */
void vid_input_scroll_down(void); /* rows 0-3 to 1-4 */

/* The picture, in picture coordinates: x 0-255, y 0-127 from the bottom,
 * on cells of 8 x 8 with a paper and an ink each, as the original's. */
void vid_pic_begin(uint8_t attr); /* every cell cleared: paper bits 3-5, ink 0-2 */
int vid_pic_test(int x, int y);   /* is the point set? */
void vid_pic_plot(int x, int y, int ink);
/* Flood fill from (x, y), y < VID_PIC_ROWS, in ink. */
void vid_pic_fill(int x, int y, int ink);
void vid_pic_paint(int col, int row, int paper);

#endif
