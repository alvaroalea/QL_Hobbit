/* The decompressor: unpack() (68000) against unpack_c(), on the cases of
 * tests/unpack_cases.py, and how long each takes. On the QL (tests/
 * unpack.sh); on the PC (-DPLAT_PC) only unpack_c, against the raw data. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../src/ql/unpack.h"

#ifndef PLAT_PC
#include <qdos.h>
#define CASES "win1_cases"
#define REPEAT 100
#else
#define CASES "cases"
#endif

#define GUARD 16
static unsigned char raw[32768], block[33100], out[32768 + 2 * GUARD];

static unsigned long word32(FILE *f) {
  unsigned char b[4];
  if (fread(b, 1, 4, f) != 4) return 0;
  return (unsigned long)b[0] << 24 | (unsigned long)b[1] << 16 | (unsigned long)b[2] << 8 | b[3];
}

typedef void (*unpacker)(const unsigned char *, unsigned char *, unsigned char *);

/* Does f give the raw data and touch nothing else? */
static int good(unpacker f, unsigned long n) {
  int i;
  memset(out, 0x5A, sizeof out);
  f(block, out + GUARD, out + GUARD + n);
  for (i = 0; i < GUARD; i++)
    if (out[i] != 0x5A || out[GUARD + n + i] != 0x5A) return 0;
  return memcmp(out + GUARD, raw, n) == 0;
}

int main(int argc, char **argv) {
  FILE *f = fopen(argc > 1 && argv[1][0] ? argv[1] : CASES, "rb");
  unsigned long n, m, size = 0, packed = 0;
  int cases = 0, bad_c = 0, bad_a = 0;
  if (!f) {
    printf("no cases\n");
    return 1;
  }
  while ((n = word32(f)) != 0) {
    m = word32(f);
    if (fread(raw, 1, n, f) != n || fread(block, 1, m, f) != m) break;
    cases++;
    size = n, packed = m;
    if (!good(unpack_c, n)) bad_c++;
#ifndef PLAT_PC
    if (!good(unpack, n)) bad_a++;
#endif
  }
  fclose(f);
  printf("cases %d, bad: C %d, asm %d\n", cases, bad_c, bad_a);
#ifndef PLAT_PC
  {
    /* the last case (a picture, 16K) to the screen, again and again */
    long t0, t1, t2;
    int i;
    unsigned char *screen = (unsigned char *)0x20000L;
    t0 = mt_rclck();
    while (mt_rclck() == t0) {
    }
    t0 = mt_rclck();
    for (i = 0; i < REPEAT; i++) unpack(block, screen, screen + size);
    t1 = mt_rclck();
    for (i = 0; i < REPEAT; i++) unpack_c(block, screen, screen + size);
    t2 = mt_rclck();
    printf("\n\n%lu bytes from %lu, %d times:\n asm %ld s, C %ld s\n", size, packed, REPEAT, t1 - t0, t2 - t1);
    printf("cases %d, bad: C %d, asm %d\n", cases, bad_c, bad_a);
    getchar();
  }
#endif
  return bad_a || bad_c;
}
