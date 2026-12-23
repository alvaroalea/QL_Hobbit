#ifndef HOBBIT_PLAT_PC_H
#define HOBBIT_PLAT_PC_H
#include <stdint.h>
#include "../../ref/spectrum.h"

enum { PC_STOPPED, PC_HUNG, PC_CRASHED };

/* Play on the test machine until the run ends, game after game. */
int pc_run(Spectrum *s, double idle_seconds, uint16_t *crash_addr);
/* If set, told of every place the game says it is at (plat_trace). */
extern void (*pc_watch)(Spectrum *s, int at);
/* The QL screen as the game has drawn it. */
extern uint8_t vid_mem[32768];

#endif
