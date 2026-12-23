# Las tripas del port del QL

## Ficheros
| Ruta | Qué es |
| --- | --- |
| `src/core/` | El juego en C89, sin nada del QL. Se mantiene a mano |
| `src/core/platform.h`, `vid.h` | Lo que la máquina tiene que dar |
| `src/ql/plat_ql.c` | Teclado, ficheros, arranque y `main` del QL |
| `src/ql/vid.c` | Pantalla en modo 8 (también compila en PC) |
| `src/pc/` | El núcleo sobre la máquina de referencia, para los tests |
| `tools/ql/layout.py` | Genera `layout.h`, `hobbit_dat` y `hobbit_scr` |

## Memoria
El código usa las direcciones del original como `mem[dirección]`. `mem` apunta
`MEM_BASE` bytes antes de un array estático, así que solo existe la ventana:

- de `$A200` arriba, cada cosa está en su dirección original;
- lo que estaba más abajo y se usa (diccionario, fuente, búferes) se empaqueta
  justo debajo de `$A200`; los nombres `R_xxxx` dicen la dirección original;
- los dibujos (`$CC43` en adelante) no se cargan en la ventana: se copia a un
  búfer de 800 bytes el que se va a pintar (dos continúan en el siguiente, por
  eso se copian siempre 800).

`layout.h` se genera: para una dirección nueva, añádela a `REGIONS` en
`layout.py`. `hobbit_dat` mide 25 624 bytes. Al arrancar se intentan cargar
todos los dibujos en memoria común (`mt_alchp`); si no caben se leen del
disco cada vez. Las tablas que una partida modifica se releen de `hobbit_dat`
al empezar otra.

c68: `_stack` 8 KB, `_memincr` 512 y `_memqdos` 1024; sin línea de órdenes,
canales heredados ni entorno de Toolkit II (`_envsetup` vacío).

## Pantalla
- Filas 0-199: ventana de texto; el dibujo (256×128) se pinta encima y se va
  al desplazarse, como en el original.
- Fila 201: la línea ondulada; filas 208-247: la entrada (5 líneas).
- Filas 249-255: franja verde durante `PAUSE` (hace de borde).

Atributos del Spectrum: un byte papel/tinta por celda de 8×8. Un punto está
puesto si su color no es el del papel de la celda; `vid.c` cambia la tinta
cuando coincidiría con el papel.

## Dibujo y velocidad
El relleno (`vid_pic_fill`) es el de líneas de barrido del original, pero
recorriendo la fila con un puntero y una máscara, sin llamadas por punto.
`tests/pictures.sh` lo compara con `clean/drawing.c` en los 22 dibujos (usa
como mucho 11 semillas de 64).

## Teclado
Las teclas escritas se leen con `IO.FBYTE` (espera de 2 tics, que cuentan como
5 barridos del temporizador de inactividad del original); «hay una tecla
pulsada», con `KEYROW`. Cursores = 5-8 del original; ESC borra la línea (y en
el título sale a SuperBASIC). Tras cada dibujo el juego espera una tecla, como
el original: esa pulsación no se escribe.

## Imágenes compuestas y modificadas
- 22 entradas en la tabla (`$CC00`). Dos reutilizan los datos de otra,
  entrando en mitad de ella: la 13 (mazmorra de los trasgos) dibuja su parte
  y sigue con la 31 (mazmorra oscura); la 5 (claro de los trolls) dibuja el
  caldero y sigue con la 28 (claro de los elfos). Cada una con sus colores.
- Al amanecer, el juego cambia los colores de la imagen 5 (`$A9A8`), y cada
  partida nueva los vuelve a poner en negro (`$6C3A`). El original escribe en
  los datos; aquí los datos no están en memoria, así que `recolour_picture()`
  los aplica al leer la imagen.
- `tools/ql/pictures_png.py CINTA DIR` las saca todas a PNG (después de
  `tests/pictures.sh` y `make images`).

## Versión extendida
`hobbit_x` es el mismo programa compilado con `-DPICTURE_FILES`: `drawing.c`
no lleva el intérprete de dibujos y pide la imagen por su número (posición en
la tabla desde 1; la 23 es el claro de día) a `plat_show_picture`, que lee
`hobbit_pNN` y lo descomprime sobre las 128 líneas de arriba. A oscuras, zona
en negro. `hobbit_p00` es la pantalla de carga (32 KB), que muestra el propio
programa. Cadena: PNG → `png2ql.py` (bytes de pantalla: byte par `GFGFGFGF`,
impar `RBRBRBRB`, 4 puntos) → `lz4pack.py` (un bloque LZ4 por fichero).

## c68 y las estructuras
c68 redondea `sizeof` a par: `PictureEntry` (3) mide 4, `CharacterRecord` y
`TimedEvent` (7) miden 8. Las tablas de los datos se recorren con
`*_SIZE`. `tests/layout.sh` comprueba los campos y `tests/core_ql.sh` compara
el juego compilado con c68 con el de gcc.

## Partida guardada
`hobbit_sav` (3274 bytes): los cuatro bloques que el original grababa en cinta,
en el mismo orden. El primero abre el fichero y el último lo cierra.

Va en la unidad de `D$`, salvo si es un microdrive (`mdv…`): entonces va a
`mdv2_`.

## Cómo se prueba
```sh
tests/core.sh TU_CINTA.tzx        # guiones de texto sobre el núcleo (PC)
tests/pictures.sh TU_CINTA.tzx    # los dibujos, contra los del Spectrum (PC)
tests/sqlux_run.py SALIDA IMAGEN --ram 640 wait:25 key:Space shot:a
tests/profile.py PERFIL.json VOLCADO.bin DIRECCION   # ciclos por función
```
Si en vez de una imagen se le da una carpeta, la monta como `mdv1_` (y otra
vacía como `mdv2_`), sin límite de tamaño y con escritura.

`sqlux_run.py` necesita el sQLux de la herramienta MCP (`SQLUX_MCP_DIR`).
`tests/core.sh` usa `HOBBIT_MODES=fixed`: la opción `--original-bugs` no está
soportada en el port (la ventana de memoria no lo permite).

## Libro (`tools/book/`)
- `content.py`: textos y pasos en los dos idiomas. `make_book.py`: láminas con
  ImageMagick, HTML y PDF con Chrome. `book.css`: maquetación.
- `build_player.sh`: compila en `tmp/libro/b` las variantes interactivas de
  `hobbit-clean` y `hobbit-ref` (una orden por stdin, localización por stdout).
- `walk.py s A B`: juega la ruta del libro con las semillas A..B-1;
  `walk.py t N`: transcripción. `HOBBIT_BIN=…/hobbit-refi` usa el Z80 original.
- Mecánicas averiguadas: `SOUTHWEST` entero se lee como `SOUTH` (usar `SW`);
  el anillo dura de 2 a unos 10 turnos; en el bosque, si otro temporizador
  vence en el mismo turno en que se sale, los ojos matan (de ahí quitarse el
  anillo antes).
