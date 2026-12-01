@echo off
rem Compile RamzySimulator.exe (jeu graphique) sous Windows avec LLVM / clang.
rem Prerequis : winget install LLVM.LLVM   (ce script cherche tout seul clang dans C:\Program Files\LLVM\bin)
setlocal
cd /d "%~dp0"
if exist "%ProgramFiles%\LLVM\bin\clang.exe" set "PATH=%ProgramFiles%\LLVM\bin;%PATH%"
if exist "%ProgramFiles(x86)%\LLVM\bin\clang.exe" set "PATH=%ProgramFiles(x86)%\LLVM\bin;%PATH%"
if exist "%LOCALAPPDATA%\Programs\LLVM\bin\clang.exe" set "PATH=%LOCALAPPDATA%\Programs\LLVM\bin;%PATH%"
where clang >nul 2>nul
if errorlevel 1 (
  echo clang introuvable dans le PATH ni dans C:\Program Files\LLVM\bin.
  echo Verifie que LLVM est installe : ouvre un terminal et tape  dir "C:\Program Files\LLVM\bin\clang.exe"
  echo Sinon installe-le :  winget install LLVM.LLVM
  pause & exit /b 1
)
where lld-link >nul 2>nul
if errorlevel 1 ( echo lld-link introuvable : reinstalle LLVM. & pause & exit /b 1 )
if not exist build mkdir build
for %%d in (kernel32 user32 gdi32 msimg32 gdiplus winmm) do (
  where llvm-dlltool >nul 2>nul
  if errorlevel 1 ( llvm-lib /machine:x64 /def:build\%%d.def /out:build\%%d.lib ) else ( llvm-dlltool -m i386:x86-64 -d build\%%d.def -l build\%%d.lib )
  if errorlevel 1 ( echo ECHEC creation de build\%%d.lib & pause & exit /b 1 )
)
clang --target=x86_64-pc-windows-msvc -DGUI_BUILD -ffreestanding -fno-builtin -fno-stack-protector -mno-stack-arg-probe -O2 -w -c ramzy.c -o build\ramzy_gui.obj
if errorlevel 1 ( echo ECHEC clang & pause & exit /b 1 )
lld-link /nodefaultlib /entry:mainCRTStartup /subsystem:windows /out:RamzySimulator_clang.exe build\ramzy_gui.obj build\kernel32.lib build\user32.lib build\gdi32.lib build\msimg32.lib build\gdiplus.lib build\winmm.lib
if errorlevel 1 ( echo ECHEC lld-link & pause & exit /b 1 )
echo.
echo OK : RamzySimulator_clang.exe est cree. Lance-le.
pause
