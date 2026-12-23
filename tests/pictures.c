/* Every picture of the game drawn by the QL code (src/core/drawing.c and
 * src/ql/vid.c) and, built with -DREFERENCE, by the Spectrum drawing of
 * clean/drawing.c: each writes, for every picture, the colour of each of
 * the 256 x 128 points, and last the clearing ($05) by day, recoloured as
 * the game does at dawn. tests/pictures.sh compares the two.
 *
 *   pictures DATA OUT   (DATA: the 64K image, or for the QL one hobbit_dat) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef REFERENCE
#include "../clean/drawing.h"
uint8_t *mem;
bool original_bugs;
void device_out(uint16_t port, uint8_t v) { (void)port, (void)v; }
void device_at(uint16_t addr, uint8_t a) { (void)addr, (void)a; }
bool player_in_dark(void) { return false; }
#else
#include "../src/core/drawing.h"
#include "../src/core/vid.h"
uint8_t *mem;
int original_bugs;
void plat_border(int c) { (void)c; }
void plat_trace(int at, int a) { (void)at, (void)a; }
static uint8_t pristine[0x10000];
uint16_t plat_picture(uint16_t data, uint16_t len) {
  memcpy(mem + PICTURE_BUF, pristine + data, len);
  return PICTURE_BUF;
}
int player_in_dark(void) { return 0; }
extern uint8_t vid_mem[32768];
extern int drawing_max_seeds;
#endif

static uint8_t image[0x10000];
#ifndef REFERENCE
static uint8_t whole[0x10000];
#endif
static uint8_t out[128 * 256];

/* The picture on the screen, a colour per point. */
static void grab(void) {
  int x, y;
#ifdef REFERENCE
  for (y = 0; y < 128; y++)
    for (x = 0; x < 256; x++) {
      uint8_t attr = mem[0x5800 + (y / 8) * 32 + x / 8];
      int on = mem[0x4000 | (y & 7) << 8 | (y & 0xC0) << 5 | (y & 0x38) << 2 | x >> 3] & (0x80 >> (x & 7));
      out[y * 256 + x] = (uint8_t)(on ? attr & 7 : attr >> 3 & 7);
    }
#else
  for (y = 0; y < 128; y++)
    for (x = 0; x < 256; x++) {
      const uint8_t *p = vid_mem + y * 128 + x / 4 * 2;
      int s = 2 * (3 - x % 4);
      out[y * 256 + x] = (uint8_t)((p[0] >> (s + 1) & 1) << 2 | (p[1] >> (s + 1) & 1) << 1 | (p[1] >> s & 1));
    }
#endif
}

int main(int argc, char **argv) {
  FILE *f, *o;
  int i, x, y, n = 0;
  if (argc != 3 || !(f = fopen(argv[1], "rb")) || !(o = fopen(argv[2], "wb"))) return 1;
#ifdef REFERENCE
  if (fread(image, 1, sizeof image, f) != sizeof image) return 1;
  mem = image;
#else
  if (fread(image + MEM_BASE, 1, DATA_SIZE, f) != DATA_SIZE) return 1;
  memcpy(pristine, image, sizeof pristine);
  mem = image;
#endif
  for (i = PICTURE_TABLE; mem[i] != 0xFF; i += 3, n++) {
    uint16_t data = (uint16_t)(mem[i + 1] | mem[i + 2] << 8);
#ifdef REFERENCE
    draw_picture(spectrum_canvas(), data);
#else
    /* as plat_picture does: only this picture's bytes, in the buffer */
    memcpy(whole, image, sizeof whole);
    memset(image + PICTURE_BUF, 0xAA, PICTURE_MAX);
    draw_picture(plat_picture(data, picture_length(data)));
    memcpy(image + PICTURE_BUF, whole + PICTURE_BUF, PICTURE_MAX);
#endif
    grab();
    fwrite(out, 1, sizeof out, o);
  }
  /* the clearing by day */
#ifdef REFERENCE
  mem[0xE142] = 0x05, mem[0xE143] = 0x28;
  draw_picture(spectrum_canvas(), 0xE142);
#else
  recolour_picture(0xE142, 0x05, 0x28);
  mem[V_GRAPHICS] = 0x08;
  draw_location_picture(0x05);
#endif
  grab();
  fwrite(out, 1, sizeof out, o);
  fclose(o);
#ifdef REFERENCE
  printf("%d pictures (reference)\n", n);
#else
  printf("%d pictures (QL), most fill seeds at once: %d\n", n, drawing_max_seeds);
#endif
  return 0;
}
