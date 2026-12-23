# Port a Sinclair QL: plan, decisiones y pendientes

## Objetivo
The Hobbit (v1.2) en QL, modo 8 (256×256), C compilado con xtc68, sin Z80 ni
emulación de la pantalla del Spectrum; con la menor memoria posible; imágenes
de microdrive, disquete de 720 KB y QXL.WIN.

## Plan (completado; el detalle en pasos.md)
Conversión a C89 → capa de máquina → memoria compacta → capa QL →
imágenes → memoria → velocidad → documentación.

## Decisiones

| Decisión | Motivo |
| --- | --- |
| Partir de `clean/` | Ya es C sin Z80, con los errores del original corregidos |
| Los datos salen de tu cinta (`hobbit_dat`, `hobbit_scr`) | El repositorio no distribuye nada del juego |
| Ventana de la memoria original, con direcciones originales desde `$A200` | Los datos tienen punteros dentro: moverlos rompe el juego |
| Modo 8, colores del Spectrum | Numeración de color idéntica; BRIGHT y FLASH se pierden |
| La pantalla es el único registro de los puntos | Ahorra los 4 KB de una máscara |
| Texto proporcional de 6 puntos (42 por línea); entrada a 8 | Como el original |
| Solo C, sin ensamblador | El relleno en C ya es aceptable; el texto y el scroll no pesan (`memmove` < 1 %) |
| Arrancando de microdrive, la partida va a `mdv2_`; si no, a la unidad del juego | El cartucho del juego va casi lleno y tiene abierto el fichero de datos |
| Versión extendida como segundo ejecutable (`hobbit_x`) | El original queda igual; las imágenes son del usuario |
| Imágenes en LZ4, una por fichero, descomprimidas en ensamblador a pantalla | 56 % del tamaño y 0,17 s por imagen; ver docs/asm/unpack.md |
| Ninguna estructura de los datos se recorre con `sizeof` ni `puntero++` | c68 redondea los tamaños a par |
| Libro: HTML + Chrome sin ventana, textos en `tools/book/content.py` | Dobles páginas exactas y un solo contenido para los dos idiomas |
| Libro: solo comandos comprobados con el motor, con el mensaje que hay que esperar | El juego es aleatorio: una lista fija de órdenes falla |
| Requisito: ampliación de memoria (mínimo 160 KB en total) | En 128 KB no cabe: ver abajo |

## 128 KB: por qué no
Ejecutable 64 KB + datos y pila unos 25 KB. En un QL de 128 KB con Minerva
quedan 88 KB libres. Probado en sQLux: con 144 KB no arranca la versión
final y con 160 KB sí. Harían falta unos 16 KB menos. Con este código en C
solo se lograría con solapamientos (overlays) o reescribiendo en ensamblador
los módulos grandes (`characters.c`, `actions.c`, `parser.c`, `executor.c`).

## Pendiente
- [ ] Versión extendida: medir la carga en un QL real. Comprimida gana si el
      disco da menos de unos 40 KB/s (ahorra ~7 KB por imagen y tarda 0,17 s
      en descomprimir); en un disco duro rápido la imagen sin comprimir podría
      ganar. sQLux no simula la velocidad del disco.
- [ ] Versión extendida: el amanecer (imagen 23) no se ha visto jugando.
- [ ] Probar en un QL real (nada se ha probado en hardware).
- [ ] **Guardar en un cartucho** (real o imagen `.mdv`): sin verificar. La
      escritura de `.mdv` de sQLux falla hasta al formatear. Con carpetas
      montadas como `mdv1_` y `mdv2_` sí se ha guardado y cargado.
- [ ] Guardar y cargar desde `.win` (mismo código que disquete; sin probar).
- [ ] Un cartucho real tiene menos sectores útiles que la imagen (245 de 255
      usados): quizá haya que quitar `hobbit_scr` de la versión de microdrive.
- [ ] Opcional: relleno en ensamblador (con su versión en C y su test).
- [ ] Opcional: 128 KB (ver arriba).
- [ ] Medir el uso real de pila (ahora 8 KB, el valor por omisión de c68).
- [ ] Libro: rellenar los datos de la portadilla (autoría, ISBN, depósito
      legal). Para imprenta faltan sangrado y más resolución: las acuarelas
      quedan a unos 65-80 ppp reales a doble página.
- [ ] La edición limpia se cuelga en algunas partidas (p. ej. semillas 60, 69,
      89 y 152 de `walk.py`): `end_text_line` no termina al imprimir la frase
      de un personaje. Sin investigar; el QL usa el mismo código de base.
