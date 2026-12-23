# `unpack` (src/ql/unpack_a.s): descompresor LZ4

**Contrato.** `void unpack(const u8 *src, u8 *dst, u8 *dst_end)`: descomprime
un bloque LZ4 hasta `dst_end`. El bloque debe acabar en literales (regla de
LZ4; `tools/ql/lz4pack.py` la cumple). No valida la entrada. Solo accesos de
byte: sin requisitos de alineación. Usa d0-d1/a0-a1; guarda d2/a2-a3.
Copias de hasta 65535 bytes (contador de 16 bits). Referencia en C:
`unpack_c` (`src/ql/unpack.c`).

**Prueba.** `tests/unpack.sh`: 1223 casos (inventados con semilla fija y las 24
imágenes), ensamblador y C en sQLux (`SPEED = 1.0`, Hermes2), con guardas de 16
bytes a cada lado; la C también en el PC. Todos bien. Mutación (`addq.w #4` →
`#3`): 804 casos fallan.

**Medida** (sQLux a velocidad real; una imagen de 16384 bytes desde 10763, a
pantalla, 100 veces): ensamblador 17 s, C 56 s → **0,17 s** por imagen.

**Descartado.** Un formato propio por bytes comprimía igual que LZ4; uno por
bits (estilo ZX0) un 16 % más, pero varias veces más lento de descomprimir.
