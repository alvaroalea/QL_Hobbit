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
13. **Fallo corregido**: cada partida nueva (y el amanecer) escribía en la
    cabecera de la imagen 5, fuera de la memoria reservada en el port. La
    guarda del PC solo protegía por debajo; con guarda también por encima los
    guiones fallaban, y tras el arreglo (`recolour_picture`) pasan los 62. La
    imagen de día se compara también en `tests/pictures.sh` (PC). El
    amanecer no se ha provocado jugando.
14. **PNG de todas las imágenes** en `reference/imagenes/` (fuera de git).
15. **Acuarelas a modo 8** (`extended/acuarela` → `extended/gimp`, fuera de
    git): `tools/ql/acuarela.py`, saturación ×2, 256×256 la pantalla de carga
    y 256×128 las 23 imágenes; un PNG (capa `ATK=75`) y un `.xcf` con 9 capas
    de tramado de cada una. Ejecutado en el PC; dos `.xcf` abiertos en GIMP 3.
    El juego todavía no las usa.
16. **Versión extendida**: `tools/ql/png2ql.py` (PNG → bytes de pantalla),
    `lz4pack.py` (409600 → 230416 bytes, 56 %), `src/ql/unpack_a.s` (probado:
    docs/asm/unpack.md), `hobbit_x`, y elección en el `boot` de disquete y
    `.win`. sQLux, 640 KB: menú, ambas opciones, pantalla de carga e imágenes.
17. **Fallo grave corregido** (estaba en las imágenes entregadas antes): c68
    redondea `sizeof` a par, y la búsqueda de imágenes (de 4 en 4 en vez de 3)
    y la de personajes (de 8 en 8 en vez de 7) fallaban solo en el QL: casi
    ninguna localización tenía su imagen (negro, basura o cuelgue) y los
    personajes no seguían sus guiones como debían. Las pruebas de PC (gcc) no
    podían verlo. Nueva prueba `tests/core_ql.sh`: 2065 órdenes de
    `tests/scripts` con los objetos de c68 en sQLux y con gcc; salidas
    idénticas tras el arreglo, distintas desde la primera orden sin él.
18. **Imágenes propias a `extended/`** (`acuarela/` y `gimp/`, antes en
    `reference/`; los pasos anteriores ya las citan en su sitio nuevo). En git van
    solo los `.png` de `extended/gimp`; `acuarela/` y los `.xcf` están en
    `.gitignore` (decisión del usuario).
19. **Libro en PDF** (`tools/book/` → `extended/libro/`, fuera de git): 80
    páginas A4, español e inglés, con las 24 acuarelas y la solución paso a
    paso. La ruta pasa por las 23 localizaciones con imagen y se comprobó en el
    PC con un autómata (`tools/book/walk.py`), sin guardar nunca: 49 de 100
    partidas ganadas con el código Z80 original y 129 de 200 con la edición
    limpia. No se ha jugado la ruta en sQLux ni en un QL real.
20. **Una sola carpeta de documentación**: `doc/` (creada el 23-12-2026) se
    unió a `docs/` (del commit inicial): `notas.md` y `technical.md` están ahora
    en `docs/`. Rutas corregidas en `CLAUDE.md`, los README y los comentarios de
    `src/ql/plat_ql.c`; sin cambios de código, no se ha recompilado.
21. **Portadilla del libro** (página 3, español e inglés): créditos, ISBN y
    licencia CC BY-NC-ND 4.0 con sus cuatro iconos, sin líneas de rellenar. Los
    dos PDF se han regenerado (80 páginas) y se ha revisado la página 3.
    Después, «Todos los derechos reservados» pasó a «Algunos derechos
    reservados», que es lo compatible con la licencia (decisión del usuario).
22. **Capturas para el README** (`docs/capturas/`, 8 PNG): pantalla de carga,
    túnel inicial, claro de los trolls y sendero de los trolls, en la versión
    original y en la extendida. Hechas con `tests/sqlux_run.py` en sQLux
    (640 KB, `SPEED = 1.0`) desde el `build/ql/hobbit.win` ya existente, sin
    recompilar, en la pausa tras cada dibujo. De 512×256 a 1024×768 por
    repetición de puntos (proporción 4:3). Órdenes: OPEN DOOR, EAST, EAST, NORTH.
    La misma tabla, en inglés, en `README.en.md`.
