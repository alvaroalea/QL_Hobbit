/* The QL screen, mode 8 (see vid.h). Portable: on the PC it draws into an
 * array, for screen dumps and tests.
 *
 * A mode 8 word holds 4 pixels: the even byte has a green bit (and a flash
 * bit) per pixel, the odd byte a red and a blue bit. Words are written
 * whole; the macros below keep the byte order on both machines. */
#include <string.h>

#include "vid.h"

#ifdef PLAT_QL
#define SCREEN ((uint8_t *)0x20000L)
#define GETW(p) (*(uint16_t *)(p))
#define PUTW(p, v) (*(uint16_t *)(p) = (uint16_t)(v))
#else
uint8_t vid_mem[32768];
#define SCREEN vid_mem
#define GETW(p) ((uint16_t)((p)[0] << 8 | (p)[1]))
#define PUTW(p, v) ((p)[0] = (uint8_t)((v) >> 8), (p)[1] = (uint8_t)(v))
#endif

#define LINE 128
#define AT(x, y) (SCREEN + (y) * LINE + ((x) >> 2) * 2)

#define WHITE 0xAAFF

/* The word bits of the pixels set in a nibble (bit 3: the leftmost). */
static const uint16_t EXPAND[16] = {
    0x0000, 0x0303, 0x0C0C, 0x0F0F, 0x3030, 0x3333, 0x3C3C, 0x3F3F,
    0xC0C0, 0xC3C3, 0xCCCC, 0xCFCF, 0xF0F0, 0xF3F3, 0xFCFC, 0xFFFF,
};
/* A word full of each colour. */
static const uint16_t COLOUR[8] = {
    0x0000, 0x0055, 0x00AA, 0x00FF, 0xAA00, 0xAA55, 0xAAAA, 0xAAFF,
};

static const uint8_t *font;

void vid_font(const uint8_t *f) { font = f; }

static void fill_rows(int y, int n, uint16_t w) {
  uint32_t two = (uint32_t)w << 16 | w;
  uint8_t *p = SCREEN + y * LINE;
  int i;
#ifdef PLAT_QL
  uint32_t *q = (uint32_t *)p;
  for (i = n * (LINE / 4); i > 0; i--) *q++ = two;
#else
  (void)two;
  for (i = 0; i < n * LINE; i += 2) PUTW(p + i, w);
#endif
}

/* n rows from row `from` to row `to` (to may overlap from either way). */
static void copy_rows(int to, int from, int n) {
  memmove(SCREEN + to * LINE, SCREEN + from * LINE, (size_t)n * LINE);
}

void vid_clear(void) { fill_rows(0, 256, WHITE); }

void vid_strip(int colour) { fill_rows(249, 7, COLOUR[colour & 7]); }

void vid_squiggle(const uint8_t *pattern) {
  int line, i;
  for (line = 0; line < 5; line++) {
    uint8_t *p = SCREEN + (VID_SQUIGGLE_Y + line) * LINE;
    uint8_t a = pattern[2 * line], b = pattern[2 * line + 1];
    for (i = 0; i < 16; i++, p += 8) {
      PUTW(p, WHITE & ~EXPAND[a >> 4]);
      PUTW(p + 2, WHITE & ~EXPAND[a & 15]);
      PUTW(p + 4, WHITE & ~EXPAND[b >> 4]);
      PUTW(p + 6, WHITE & ~EXPAND[b & 15]);
    }
  }
}

static const uint8_t *glyph_of(uint8_t ch) {
  if (ch < 0x20 || ch > 0x7F) ch = 0x20;
  return font + (ch - 0x20) * 8;
}

/* ---------- text ---------- */

void vid_text_char(int x, uint8_t ch) {
  const uint8_t *g = glyph_of(ch);
  uint8_t *p = AT(x, VID_TEXT_ROWS - 8);
  int shift = x & 3;
  uint32_t cell = (uint32_t)0xFC000000UL >> shift; /* the 6 pixels written */
  int line, i;
  uint16_t m[3], ink;
  for (i = 0; i < 3; i++) m[i] = EXPAND[(cell >> (28 - 4 * i)) & 15];
  for (line = 0; line < 8; line++, p += LINE) {
    uint32_t bits = ((uint32_t)g[line] << 24) >> shift;
    for (i = 0; i < 3; i++) {
      if (!m[i]) continue;
      ink = EXPAND[(bits >> (28 - 4 * i)) & 15];
      PUTW(p + 2 * i, (GETW(p + 2 * i) & ~m[i]) | (WHITE & m[i] & ~ink));
    }
  }
}

void vid_text_scroll(void) {
  copy_rows(0, 8, VID_TEXT_ROWS - 8);
  fill_rows(VID_TEXT_ROWS - 8, 8, WHITE);
}

void vid_input_char(int col, int row, uint8_t ch) {
  const uint8_t *g = glyph_of(ch);
  uint8_t *p = AT(col * 8, VID_INPUT_Y + row * 8);
  int line;
  for (line = 0; line < 8; line++, p += LINE) {
    PUTW(p, WHITE & ~EXPAND[g[line] >> 4]);
    PUTW(p + 2, WHITE & ~EXPAND[g[line] & 15]);
  }
}

void vid_input_scroll_up(void) {
  copy_rows(VID_INPUT_Y, VID_INPUT_Y + 8, (VID_INPUT_ROWS - 1) * 8);
  fill_rows(VID_INPUT_Y + (VID_INPUT_ROWS - 1) * 8, 8, WHITE);
}

void vid_input_scroll_down(void) {
  copy_rows(VID_INPUT_Y + 8, VID_INPUT_Y, (VID_INPUT_ROWS - 1) * 8);
}

/* ---------- the picture ----------
 * The screen is the only record of the points set: in a cell holding any,
 * ink and paper differ (vid_pic_plot and vid_pic_paint see to it), so a
 * point is set where the pixel is not the paper. */

static uint8_t attrs[16 * 32]; /* paper << 3 | ink of each cell */

static const uint16_t PIXEL[4] = {0xC0C0, 0x3030, 0x0C0C, 0x0303};

void vid_pic_begin(uint8_t attr) {
  memset(attrs, attr & 0x3F, sizeof attrs);
  fill_rows(0, VID_PIC_ROWS, COLOUR[(attr >> 3) & 7]);
}

int vid_pic_test(int x, int y) {
  int row = VID_PIC_ROWS - 1 - y;
  if (row < 0) return 0;
  return (GETW(AT(x, row)) ^ COLOUR[attrs[(row >> 3) * 32 + (x >> 3)] >> 3]) & PIXEL[x & 3];
}

/* The cell in its new colours, the points set staying set. */
static void recolour(int cell, uint8_t na) {
  uint8_t a = attrs[cell];
  uint16_t was = COLOUR[a >> 3], paper = COLOUR[na >> 3], diff = paper ^ COLOUR[na & 7];
  uint8_t *p = AT((cell & 31) * 8, (cell >> 5) * 8);
  int line, i;
  uint16_t s;
  attrs[cell] = na;
  for (line = 0; line < 8; line++, p += LINE)
    for (i = 0; i < 4; i += 2) {
      /* all the bits of each pixel that is not the old paper */
      s = GETW(p + i) ^ was;
      s |= (uint16_t)(s >> 8 | s << 8);
      s |= (uint16_t)((s & 0xAAAA) >> 1 | (s & 0x5555) << 1);
      PUTW(p + i, paper ^ (diff & s));
    }
}

/* The point gets the ink, and so does every point of its cell. (The raw
 * ink is 0-7, or $38 before the first fill: white paper, black ink.) */
void vid_pic_plot(int x, int y, int ink) {
  int row = VID_PIC_ROWS - 1 - y, cell;
  uint8_t na, paper;
  uint8_t *p;
  uint16_t s;
  if (row < 0) return;
  cell = (row >> 3) * 32 + (x >> 3);
  paper = attrs[cell] & 0x38;
  if ((uint8_t)(ink << 3 | ink >> 5) == paper) ink ^= 0x07;
  na = (uint8_t)((paper | ink) & 0x3F);
  if (na != attrs[cell]) recolour(cell, na);
  s = PIXEL[x & 3];
  p = AT(x, row);
  PUTW(p, (GETW(p) & ~s) | (COLOUR[na & 7] & s));
}

/* ---------- flood fill ----------
 * The original's scan-line fill: from each seed go left to the edge of the
 * stretch, then fill rightwards to its other edge, keeping a seed for each
 * new stretch of clear points above and below. The edge points are plotted
 * too (they are set already: it gives their cells the ink). A seed filled
 * since it was kept is not passed over: the run starts again just to its
 * right, set or not, as in the original.
 *
 * It is here, and not written with vid_pic_test and vid_pic_plot, because
 * it is where the time of a picture goes: a screen pointer and a pixel
 * mask walk along the row, with nothing called for each point. */

#define MAX_SEEDS 64 /* the game's pictures need 11 (tests/pictures.sh) */

static struct seed { uint8_t x, row; } seeds[MAX_SEEDS];
#ifdef SEED_STATS
int drawing_max_seeds;
#endif

/* Is the point at q (pixel mask m, cell c) set? */
#define IS_SET(q, c) ((GETW(q) ^ paper_word[attrs[c]]) & m)

#define PLOT()                                                     \
  do {                                                             \
    uint8_t a = attrs[cell];                                       \
    if (a != wanted[a >> 3]) recolour(cell, wanted[a >> 3]);       \
    PUTW(p, (GETW(p) & ~m) | (ink_word[a >> 3] & m));              \
  } while (0)

#define PUSH(at_x, at_row)                                         \
  do {                                                             \
    if (n < MAX_SEEDS) seeds[n].x = (at_x), seeds[n].row = (at_row), n++; \
    SEED_COUNT();                                                  \
  } while (0)
#ifdef SEED_STATS
#define SEED_COUNT() if (n > drawing_max_seeds) drawing_max_seeds = n
#else
#define SEED_COUNT()
#endif

void vid_pic_fill(int sx, int sy, int ink) {
  static uint16_t paper_word[64], ink_word[8];
  static uint8_t wanted[8]; /* the attribute a cell of each paper gets */
  int x = sx, row = VID_PIC_ROWS - 1 - sy, n = 0, cell, above, below, i;
  uint16_t m;
  uint8_t *p;

  for (i = 0; i < 8; i++) {
    int k = ink;
    if ((uint8_t)(k << 3 | k >> 5) == (uint8_t)(i << 3)) k ^= 0x07;
    wanted[i] = (uint8_t)((i << 3 | k) & 0x3F);
    ink_word[i] = COLOUR[wanted[i] & 7];
  }
  for (i = 0; i < 64; i++) paper_word[i] = COLOUR[i >> 3];

  for (;;) {
    p = AT(x, row);
    m = PIXEL[x & 3];
    cell = (row >> 3) * 32 + (x >> 3);
    /* Left to the edge. */
    for (;;) {
      if (IS_SET(p, cell)) {
        PLOT();
        if (x != 255) { /* one to the right again */
          x++;
          if ((x & 3) == 0) p += 2, m = 0xC0C0; else m >>= 2;
          if ((x & 7) == 0) cell++;
        }
        break;
      }
      if (x == 0) break;
      if ((x & 7) == 0) cell--;
      if ((x & 3) == 0) p -= 2, m = 0x0303; else m <<= 2;
      x--;
    }
    /* Right to the other edge. */
    above = 0, below = 0;
    for (;;) {
      if (row > 0 && !IS_SET(p - LINE, (row & 7) ? cell : cell - 32)) {
        if (!above) PUSH((uint8_t)x, (uint8_t)(row - 1));
        above = 1;
      } else {
        above = 0;
      }
      if (row < VID_PIC_ROWS - 1 && !IS_SET(p + LINE, (row & 7) != 7 ? cell : cell + 32)) {
        if (!below) PUSH((uint8_t)x, (uint8_t)(row + 1));
        below = 1;
      } else {
        below = 0;
      }
      PLOT();
      if (x == 255) break;
      x++;
      if ((x & 3) == 0) p += 2, m = 0xC0C0; else m >>= 2;
      if ((x & 7) == 0) cell++;
      if (IS_SET(p, cell)) {
        PLOT();
        break;
      }
    }
    if (n == 0) break;
    n--;
    x = seeds[n].x, row = seeds[n].row;
  }
}

void vid_pic_paint(int col, int row, int paper) {
  int cell = row * 32 + col;
  uint8_t ink = attrs[cell] & 7, na;
  if (ink == paper) ink ^= 0x07;
  na = (uint8_t)((paper << 3 | ink) & 0x3F);
  if (na != attrs[cell]) recolour(cell, na);
}
