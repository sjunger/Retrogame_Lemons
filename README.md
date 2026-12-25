# Lemons

[Deutsch](#deutsch) · [English](#english)

<p align="center">
  <img src="docs/screenshots/titel.png" width="48%" alt="Titelbild / Title screen">
  <img src="docs/screenshots/level07.png" width="48%" alt="Level 7: Ranke trifft Schale / Vine meets peel">
</p>
<p align="center"><em>Titelbild und Level 7 auf dem Amiga · Title screen and level 7 on the Amiga</em></p>

## Deutsch

Ein Puzzle-Spiel für Amiga und Atari ST: Führe marschierende Zitronen in den Limonadenkrug.
Eine Hommage an die Rettungs-Puzzles der frühen Neunziger mit eigenen Figuren, Fähigkeiten, Leveln, Grafiken und Musik.
Deutsch und Englisch, umschaltbar im Titelbild mit L.

> Fun-Spiel ohne großen Anspruch und als Tech-Demo gedacht.

Fertige Disketten zum Herunterladen: [Releases](https://github.com/sjunger/Retrogame_Lemons/releases/latest)

| Datei | Inhalt |
|---|---|
| `dist/lemons.adf` | Amiga-Diskette, startet selbst |
| `dist/lemons.st` | Atari-ST-Diskette, startet selbst (Farbmonitor) |
| `dist/Lemons-Anleitung-DE.pdf` | Anleitung deutsch |
| `dist/Lemons-Manual-EN.pdf` | Anleitung englisch |

### Bauen

- `make` baut beide Disketten. Braucht Docker mit den Images `amigadev/crosstools:m68k-amigaos` und `eb-atari:1` (lokal gebaut im Projekt Dampf_und_Telegraf).
- `make test` spielt auf dem Mac alle Level mit einer Musterlösung durch und prüft, dass keines sich von selbst löst.
- `make manual` baut die PDF-Anleitungen (braucht `typst`).
- `make data` erzeugt Grafik, Schrift und Musik neu aus `tools/gen.py`.
- `make DEFS=-DAUTOPLAY O=build/t D=build/t` baut Testdisketten, die sich selbst spielen und Bildraten ausgeben.

### Aufbau

- `src/main.c`, `logic.c`, `terrain.c`, `gfx.c`, `sound.c`: gemeinsames Spiel für beide Rechner
- `src/levels.c`: Level, Texte und Farben. `src/solutions.c`: Musterlösungen für die Tests
- `src/amiga.c`, `src/atari.c`: Bild, Eingabe und Ton je Rechner (Schnittstelle in `plat.h`)

### Lizenz

Copyright (C) 2026 Stefan Junger

Lemons steht unter der GNU General Public License, Version 3 (GPL-3.0). Der vollständige Text steht in [LICENSE](LICENSE). Das Programm kommt ohne jede Gewährleistung.

## English

A puzzle game for Amiga and Atari ST: guide marching lemons into the lemonade jug.
A tribute to the rescue puzzles of the early nineties, with its own characters, skills, levels, graphics and music.
German and English; press L on the title screen to switch.

> A just-for-fun game with no great ambitions, meant as a tech demo.

Ready-made disks to download: [Releases](https://github.com/sjunger/Retrogame_Lemons/releases/latest)

| File | Contents |
|---|---|
| `dist/lemons.adf` | Amiga disk, boots by itself |
| `dist/lemons.st` | Atari ST disk, boots by itself (colour monitor) |
| `dist/Lemons-Anleitung-DE.pdf` | Manual in German |
| `dist/Lemons-Manual-EN.pdf` | Manual in English |

### Building

- `make` builds both disks. It needs Docker with the images `amigadev/crosstools:m68k-amigaos` and `eb-atari:1` (built locally in the Dampf_und_Telegraf project).
- `make test` plays through every level on the Mac using a model solution and checks that none of them solves itself.
- `make manual` builds the PDF manuals (needs `typst`).
- `make data` regenerates graphics, font and music from `tools/gen.py`.
- `make DEFS=-DAUTOPLAY O=build/t D=build/t` builds test disks that play themselves and print frame rates.

### Structure

- `src/main.c`, `logic.c`, `terrain.c`, `gfx.c`, `sound.c`: the game itself, shared by both machines
- `src/levels.c`: levels, texts and colours. `src/solutions.c`: model solutions for the tests
- `src/amiga.c`, `src/atari.c`: display, input and sound for each machine (interface in `plat.h`)

### Licence

Copyright (C) 2026 Stefan Junger

Lemons is licensed under the GNU General Public License, version 3 (GPL-3.0). See [LICENSE](LICENSE) for the full text. The program comes with absolutely no warranty.
