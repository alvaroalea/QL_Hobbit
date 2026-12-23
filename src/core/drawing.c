/* The location pictures: the interpreter of the picture programs (lines,
 * fills, paper paths). See drawing.h for the format; vid.h draws. */
#include "drawing.h"
#include "vid.h"

#include "characters.h"
#include "platform.h"

#include <stdlib.h>

/* Is the player's location dark? */
static bool location_is_dark(void) { return player_in_dark(); }

#ifndef PICTURE_FILES

/* ---------- the pen ----------
 * Byte arithmetic, as the original: y stops at 127 going up (bit 7 would
 * be set) and at 0 going down, x at 255 and 0. */

bool pen_up(Pen *p) {
  if ((uint8_t)(p->y + 1) & 0x80) return false;
  p->y++;
  return true;
}

bool pen_down(Pen *p) {
  if ((uint8_t)(p->y - 1) & 0x80) return false;
  p->y--;
  return true;
}

bool pen_right(Pen *p) {
  if (p->x == 0xFF) return false;
  p->x++;
  return true;
}

bool pen_left(Pen *p) {
  if (p->x == 0x00) return false;
  p->x--;
  return true;
}

/* ---------- lines ---------- */

enum { LINE_Y_MAJOR = 1, LINE_DOWN = 2, LINE_LEFT = 4 };

static bool step_x(Pen *p, uint8_t dir) { return dir & LINE_LEFT ? pen_left(p) : pen_right(p); }
static bool step_y(Pen *p, uint8_t dir) { return dir & LINE_DOWN ? pen_down(p) : pen_up(p); }

void draw_line(Pen *p, uint8_t dir, uint8_t count, uint8_t every) {
  bool y_major = dir & LINE_Y_MAJOR;
  uint8_t until_minor = every;
  do {
    vid_pic_plot(p->x, p->y, mem[V_DRAW_INK]);
    if (!(y_major ? step_y(p, dir) : step_x(p, dir))) return;
    if (--until_minor == 0) {
      if (!(y_major ? step_x(p, dir) : step_y(p, dir))) return;
      until_minor = every;
    }
  } while (--count);
}

/* ---------- flood fill ---------- */

/* The fill itself is in the machine layer (vid.h): it is what takes the
 * time. A start above the picture (no picture of the game has one) has
 * nothing to fill. */
void fill(uint8_t x, uint8_t y, uint8_t ink) {
  mem[V_DRAW_INK] = ink;
  if (y < VID_PIC_ROWS) vid_pic_fill(x, y, ink);
  mem[V_DRAW_INK] = 0;
}

/* ---------- attribute paths ----------
 * A cell is numbered 0-511 along the rows (col + 32 * row). A move off
 * the top or bottom of the picture, or past its first or last cell,
 * stays put; left and right go on along the rows. */

enum { CELL_UP, CELL_RIGHT, CELL_DOWN, CELL_LEFT };
enum { CELLS = PICTURE_COLS * PICTURE_ROWS };

static uint16_t cell_up(uint16_t cell) { return cell >= PICTURE_COLS ? cell - PICTURE_COLS : cell; }
static uint16_t cell_down(uint16_t cell) { return cell + PICTURE_COLS < CELLS ? cell + PICTURE_COLS : cell; }
static uint16_t cell_left(uint16_t cell) { return cell > 0 ? cell - 1 : cell; }
static uint16_t cell_right(uint16_t cell) { return cell + 1 < CELLS ? cell + 1 : cell; }

static uint16_t cell_move(uint16_t cell, uint8_t direction) {
  switch (direction) {
  case CELL_UP: return cell_up(cell);
  case CELL_RIGHT: return cell_right(cell);
  case CELL_DOWN: return cell_down(cell);
  default: return cell_left(cell);
  }
}

/* Paint the paper along the path at data (moves to $FF) from the cell;
 * returns the address after the $FF. */
static uint16_t paint_path(uint16_t data, uint16_t cell, uint8_t paper) {
  uint8_t b;
  while ((b = mem[data++]) != 0xFF) {
  int n;
    for (n = (b >> 2) + 1; n > 0; n--) {
      vid_pic_paint(cell % PICTURE_COLS, cell / PICTURE_COLS, paper);
      cell = cell_move(cell, b & 3);
    }
  }
  return data;
}

/* ---------- the picture ---------- */

/* Start the picture whose data is at data: its border colour and
 * attribute, both 0 in the dark. False in the dark: the picture is not
 * drawn. */
static bool begin_picture(uint16_t data) {
  bool dark = location_is_dark();
  plat_border(dark ? 0 : mem[data]);
  vid_pic_begin(dark ? 0 : mem[(uint16_t)(data + 1)]);
  return !dark;
}

enum { CMD_MOVE = 0x08, CMD_LINE = 0x80, CMD_FILL = 0x40, CMD_PAINT = 0x20 };

/* How much to read for the picture at data. Two pictures run on into the
 * next one's data, so it is always the most one can be (they end at a 0). */
uint16_t picture_length(uint16_t data) {
  return (uint16_t)(DATA_END - data) > PICTURE_MAX ? PICTURE_MAX : (uint16_t)(DATA_END - data);
}

void draw_picture(uint16_t data) {
  Pen pen;
  uint8_t cmd;
  if (!begin_picture(data)) return;
  data += 2;
  pen.x = 0x7F, pen.y = 0x3F;
  while ((cmd = mem[data++]) != 0) {
    plat_trace(AT_PICTURE_STEP, cmd); /* the next command: a host may show the picture as it is drawn */
    if (cmd == CMD_MOVE) {
      pen.x = mem[data++];
      pen.y = mem[data++];
    } else if (cmd & CMD_LINE) {
      uint8_t n = mem[data++];
      uint8_t every = (uint8_t)(((cmd >> 1 & 0x3C) | n >> 6) + 1);
      draw_line(&pen, cmd & 7, (uint8_t)((n & 0x3F) + 1), every);
    } else if (cmd & CMD_FILL) {
      uint8_t x = mem[data++];
      uint8_t y = mem[data++];
      fill(x, y, cmd & 7);
    } else if (cmd & CMD_PAINT) {
      /* The cell is given by its attribute address, high byte first; the
       * game's pictures all start inside the picture ($5800-$59FF). */
      uint16_t attr = (uint16_t)(mem[data] << 8 | mem[(uint16_t)(data + 1)]);
      data = paint_path((uint16_t)(data + 2), (uint16_t)(attr - SCREEN_ATTRS), cmd & 7);
    }
  }
}

#endif

/* The location's picture in the table, NULL if it has none. */
static const PictureEntry *find_picture(uint8_t location) {
  uint16_t at;
  for (at = PICTURE_TABLE; mem[at] != 0xFF; at += PICTURE_ENTRY_SIZE)
    if (mem[at] == location) return (const PictureEntry *)&mem[at];
  return NULL;
}

static uint16_t recoloured;
static uint8_t new_border, new_attr;

void recolour_picture(uint16_t data, uint8_t border, uint8_t attr) {
  recoloured = data;
  new_border = border;
  new_attr = attr;
}

#ifndef PICTURE_FILES
void draw_location_picture(uint8_t location) {
  uint16_t data, at;
  const PictureEntry *e;
  if (!mem[V_GRAPHICS]) {
    mem[V_PICTURE_LOC] = 0xFF;
    return;
  }
  e = find_picture(location);
  mem[V_PICTURE_LOC] = e ? location : 0xFF;
  if (!e) return;
  data = LE16(e->data);
  at = plat_picture(data, picture_length(data));
  if (data == recoloured) {
    mem[at] = new_border;
    mem[(uint16_t)(at + 1)] = new_attr;
  }
  draw_picture(at);
}

#else

/* The pictures are files (plat_show_picture): their number is the place in
 * the table, from 1; the recoloured one has a file of its own, after them. */
enum { PICTURE_RECOLOURED = 23 };

void draw_location_picture(uint8_t location) {
  const PictureEntry *e;
  if (!mem[V_GRAPHICS]) {
    mem[V_PICTURE_LOC] = 0xFF;
    return;
  }
  e = find_picture(location);
  mem[V_PICTURE_LOC] = e ? location : 0xFF;
  if (!e) return;
  plat_border(0);
  if (location_is_dark())
    vid_pic_begin(0);
  else
    plat_show_picture(LE16(e->data) == recoloured
                          ? PICTURE_RECOLOURED
                          : (int)((const uint8_t *)e - &mem[PICTURE_TABLE]) / PICTURE_ENTRY_SIZE + 1);
}

#endif
