/* LZ4 block decompression (the pictures, tools/ql/lz4pack.py). dst_end is
 * where the unpacked data ends; the block must end with literals. unpack()
 * is the 68000 one (unpack_a.s), unpack_c() its reference (unpack.c). */
#ifndef HOBBIT_UNPACK_H
#define HOBBIT_UNPACK_H

void unpack(const unsigned char *src, unsigned char *dst, unsigned char *dst_end);
void unpack_c(const unsigned char *src, unsigned char *dst, unsigned char *dst_end);

#endif
