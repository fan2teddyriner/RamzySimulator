#!/bin/sh
# Compile RamzySimulator.exe (Windows x64, sans CRT) depuis Linux/WSL avec clang + lld + llvm-dlltool.
set -e
mkdir -p build
if command -v llvm-dlltool >/dev/null 2>&1; then
  llvm-dlltool -m i386:x86-64 -d build/kernel32.def -l build/kernel32.lib
elif [ ! -s build/kernel32.lib ]; then
  echo "Erreur: llvm-dlltool absent et build/kernel32.lib introuvable." >&2
  exit 1
fi
clang --target=x86_64-pc-windows-msvc -ffreestanding -fno-builtin -fno-stack-protector -mno-stack-arg-probe -O2 -Wall -Wno-unused-function -Wno-misleading-indentation -c ramzy.c -o build/ramzy.obj
lld-link /nodefaultlib /entry:mainCRTStartup /subsystem:console /out:RamzySimulator.exe build/ramzy.obj build/kernel32.lib
# Version Linux de test : gcc -O2 -o ramzy ramzy.c
