# Lemons: "make" baut beide Disketten (braucht Docker), "make test" prüft alle Level auf dem Mac
IM = docker run --rm --platform linux/amd64 --network none --user $(shell id -u):$(shell id -g) -e HOME=/tmp -v "$(CURDIR)":/p -w /p
AMIGA_IMG = amigadev/crosstools:m68k-amigaos
ATARI_IMG = eb-atari:1
DEFS ?=
O ?= build
D ?= dist
SRC = src/main.c src/logic.c src/terrain.c src/gfx.c src/sound.c src/levels.c src/solutions.c src/data.c
HDR = $(wildcard src/*.h)
FLAGS = -O2 -std=gnu99 -Wall -Wextra -m68000 -fomit-frame-pointer $(DEFS)

all: $(D)/lemons.adf $(D)/lemons.st
$(D)/lemons.adf: $(SRC) src/amiga.c $(HDR) Makefile tools/icon.py
	mkdir -p $(O) $(D)
	printf 'Lemons\n' > $(O)/startup-sequence
	python3 tools/icon.py $(O)/Disk.info $(O)/Lemons.info
	$(IM) $(AMIGA_IMG) sh -c 'm68k-amigaos-gcc -mcrt=nix13 $(FLAGS) -DAMIGA_BUILD -s $(SRC) src/amiga.c -o $(O)/Lemons && rm -f $(O)/l.adf && xdftool $(O)/l.adf create + format Lemons + boot install + write $(O)/Lemons Lemons + write $(O)/Lemons.info Lemons.info + write $(O)/Disk.info Disk.info + makedir s + write $(O)/startup-sequence s/startup-sequence'
	mv $(O)/l.adf $@
$(D)/lemons.st: $(SRC) src/atari.c $(HDR) Makefile tools/mkst.py
	mkdir -p $(O) $(D)
	$(IM) $(ATARI_IMG) sh -c 'm68k-atari-mintelf-gcc $(FLAGS) -DATARI_BUILD -s -nostdlib -nostdinc -isystem /opt/libcmini/include -isystem $$(m68k-atari-mintelf-gcc -print-file-name=include) /opt/libcmini/lib/crt0.o $(SRC) src/atari.c -L/opt/libcmini/lib -lcmini -lgcc -o $(O)/LEMONS.PRG'
	python3 tools/mkst.py $@ AUTO/LEMONS.PRG=$(O)/LEMONS.PRG
test:
	tools/test.sh
data:
	python3 tools/gen.py
.PHONY: all test data

manual: test
	tools/manual.sh
.PHONY: manual
