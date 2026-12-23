/* The core as the QL runs it (the objects of build/ql/obj) against the same
 * sources built by gcc: both play the same commands, and write down every
 * character printed, every picture asked for and, after each command, a sum
 * of the game's state. tests/core_ql.sh compares the two. This is what finds
 * a c68 difference (the transcript tests only run the gcc build). */
#include <setjmp.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "drawing.h"
#include "game.h"
#include "layout.h"
#include "platform.h"
#include "vid.h"

#ifdef PLAT_QL
#define IN(f) "mdv1_" f
long _stack = 16384L;
#else
#define IN(f) f
int original_bugs_unused;
#endif

static long image[(MEM_SIZE + 3) / 4];
static unsigned char data[DATA_SIZE];
static FILE *script, *out;
static jmp_buf restart;
static long commands;

static void finish(const char *why) {
  fprintf(out, "\n[end: %s after %ld commands]\n", why, commands);
  fclose(out);
  exit(0);
}

static void state_sum(void) {
  unsigned long a = 1, b = 0;
  long i;
  for (i = 0xB6EBL; i < 0xCC00L; i++) {
    a += mem[i];
    b = (b + a) & 0xFFFFFFL;
    a &= 0xFFFFFFL;
  }
  fprintf(out, "\n[%ld: %lX %lX]\n", ++commands, a, b);
  fflush(out);
}

uint8_t plat_get_key(void) {
  int c = fgetc(script);
  if (c == EOF) finish("script done");
  if (c == '\n') {
    state_sum();
    return 13;
  }
  return (uint8_t)c;
}

int plat_key_down(int at) { (void)at; return 0; }
void plat_wait_key(int at) { (void)at; }
int plat_scan_weight(void) { return 5; }
int plat_reader_pause(void) { return 1; }
int plat_title_wait(void) { return 0; }
void plat_border(int colour) { (void)colour; }
uint8_t plat_random_byte(void) { return 0x42; }
int plat_tape_block(int mode, uint16_t start, uint16_t len) {
  (void)mode, (void)start, (void)len;
  return 0;
}
void plat_reload(uint16_t start, uint16_t len) { memcpy(mem + start, data + (start - MEM_BASE), len); }
uint16_t plat_picture(uint16_t at, uint16_t len) {
  fprintf(out, "[picture %X]", at);
  memcpy(mem + PICTURE_BUF, data + (at - MEM_BASE), len);
  return PICTURE_BUF;
}
void plat_restart(void) {
  fprintf(out, "\n[restart]\n");
  longjmp(restart, 1);
}
void plat_crash(uint16_t addr) {
  (void)addr;
  finish("crash");
}
void plat_hang(void) { finish("hang"); }
#ifndef PLAT_QL
void plat_trace(int at, int a) { (void)at, (void)a; }
#endif

void vid_font(const uint8_t *font) { (void)font; }
void vid_clear(void) {}
void vid_strip(int colour) { (void)colour; }
void vid_squiggle(const uint8_t *pattern) { (void)pattern; }
void vid_text_char(int x, uint8_t ch) { (void)x; fputc(ch, out); }
void vid_text_scroll(void) { fputc('\n', out); }
void vid_input_char(int col, int row, uint8_t ch) { (void)col, (void)row, (void)ch; }
void vid_input_scroll_up(void) {}
void vid_input_scroll_down(void) {}
void vid_pic_begin(uint8_t attr) { fprintf(out, "[attr %X]", attr); }
int vid_pic_test(int x, int y) { (void)x, (void)y; return 0; }
void vid_pic_plot(int x, int y, int ink) { (void)x, (void)y, (void)ink; }
void vid_pic_fill(int x, int y, int ink) { (void)x, (void)y, (void)ink; }
void vid_pic_paint(int col, int row, int paper) { (void)col, (void)row, (void)paper; }

int main(void) {
  FILE *f = fopen(IN("hobbit_dat"), "rb");
  script = fopen(IN("script"), "r");
  out = fopen(IN("out"), "w");
  if (!f || !script || !out || fread(data, 1, DATA_SIZE, f) != DATA_SIZE) return 1;
  fclose(f);
  memcpy(image, data, LOAD_SIZE);
  mem = (uint8_t *)image - MEM_BASE;
  original_bugs = 0;
  if (setjmp(restart) == 0) game_start();
  for (;;)
    if (setjmp(restart) == 0) game_restart();
  return 0;
}
