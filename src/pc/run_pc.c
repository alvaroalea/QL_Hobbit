/* The core (src/core) on the reference test machine, run headless from a
 * script of commands, with the same transcript as ref/cleanrun.c (from
 * which this is adapted). --ql-screen FILE writes the final QL screen
 * memory (32 KB); --shots DIR writes it at every picture and wait. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../core/data.h"
#include "plat_pc.h"
#include "../../ref/script.h"
#include "../../ref/spectrum.h"

static void usage(void) {
  fprintf(stderr, "usage: hobbit-core [--seed N] [--text-only] [--show-pictures] [--ql-screen FILE] [--shots DIR] TAPE [SCRIPT]\n");
  exit(2);
}

static Spectrum s;

/* ---------- running ---------- */

static void write_screen(const char *path) {
  FILE *f = fopen(path, "wb");
  if (!f || fwrite(vid_mem, 1, sizeof vid_mem, f) != sizeof vid_mem) perror(path);
  if (f) fclose(f);
}

static const char *shots;
static int nshots;

/* A picture drawn (the game waits for a key after it), and each input
 * line: a screen shot. */
static void watch(Spectrum *m, int at) {
  static int drawing;
  char path[1024];
  (void)m;
  if (at == 0x7FBC) {
    drawing = 1;
  } else if (drawing && (at == 0x85B8 || at == 0x86A1)) {
    drawing = 0;
    snprintf(path, sizeof path, "%s/shot%03d.scr", shots, nshots++);
    write_screen(path);
  }
}

int main(int argc, char **argv) {
  const char *tape = NULL, *script = NULL, *rom = NULL, *screen = NULL, *dump = NULL, *savetape = NULL;
  int seed = -1;
  bool show_pictures = false, text_only = false, trace_keys = false;
  double idle_seconds = 1.0;
  for (int i = 1; i < argc; i++) {
    const char *a = argv[i];
    if (!strcmp(a, "--rom") && i + 1 < argc) rom = argv[++i];
    else if (!strcmp(a, "--seed") && i + 1 < argc) seed = atoi(argv[++i]) & 0xFF;
    else if (!strcmp(a, "--text-only")) text_only = true;
    else if (!strcmp(a, "--show-pictures")) show_pictures = true;
    else if (!strcmp(a, "--ql-screen") && i + 1 < argc) screen = argv[++i];
    else if (!strcmp(a, "--shots") && i + 1 < argc) shots = argv[++i];
    else if (!strcmp(a, "--dump") && i + 1 < argc) dump = argv[++i];
    else if (!strcmp(a, "--save-tape") && i + 1 < argc) savetape = argv[++i];
    else if (!strcmp(a, "--trace-keys")) trace_keys = true;
    else if (!strcmp(a, "--original-bugs")) original_bugs = true;
    else if (!strcmp(a, "--max-idle") && i + 1 < argc) idle_seconds = atof(argv[++i]);
    else if (a[0] == '-' && a[1]) usage();
    else if (!tape) tape = a;
    else if (!script) script = a;
    else usage();
  }
  if (!tape) usage();

  char err[256];
  if (spec_init(&s, tape, rom, err, sizeof err) != 0) {
    fprintf(stderr, "hobbit-core: %s\n", err);
    return 1;
  }
  s.trace_keys = trace_keys;
  if (savetape) snprintf(s.tape_path, sizeof s.tape_path, "%s", savetape);

  setvbuf(stdout, NULL, _IONBF, 0);
  FILE *in = stdin;
  if (script && strcmp(script, "-") != 0 && !(in = fopen(script, "r"))) {
    perror(script);
    return 1;
  }
  if (script_read(in, script ? script : "stdin") != 0) return 1;
  script_attach(&s, show_pictures, text_only);

  s.seed = seed;
  if (shots) pc_watch = watch;
  uint16_t crash_addr;
  int end = pc_run(&s, idle_seconds, &crash_addr);
  if (end == PC_CRASHED) {
    fprintf(stderr, "hobbit-core: the game jumped to $%04X\n", crash_addr);
    script_annotate(&s, "[crash: the game jumped into the ROM and the Spectrum reset]\n");
  }
  bool hung = end == PC_HUNG;
  script_end();
  if (hung) {
    fprintf(stderr, "hobbit-core: the game stopped asking for input (after script line %d of %d)\n", s.in_pos,
            script_length());
    printf("[hang: the game stopped asking for input]\n");
  }
  if (screen) write_screen(screen);
  if (dump) {
    FILE *f = fopen(dump, "wb");
    if (!f || fwrite(s.mem, 1, sizeof s.mem, f) != sizeof s.mem) perror(dump);
    if (f) fclose(f);
  }
  fprintf(stderr, "[clean] seed=$%02X getkey-scans=%lu\n", s.initial_seed & 0xFF, s.getkey_calls);
  return 0;
}
