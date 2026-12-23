/* The reference for unpack_a.s: see unpack.h. */
#include "unpack.h"

void unpack_c(const unsigned char *src, unsigned char *dst, unsigned char *dst_end) {
  for (;;) {
    unsigned token = *src++, n = token >> 4, more;
    const unsigned char *from;
    if (n == 15) do { more = *src++; n += more; } while (more == 255);
    while (n--) *dst++ = *src++;
    if (dst >= dst_end) return;
    from = dst - (src[0] | (unsigned)src[1] << 8);
    src += 2;
    n = token & 15;
    if (n == 15) do { more = *src++; n += more; } while (more == 255);
    n += 4;
    while (n--) *dst++ = *from++; /* byte by byte: the two may overlap */
  }
}
