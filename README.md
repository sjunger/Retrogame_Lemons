# Lemons

Ein Puzzle-Spiel für Amiga und Atari ST: Führe marschierende Zitronen in den Limonadenkrug.
Eine Hommage an die Rettungs-Puzzles der frühen Neunziger mit eigenen Figuren, Fähigkeiten, Leveln, Grafiken und Musik.
Deutsch und Englisch, umschaltbar im Titelbild mit L.

> Fun-Spiel ohne großen Anspruch und als Tech-Demo gedacht.

| Datei | Inhalt |
|---|---|
| `dist/lemons.adf` | Amiga-Diskette, startet selbst |
| `dist/lemons.st` | Atari-ST-Diskette, startet selbst (Farbmonitor) |
| `dist/Lemons-Anleitung-DE.pdf` | Anleitung deutsch |
| `dist/Lemons-Manual-EN.pdf` | Anleitung englisch |

## Bauen

- `make` baut beide Disketten. Braucht Docker mit den Images `amigadev/crosstools:m68k-amigaos` und `eb-atari:1` (lokal gebaut im Projekt Dampf_und_Telegraf).
- `make test` spielt auf dem Mac alle Level mit einer Musterlösung durch und prüft, dass keines sich von selbst löst.
- `make manual` baut die PDF-Anleitungen (braucht `typst`).
- `make data` erzeugt Grafik, Schrift und Musik neu aus `tools/gen.py`.
- `make DEFS=-DAUTOPLAY O=build/t D=build/t` baut Testdisketten, die sich selbst spielen und Bildraten ausgeben.

## Aufbau

- `src/main.c`, `logic.c`, `terrain.c`, `gfx.c`, `sound.c`: gemeinsames Spiel für beide Rechner
- `src/levels.c`: Level, Texte und Farben. `src/solutions.c`: Musterlösungen für die Tests
- `src/amiga.c`, `src/atari.c`: Bild, Eingabe und Ton je Rechner (Schnittstelle in `plat.h`)

## Lizenz

Copyright (C) 2026 Stefan Junger

Lemons steht unter der GNU General Public License, Version 3 (GPL-3.0). Der vollständige Text steht in [LICENSE](LICENSE). Das Programm kommt ohne jede Gewährleistung.
