#!/bin/bash
# Baut die PDF-Anleitungen (braucht typst; vorher tools/test.sh)
cd "$(dirname "$0")/.." && python3 tools/pics.py && mkdir -p dist &&
typst compile --root . --input lang=de docs/manual.typ dist/Lemons-Anleitung-DE.pdf &&
typst compile --root . --input lang=en docs/manual.typ dist/Lemons-Manual-EN.pdf
