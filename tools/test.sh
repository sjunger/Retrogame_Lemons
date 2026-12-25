#!/bin/bash
# Baut das Mac-Testprogramm und prüft alle Level. Mit "bilder" zusätzlich build/levels.png und build/title.png.
cd "$(dirname "$0")/.." && mkdir -p build
echo 'extern int host_level, host_lang;' > build/host.h
clang -std=gnu99 -O1 -g -Wall -Wextra -fsanitize=address,undefined -DAUTOPLAY -DSTARTLEVEL=host_level -DSTARTLANG=host_lang -include build/host.h \
  src/{main,logic,terrain,gfx,sound,levels,solutions,data}.c tools/host.c -o build/host || exit 1
build/host pruefen & p=$!
if [ "$1" = bilder ]; then
  for n in {1..20}; do build/host bild $n ${2:-330} build/l$n.ppm & done; build/host titel build/t.ppm; 
  wait $p; r=$?; wait
  python3 tools/ppm2png.py build/levels.png build/l{1..20}.ppm
  python3 tools/ppm2png.py build/title.png build/t.ppm
else wait $p; r=$?; fi
exit $r
