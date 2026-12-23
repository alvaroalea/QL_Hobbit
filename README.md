# The Hobbit, nativo

La aventura de 1982 del ZX Spectrum (Melbourne House) reescrita en C, sin
emular el Z80. Versión completa en inglés: **[README.en.md](README.en.md)**.

El repositorio **no incluye nada del juego**: necesitas tu propia copia de la
cinta v1.2 en `.tzx`.

## Sinclair QL
Modo 8 (256×256), C89 compilado con xtc68, sin emulación de Z80 ni de la
pantalla del Spectrum.

- Requiere **ampliación de memoria** (basta con 160 KB en total; en 128 KB no
  cabe).
- Probado **solo en el emulador sQLux**, no en un QL real.

```sh
make images TZX="tu cinta.tzx"   # build/ql/hobbit.img, hobbit.mdv y hobbit.win
```

Arranca desde la imagen (el `boot` carga y ejecuta el juego). La variable de
SuperBASIC `D$` indica la unidad (por omisión `mdv1_`). La partida se guarda
como `hobbit_sav` en la misma unidad, salvo si se arranca desde microdrive: en
ese caso va a `mdv2_`, donde tiene que haber un cartucho ya formateado.

### Versión extendida
Con imágenes propias (PNG de 256×128 en colores del QL en `extended/gimp/`,
ver `tools/ql/acuarela.py`), `make images` añade al disquete y al `.win` un
segundo ejecutable, `hobbit_x`, que carga las imágenes de disco (comprimidas
con LZ4) en vez de dibujarlas; el `boot` pregunta cuál arrancar. No cabe en el
microdrive.

| Tecla | Hace |
| --- | --- |
| letras, espacio, ENTER | escribir las órdenes (en inglés) |
| cursor como primera tecla | ir al norte, sur, este u oeste |
| CTRL+← | borrar |
| ESC | borrar la línea; en el título, salir |
| N en el título | solo texto, sin dibujos |

Después de cada dibujo el juego espera una tecla. Guardar en microdrive está
sin verificar.

### Libro
`/usr/bin/python3 tools/book/make_book.py` crea en `extended/libro/` los PDF
«Jugando a The Hobbit» y «Playing The Hobbit» (las acuarelas y la solución
del juego). Necesita tus imágenes en `extended/`, ImageMagick y Chrome.

## Ordenador (SDL)
`make` y `build/hobbit-clean-sdl "tu cinta.tzx"`; detalles en el README en
inglés.

## Documentación
[Plan y pendientes](docs/devel.md) · [pasos](docs/pasos.md) ·
[tripas](docs/technical.md) · [notas](docs/notas.md) ·
[edición limpia](docs/CLEAN.md)

## Licencia
El código es [MIT](LICENSE). *The Hobbit*, sus textos, dibujos y datos son de
sus propietarios y no se incluyen.
