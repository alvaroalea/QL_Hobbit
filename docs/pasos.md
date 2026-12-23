# Pasos realizados (port a Sinclair QL)

Orden cronológico. «PC» = probado en el ordenador; «sQLux» = en el emulador
(Minerva 1.98, `IPC_ROM = Hermes2_20_rom`, `SPEED = 1.0`). **Nada se ha
probado en un QL real.**

1. **Análisis** del repositorio: port fiel (`port/`), edición limpia en C
   ordinario sin Z80 (`clean/`) y máquina de referencia con guiones de
   prueba. El port del QL sale de `clean/`.
2. **Línea base** (PC): los guiones de la edición limpia, todos bien salvo
   `fixes-object` y `sentences` en los modos `alone` y `check-clean` (fallos
   que ya estaban antes de tocar nada).
3. **Conversión a C89** en `src/core/` (tipos propios, sin declaraciones
   mezcladas, registros como arrays de bytes para no depender del orden
   little-endian, sin `offsetof` ni inicializadores no constantes).
4. **Capa de máquina separada**: `platform.h` (teclado, pausas, cinta…) y
   `vid.h` (dibujo). `src/ql/vid.c` dibuja en modo 8; `src/pc/` es la
   versión de PC sobre la máquina de referencia.
5. **Memoria compacta**: solo se guarda la ventana de la memoria original
   que el juego usa. Con una página de guarda en PC: 62 guiones bien.
6. **Capa QL** (`src/ql/plat_ql.c`), `Makefile.ql` e imágenes `.mdv`, `.img`
   y `.win` (`tools/ql/images.sh`).
7. **Reducción de memoria**: fuera el arranque de c68 que no se usa; las
   copias de tablas que el juego guardaba en `$F400` se releen del disco;
   los dibujos se leen de uno en uno si no caben todos.
8. **Dibujos comprobados**: `tests/pictures.sh` compara los 22 dibujos del
   código del QL con los del Spectrum, punto a punto: idénticos (PC).
9. **Velocidad**: perfil en sQLux (`tests/profile.py`); relleno reescrito
   dentro de `vid.c`. El primer escenario baja de unos 13,5 s a unos 4 s.
10. **Pruebas en sQLux**: arranque y juego desde las tres imágenes (640 KB);
    guardar, verificar y cargar en disquete; mínimo de memoria 160 KB.
11. **Documentación** (este fichero, `devel.md`, `doc/`, README).
12. **Partida en `mdv2_`** al arrancar de microdrive (en disquete y `.win`,
    donde el juego). Imágenes regeneradas. sQLux, 640 KB: guardar y cargar en
    disquete; guardar, verificar y cargar con carpetas como `mdv1_`/`mdv2_`;
    cargar desde una imagen `.mdv` en `mdv2_` arrancando de `hobbit.mdv`.
