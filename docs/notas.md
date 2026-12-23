# Notas para auditoría

- Herramientas: las ya instaladas (`qcc`/xtc68, `qltools`, `qxltool`,
  `mdvtool`, sQLux). No se ha instalado nada ni se ha usado git.
- De `~/src/QL_SpaceCrusade` (solo lectura) se copió `src/ql/qlvars.h`
  (lectura de `D$`). Su `_envsetup` se probó y se sustituyó por uno vacío.
- `src/core/` se creó con un conversor de un solo uso desde `clean/`, que se
  borró después: ahora se mantiene a mano.
- `clean/`, `port/`, `ref/` y los guiones de `tests/scripts` no se han tocado.
  En `Makefile` solo se añadió `include Makefile.ql`; en `.gitignore`, `tmp/`.
- Trampas encontradas:
  - `qcc` devuelve 0 aunque falle: el Makefile comprueba que el `.o` exista.
  - c68 redondea `sizeof` a par (registro de 7 bytes).
  - Si c68 no puede reservar la pila, el trabajo termina sin mensaje.
  - El `.MAP` de `qcc -ms` no lista funciones `static` y depende del orden de
    enlace.
  - La primera tecla tras un dibujo «se pierde»: es la espera del original.
- Las cifras de tiempo son de sQLux a velocidad real, medidas con capturas y
  perfil; son aproximadas.
- Fuera de las carpetas que permite CLAUDE.md: se ejecutó el sQLux de
  `~/src/sQLux-mcp` (binario, ROMs, su guion MCP y su documentación), con
  configuración y discos dentro de `tmp/`, y se leyó `~/src/mdvtool/mdvtool.c`
  para saber cómo marca los ejecutables. No se modificó nada allí.
- El «formatear» de las pruebas de microdrive fue un diagnóstico mío desde
  SuperBASIC, sobre una copia de prueba: el juego nunca formatea.
- sQLux admite `DEVICE = mdv1,carpeta/,clean,qdos-like` (indicado por el
  usuario): sirve para probar la escritura, aunque no respeta el tamaño.
- `tools/ql/acuarela.py` usa `~/src/QL_SCUMM/scripts/lab_rooms.py` (indicado
  por el usuario) sin copiarlo ni modificarlo (`QL_SCUMM_DIR`). Se ejecuta con
  `/usr/bin/python3`, que ya tenía Pillow y numpy.
- Libro: rutas y datos contrastados con las guías de `reference/`, sin copiar
  su texto. La semilla de `walk.py` fija la partida; las cifras son de 100 y
  200 semillas. Para compilar el motor en Linux hizo falta `-std=gnu11`.
- Los iconos de `tools/book/cc/` son los oficiales de Creative Commons, bajados
  de `https://mirrors.creativecommons.org/presskit/icons/` (cc, by, nc, nd).
