/* platform.h on the reference test machine (ref/spectrum.c): its keyboard,
 * typist, tape file and transcript capture; nothing runs on its Z80 and
 * its screen is not drawn (the QL screen is, into vid_mem). Used by the
 * transcript tests only (tests/core.sh). */
#include <setjmp.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/time.h>
#include <unistd.h>

#include "../../ref/spectrum.h"
#include "../core/game.h"
#include "../core/platform.h"
#include "../core/data.h"
#include "plat_pc.h"

#define KEY_MASK 0x8B81   /* keys never reported, a byte per half-row */
#define KEY_STATE 0x8B8B  /* the 8 half-rows as last scanned */
#define KEY_MAP1 0x8BFB   /* characters by key, 5 a half-row */
#define KEY_MAP2 0x8C23   /* ... with CAPS SHIFT or SYMBOL SHIFT */

static Spectrum *m;
static double idle;
static sigjmp_buf end_jmp;
static jmp_buf restart_jmp;
static uint16_t crashed_at;

/* The core's memory: the window of the data file, below which every
 * access faults (the QL has nothing there). */
static uint8_t pristine[0x10000];

static void load_window(const char *path) {
  long page = sysconf(_SC_PAGESIZE);
  size_t len = ((MEM_SIZE + page - 1) / page) * page;
  uint8_t *p = mmap(NULL, len + 0x20000, PROT_NONE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  FILE *f = fopen(path, "rb");
  if (p == MAP_FAILED || mprotect(p + 0x10000, len, PROT_READ | PROT_WRITE)) abort();
  if (!f || fread(pristine + MEM_BASE, 1, DATA_SIZE, f) != DATA_SIZE) {
    fprintf(stderr, "cannot read the data file %s (tools/ql/layout.py data)\n", path);
    exit(1);
  }
  fclose(f);
  /* flush against the guard above: past either end of the window faults
   * (below, after the rounding slack of less than a page) */
  mem = p + 0x10000 + len - MEM_SIZE - MEM_BASE;
  memset(p + 0x10000, 0xAA, len);
  memcpy(mem + MEM_BASE, pristine + MEM_BASE, LOAD_SIZE);
}

/* The tape, the typist and the seed work on the test machine's memory, at
 * the original addresses (all from $A200 up, which did not move). */
static void to_machine(uint16_t start, uint16_t len) { memcpy(m->mem + start, mem + start, len); }
static void from_machine(uint16_t start, uint16_t len) { memcpy(mem + start, m->mem + start, len); }

static void watchdog(void) {
  struct itimerval t = {{0, 0}, {0, 0}};
  if (idle <= 0) return;
  t.it_value.tv_sec = (time_t)idle;
  t.it_value.tv_usec = (suseconds_t)((idle - (time_t)idle) * 1e6);
  setitimer(ITIMER_VIRTUAL, &t, NULL);
}

static void on_watchdog(int sig) {
  (void)sig;
  siglongjmp(end_jmp, PC_HUNG);
}

static uint8_t port_in(uint16_t port, int at) {
  watchdog();
  m->ipc = (uint16_t)at;
  return spec_port_in(m, port);
}

int plat_key_down(int at) { return (port_in(0x00FE, at) & 0x1F) != 0x1F; }

void plat_wait_key(int at) {
  while (!plat_key_down(at)) {
  }
}

uint8_t plat_get_key(void) {
  uint16_t found = 0;
  int found_row = 0, row, bit = 0, key;
  uint16_t map = KEY_MAP2;
  plat_trace(0x8B93, 0);
  for (row = 0; row < 8; row++) {
    uint16_t port = (uint16_t)((~(0x100 << row) & 0xFF00) | 0xFE);
    uint8_t now = (uint8_t)((port_in(port, 0x8BA8) & 0x1F) | m->mem[KEY_MASK + row]);
    uint8_t went_down = (uint8_t)(~now & m->mem[KEY_STATE + row]);
    if (went_down) {
      found = (uint16_t)((port & 0xFF00) | (uint8_t)~went_down);
      found_row = row;
    }
    m->mem[KEY_STATE + row] = now;
  }
  if (found == 0) return 0;
  while ((uint8_t)found >> bit & 1) bit++;
  key = found_row * 5 + bit;
  if (port_in(0xFEFE, 0x8BE3) & 0x01)
    if (port_in(0x7FFE, 0x8BEB) & 0x02) map = KEY_MAP1;
  return m->mem[(uint16_t)(map + key)];
}

int plat_scan_weight(void) { return 1; }

int plat_reader_pause(void) {
  unsigned n;
  for (n = 0x8000; n > 0; n--)
    if (plat_key_down(AT_PAUSE_PACE)) return 1;
  return 0;
}

int plat_title_wait(void) {
  plat_wait_key(0x6C6E);
  return !(port_in(0x7FFE, 0x6C78) & 0x08); /* N held */
}

void plat_border(int colour) { spec_port_out(m, (uint16_t)(colour << 8 | 0xFE), (uint8_t)colour); }

uint8_t plat_random_byte(void) { return m->cpu.r; }

int plat_tape_block(int mode, uint16_t start, uint16_t len) {
  int ok;
  to_machine(start, len);
  if (mode == TAPE_SAVE) return spec_tape_save(m, 0xFF, start, len);
  ok = spec_tape_load(m, 0xFF, start, len, mode == TAPE_LOAD);
  if (mode == TAPE_LOAD) from_machine(start, len);
  return ok;
}

void (*pc_watch)(Spectrum *s, int at);

void plat_trace(int at, int a) {
  m->cpu.a = (uint8_t)a;
  m->mem[0x7F77] = mem[R_7F77];
  if (at == AT_SEED) to_machine(V_RANDOM, 1);
  spec_at(m, (uint16_t)at);
  if (at == AT_SEED) from_machine(V_RANDOM, 1);
  if (pc_watch) pc_watch(m, at);
}

uint16_t plat_picture(uint16_t data, uint16_t len) {
  memset(mem + PICTURE_BUF, 0xAA, PICTURE_MAX);
  memcpy(mem + PICTURE_BUF, pristine + data, len);
  return PICTURE_BUF;
}

void plat_reload(uint16_t start, uint16_t len) { memcpy(mem + start, pristine + start, len); }

void plat_restart(void) { longjmp(restart_jmp, 1); }
void plat_hang(void) { siglongjmp(end_jmp, PC_HUNG); }
void plat_crash(uint16_t addr) {
  crashed_at = addr;
  siglongjmp(end_jmp, PC_CRASHED);
}

int pc_run(Spectrum *s, double idle_seconds, uint16_t *crash_addr) {
  static jmp_buf stop;
  int end = PC_STOPPED, how;
  m = s;
  idle = idle_seconds;
  load_window(getenv("HOBBIT_DAT") ? getenv("HOBBIT_DAT") : "hobbit_dat");
  s->stop_jmp = &stop;
  if (idle > 0) signal(SIGVTALRM, on_watchdog);
  how = sigsetjmp(end_jmp, 1);
  if (how) {
    end = how;
  } else if (setjmp(stop) == 0) {
    watchdog();
    if (setjmp(restart_jmp) == 0) game_start(); /* never returns */
    for (;;) {
      watchdog();
      if (setjmp(restart_jmp) == 0) game_restart();
    }
  }
  idle = 0;
  {
    struct itimerval off = {{0, 0}, {0, 0}};
    setitimer(ITIMER_VIRTUAL, &off, NULL);
  }
  if (crash_addr) *crash_addr = crashed_at;
  return end;
}
