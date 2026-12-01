#!/bin/sh
# Construit les exécutables Windows 64 bits CLI + GUI depuis Linux/WSL avec clang et lld.
set -eu
cd "$(dirname "$0")"
./build.sh
clang --target=x86_64-pc-windows-msvc -DGUI_BUILD -ffreestanding -fno-builtin -fno-stack-protector -mno-stack-arg-probe -O2 -w -c ramzy.c -o build/ramzy_gui.obj
lld-link /nodefaultlib /entry:mainCRTStartup /subsystem:windows /out:RamzySimulatorGUI.exe build/ramzy_gui.obj build/kernel32.lib build/user32.lib build/gdi32.lib build/msimg32.lib build/gdiplus.lib build/winmm.lib
printf '%s\n' 'Compilation terminée : RamzySimulatorGUI.exe et RamzySimulator.exe'
