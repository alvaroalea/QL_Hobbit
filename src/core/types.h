/* Integer types for c68 (which has no stdint.h/stdbool.h) and for the PC
 * test build. bool is an int, so that `bool b = flags & 0x100;` keeps the
 * value non-zero; the PC build uses the same definition. */
#ifndef HOBBIT_TYPES_H
#define HOBBIT_TYPES_H

#ifdef PLAT_QL

#include <stdlib.h> /* NULL, size_t */

typedef unsigned char uint8_t;
typedef signed char int8_t;
typedef unsigned short uint16_t;
typedef signed short int16_t;
typedef unsigned long uint32_t;

typedef int bool;
#define true 1
#define false 0
#define offsetof(t, m) ((size_t)&((t *)0)->m)

#else /* PC */

#include <stdint.h>
#include <stdbool.h>
#undef bool
#define bool int
#include <stddef.h>

#endif

#endif
