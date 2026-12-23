/* platform.h on the QL, and main().
 *
 * The keyboard is read two ways: the typed characters from a console
 * channel (QDOS does the shift and the repeat), "is a key held down" with
 * KEYROW. The screen is mode 8, written directly (vid.c). The game's data
 * is hobbit_dat on the drive named by the SuperBASIC variable D$
 * (default mdv1_). The saved game, hobbit_sav, goes there too, except
 * when that is a microdrive: then it goes to mdv2_. */
#include <qdos.h>
#include <basic.h>
#include <setjmp.h>
#include <stdlib.h>
#include <string.h>

#include "../core/data.h"
#include "../core/game.h"
#include "../core/platform.h"
#include "vid.h"
#ifdef PICTURE_FILES
#include "unpack.h"
#endif

long _stack = 8192L;             /* c68's default; see docs/technical.md */
/* c68 allocates in _memincr pieces and gives up, silently, unless
 * _memqdos bytes stay free for QDOS: with little memory both must be small
 * (the game runs with a 16K expansion; see docs/technical.md). */
long _memincr = 512L;
long _memqdos = 1024L;
void (*_consetup)() = NULL;      /* no console window of c68's: it would
                                  * wipe the loading screen */
/* Nor the rest of c68's start-up: no command line, no channels handed
 * over, and no environment from Toolkit II (the run-time's _envsetup also
 * hangs Minerva without TK2). Every byte counts in 128K. */
long (*_cmdchannels)() = NULL;
int (*_cmdparams)() = NULL;
int (*_cmdwildcard)() = NULL;
long (*_stackchannels)() = NULL;
void _envsetup(char *env) { (void)env; }
extern long ql_sysvars(void);
#include "qlvars.h"

long ql_sysvars(void) {
  char *sv = NULL;
  mt_inf(&sv, NULL);
  return (long)sv;
}

/* The game's memory: see layout.h. */
static long image[(MEM_SIZE + 3) / 4];

static chanid_t con;
static jmp_buf restart;
static char drive[36] = "mdv1_";
static unsigned seed;

/* ---------- keyboard ---------- */

/* QDOS key codes. */
enum { K_ENTER = 10, K_ESC = 27, K_LEFT = 192, K_DEL = 194, K_RIGHT = 200, K_UP = 208, K_DOWN = 216 };

static void flush_keys(void) {
  char c;
  int n;
  for (n = 0; n < 64 && io_fbyte(con, (timeout_t)0, &c) == 0; n++) {
  }
}

/* A typed key as the game's code, 0 for one it has no use for. */
static uint8_t translate(int c) {
  if (c >= 'a' && c <= 'z') return (uint8_t)(c - 'a' + 'A');
  if (c >= 'A' && c <= 'Z') return (uint8_t)c;
  switch (c) {
  case ' ': case '.': case ',': case '"': case '@': return (uint8_t)c;
  case '\'': return '"';
  case K_ENTER: return 13;
  case K_ESC: return 24;    /* clear the line */
  case K_LEFT: case K_DEL: return 8;
  case K_RIGHT: return 9;
  case K_UP: return '[';
  case K_DOWN: return 10;
  }
  return 0;
}

uint8_t plat_get_key(void) {
  char c;
  seed++;
  if (io_fbyte(con, (timeout_t)2, &c) != 0) return 0;
  return translate((unsigned char)c);
}

/* A call waits up to 2 frames (40 ms): about 5 of the original's scans. */
int plat_scan_weight(void) { return 5; }

int plat_key_down(int at) {
  int row;
  (void)at;
  for (row = 0; row < 8; row++)
    if (keyrow((char)row)) return 1;
  return 0;
}

/* The next key typed; also stirs the random seed with the wait. */
static int read_key(void) {
  char c;
  flush_keys();
  while (io_fbyte(con, (timeout_t)1, &c) != 0) seed += 7;
  return (unsigned char)c;
}

static void wait_release(void) {
  while (plat_key_down(0)) {
  }
  flush_keys();
}

void plat_wait_key(int at) {
  (void)at;
  read_key();
  wait_release();
}

/* About a third of a second, unless a key is pressed. */
int plat_reader_pause(void) {
  char c;
  int i;
  for (i = 0; i < 15; i++) {
    if (plat_key_down(0)) return 1;
    io_fbyte(con, (timeout_t)1, &c);
  }
  return 0;
}

static void leave(void) {
  io_close(con);
  mt_frjob((jobid_t)-1, 0);
}

int plat_title_wait(void) {
  int c = read_key();
  wait_release();
  if (c == K_ESC) leave(); /* back to SuperBASIC */
  return c == 'n' || c == 'N';
}

/* ---------- the rest ---------- */

/* There is no border in the 256 x 256 screen; only PAUSE's green is
 * shown, as a strip at the bottom. */
void plat_border(int colour) { vid_strip(colour == 4 ? 4 : 7); }

uint8_t plat_random_byte(void) {
  long t = mt_rclck();
  return (uint8_t)(t ^ (t >> 8) ^ seed ^ (seed >> 8));
}

static void full_name(char *out, const char *name) {
  strcpy(out, drive);
  strcat(out, name);
}

/* ---------- the data file ---------- */

/* It stays open: the pictures are read from it as they are wanted, unless
 * there was memory for all of them (above 128K). */
static chanid_t dat;
#ifndef PICTURE_FILES
static char *pictures;
#endif

static void read_data(uint16_t at, uint8_t *to, uint16_t len) {
  unsigned long pos = at - MEM_BASE;
  fs_posab(dat, (timeout_t)-1, &pos);
  io_fstrg(dat, (timeout_t)-1, to, (short)len);
}

uint16_t plat_picture(uint16_t data, uint16_t len) {
#ifndef PICTURE_FILES
  if (pictures)
    memcpy(mem + PICTURE_BUF, pictures + (data - PICTURE_BUF), len);
  else
#endif
    read_data(data, mem + PICTURE_BUF, len);
  return PICTURE_BUF;
}

void plat_reload(uint16_t start, uint16_t len) { read_data(start, mem + start, len); }

#ifdef PICTURE_FILES
/* ---------- the picture files ----------
 * hobbit_pNN, beside the game: an LZ4 block of the screen's bytes, unpacked
 * straight into it. 00 is the loading screen (the whole screen), 01-23 the
 * location pictures (its top 128 lines). */
#define SCREEN ((unsigned char *)0x20000L)
#define PACKED_MAX 32767 /* io_fstrg's most; the largest is under 20K */

static void show_file(int n, unsigned size) {
  static unsigned char packed[PACKED_MAX];
  char name[48], file[12];
  chanid_t ch;
  int got;
  strcpy(file, "hobbit_p00");
  file[8] = (char)('0' + n / 10);
  file[9] = (char)('0' + n % 10);
  full_name(name, file);
  ch = io_open(name, 1L);
  if (ch < 0) return; /* no file: the screen stays as it is */
  got = io_fstrg(ch, (timeout_t)-1, packed, (short)PACKED_MAX);
  io_close(ch);
  if (got > 0) unpack(packed, SCREEN, SCREEN + size);
}

void plat_show_picture(int n) { show_file(n, 128u * VID_PIC_ROWS); }
#endif

/* ---------- the saved game ---------- */

/* A game started from microdrive saves to the other one, mdv2_: the game's
 * cartridge is nearly full, and its data file is open. */
static void save_name(char *out) {
  int mdv = (drive[0] | 32) == 'm' && (drive[1] | 32) == 'd' && (drive[2] | 32) == 'v';
  strcpy(out, mdv ? "mdv2_" : drive);
  strcat(out, "hobbit_sav");
}

int plat_tape_block(int mode, uint16_t start, uint16_t len) {
  static chanid_t ch;
  static int open_mode = -1;
  static uint8_t check[64];
  char name[48];
  uint8_t *p = mem + start;
  int ok = 1, n;

  /* The first block of the game state opens the file. */
  if (start == GAME_STATE_FIRST) {
    if (open_mode >= 0) io_close(ch);
    save_name(name);
    if (mode == TAPE_SAVE) {
      io_delete(name);
      ch = io_open(name, 2L); /* new */
    } else {
      ch = io_open(name, 0L); /* old */
    }
    open_mode = ch < 0 ? -1 : mode;
  }
  if (open_mode != mode) return 0;
  if (mode == TAPE_SAVE) {
    ok = io_sstrg(ch, (timeout_t)-1, p, (short)len) == (int)len;
  } else if (mode == TAPE_LOAD) {
    ok = io_fstrg(ch, (timeout_t)-1, p, (short)len) == (int)len;
  } else {
    while (ok && len > 0) {
      n = len > sizeof check ? (int)sizeof check : (int)len;
      ok = io_fstrg(ch, (timeout_t)-1, check, (short)n) == n && memcmp(check, p, (size_t)n) == 0;
      p += n;
      len -= (uint16_t)n;
    }
  }
  if (!ok || start == GAME_STATE_LAST) {
    io_close(ch);
    open_mode = -1;
  }
  return ok;
}

void plat_restart(void) { longjmp(restart, 1); }
/* The original's crashes and endless loops are fixed; if the game ever
 * gets to one, start again rather than hang. */
void plat_crash(uint16_t addr) {
  (void)addr;
  plat_restart();
}
void plat_hang(void) { plat_restart(); }

/* ---------- main ---------- */

/* Open the data file and load what is always in memory. */
static int load_data(void) {
  char name[48];
  long got;
  full_name(name, "hobbit_dat");
  dat = io_open(name, 1L);
  if (dat < 0) return 0;
  if (io_fstrg(dat, (timeout_t)-1, image, (short)LOAD_SIZE) != LOAD_SIZE) return 0;
#ifndef PICTURE_FILES
  /* all the pictures, if they fit with room to spare */
  pictures = mt_alchp(DATA_END - PICTURE_BUF, &got, (jobid_t)-1);
  if ((long)pictures <= 0)
    pictures = NULL;
  else
    read_data(PICTURE_BUF, (uint8_t *)pictures, DATA_END - PICTURE_BUF);
#endif
  return 1;
}

static void set_mode8(void) {
  short mode = -1, tv = -1;
  mt_dmode(&mode, &tv);
  if (mode != 8) {
    mode = 8;
    tv = -1;
    mt_dmode(&mode, &tv);
  }
}

int main(void) {
  char d[32];
  set_mode8();
  con = io_open("con_512x256a0x0", 0L);
  if (ql_basic_str("D", d, sizeof d) && d[0]) strcpy(drive, d);
  if (!load_data()) {
    io_sstrg(con, (timeout_t)-1, "cannot load hobbit_dat\n", (short)23);
    read_key();
    leave();
  }
  mem = (uint8_t *)image - MEM_BASE;
  original_bugs = 0;
#ifdef PICTURE_FILES
  show_file(0, 32768u); /* the loading screen, until the title's key */
#endif
  if (setjmp(restart) == 0) game_start(); /* never returns */
  for (;;)
    if (setjmp(restart) == 0) game_restart();
  return 0;
}
