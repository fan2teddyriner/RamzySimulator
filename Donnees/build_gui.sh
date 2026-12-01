#!/bin/sh
# Compile RamzySimulatorGUI.exe (interface graphique 2D, Windows x64, sans CRT)
# Même chaîne d'outils que build.sh : clang + lld + llvm-dlltool (Linux / WSL).
set -e
mkdir -p build
for d in kernel32 user32 gdi32 msimg32 gdiplus winmm; do
  if command -v llvm-dlltool >/dev/null 2>&1; then
    llvm-dlltool -m i386:x86-64 -d build/$d.def -l build/$d.lib
  elif [ ! -s build/$d.lib ]; then
    echo "Erreur: llvm-dlltool absent et build/$d.lib introuvable." >&2
    exit 1
  fi
done
clang --target=x86_64-pc-windows-msvc -DGUI_BUILD -ffreestanding -fno-builtin -fno-stack-protector -mno-stack-arg-probe \
  -O2 -Wall -Wno-unused-function -Wno-unused-variable -Wno-misleading-indentation -c ramzy.c -o build/ramzy_gui.obj
lld-link /nodefaultlib /entry:mainCRTStartup /subsystem:windows /out:RamzySimulatorGUI.exe \
  build/ramzy_gui.obj build/kernel32.lib build/user32.lib build/gdi32.lib build/msimg32.lib build/gdiplus.lib build/winmm.lib
echo "OK -> RamzySimulatorGUI.exe"
# Test de l'interface sous Linux (rendu en images, sans Windows) :
#   gcc -O1 -DGUI_BUILD -o guitest ramzy.c && ./guitest && python3 render.py /tmp/shots
