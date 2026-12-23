# The Sinclair QL port (xtc68: qcc). See README.md and docs/devel.md.
#
#   make ql       build/ql/hobbit, hobbit_dat, hobbit_scr from your tape
#   make images   build/ql/hobbit.mdv, hobbit.img (720 KB) and hobbit.win
#   make pc       the core on the PC test machine (tmp/pc/hobbit-core)
#   make pctest   its transcript tests (the scripts of tests/scripts)
#
# TZX is your own copy of the tape (v1.2). Nothing of the game is in the
# repository: the data file and the loading screen are made from it.
TZX ?= reference/The Hobbit v1.2.tzx

QLB := build/ql
QCC := qcc
QLFLAGS := -O -DPLAT_QL
CORE := actions characters drawing executor game handlers objects parser rng screen text
QLSRC := vid plat_ql
QLOBJ := $(patsubst %,$(QLB)/obj/%.o,$(CORE) $(QLSRC))
HDRS := $(wildcard src/core/*.h src/ql/*.h)

ql: $(QLB)/hobbit $(QLB)/hobbit_dat $(QLB)/hobbit_scr

src/core/layout.h: tools/ql/layout.py
	python3 -I tools/ql/layout.py header

# qcc returns 0 even when it fails: check the output exists.
$(QLB)/obj/%.o: src/core/%.c $(HDRS)
	@mkdir -p $(QLB)/obj; rm -f $@
	cd $(QLB)/obj && $(QCC) $(QLFLAGS) -I../../../src/core -I../../../src/ql -c ../../../$< -o $*.o
	@test -f $@

$(QLB)/obj/%.o: src/ql/%.c $(HDRS)
	@mkdir -p $(QLB)/obj; rm -f $@
	cd $(QLB)/obj && $(QCC) $(QLFLAGS) -I../../../src/core -I../../../src/ql -c ../../../$< -o $*.o
	@test -f $@

$(QLB)/hobbit: $(QLOBJ)
	rm -f $@
	cd $(QLB)/obj && $(QCC) $(QLFLAGS) $(notdir $(QLOBJ)) -ms -o ../hobbit
	@test -f $@

$(QLB)/hobbit_dat: tools/ql/layout.py
	@mkdir -p $(QLB)
	python3 -I tools/ql/layout.py data "$(TZX)" $@

$(QLB)/hobbit_scr: tools/ql/layout.py
	@mkdir -p $(QLB)
	python3 -I tools/ql/layout.py screen "$(TZX)" $@

images: ql
	sh tools/ql/images.sh

pc: tmp/pc/hobbit-core
tmp/pc/hobbit-core: $(wildcard src/core/* src/pc/* src/ql/vid.c)
	sh tools/ql/build_pc.sh

pctest: pc
	sh tests/core.sh "$(TZX)"

.PHONY: ql images pc pctest
