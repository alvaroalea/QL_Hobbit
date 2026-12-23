/* What the game asks of the machine. Two implementations: src/ql/plat_ql.c
 * and src/pc/plat_pc.c (the test machine, for the transcript tests).
 *
 * The "at" arguments name the place in the original that waits or prints:
 * the PC test typist uses them to know what kind of wait it is; the QL
 * ignores them. */
#ifndef HOBBIT_PLATFORM_H
#define HOBBIT_PLATFORM_H

#include "types.h"

enum {
  AT_PICTURE_WAIT = 0x969B,
  AT_DEATH = 0x90E0,
  AT_PAUSE_PACE = 0x86E3, /* the pace of a long text */
  AT_PAUSE_HELD = 0x86F9,
  AT_QUIT = 0x8395,
  AT_PAUSE_UP = 0x8442,
  AT_TAPE_ERROR = 0x84A8,
  AT_ALL_UP = 0x84BA,
  AT_ANY = 0x84C3,
  AT_VERIFY_ERROR = 0x856A,
  AT_INPUT_CHAR = 0x85B8,
  AT_WINDOW_CHAR = 0x86A1,
  AT_SEED = 0x6CAC,
  AT_PICTURE_STEP = 0x7FBC
};

/* Is any key held down now? */
int plat_key_down(int at);
/* Wait until a key is pressed. */
void plat_wait_key(int at);
/* The key newly pressed since the last call, as the game's code (letters
 * in capitals, 8 delete/left, 9 right, 10 down, '[' up, 13 ENTER, 24
 * clear the line), or 0. */
uint8_t plat_get_key(void);
/* How many of the original's keyboard scans one plat_get_key call is
 * worth, for the idle timer that types WAIT. */
int plat_scan_weight(void);
/* The pause between lines of a long text; true if a key went down. */
int plat_reader_pause(void);
/* Wait for a key on the title screen; true for a text-only game (N). */
int plat_title_wait(void);

void plat_border(int colour);
/* A byte that differs from run to run. */
uint8_t plat_random_byte(void);

/* The saved game: a sequence of blocks. begin, then block by block, end. */
enum { TAPE_SAVE, TAPE_LOAD, TAPE_VERIFY };
int plat_tape_block(int mode, uint16_t start, uint16_t len);

/* The len bytes at start (in the range $A200-$F3FF, which did not move)
 * as the data file has them. */
void plat_reload(uint16_t start, uint16_t len);

/* A picture's len bytes of data, at data in the original: where in mem
 * they now are. (Above PICTURE_BUF the data is not all in memory.) */
uint16_t plat_picture(uint16_t data, uint16_t len);
#ifdef PICTURE_FILES
/* Show picture n (1-23) from its file over the picture area. */
void plat_show_picture(int n);
#endif

/* Start the game again (every death, QUIT and tape error). Never returns. */
void plat_restart(void);
/* The original crashes or loops for ever here. Never return. */
void plat_crash(uint16_t addr);
void plat_hang(void);

/* The PC test machine watches the text printed and a few other places. */
#ifdef PLAT_QL
#define plat_trace(at, a) ((void)0)
#else
void plat_trace(int at, int a);
#endif

#endif
