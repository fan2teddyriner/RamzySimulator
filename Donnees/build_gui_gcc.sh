#!/bin/sh
# Alternative à build_gui.sh : fabrique RamzySimulator.exe (version graphique) avec gcc + binutils (Linux / WSL), sans clang ni mingw.
set -e
python3 mkpe.py . RamzySimulator.exe /tmp/ramzy_build
