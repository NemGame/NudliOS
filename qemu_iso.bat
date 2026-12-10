@echo off
REM Dell Latitude D630, 2 gigs ram
REM Press PageUp to stop the pc
REM Press PageDown to restart the pc
REM Press F12 to open terminal
cd /d "%~dp0"
set /p VERSION=<VERSION
qemu-system-x86_64.exe -m 2048 -cpu core2duo -display sdl -monitor none -cdrom build/bin/x86_64/nudlios_v%VERSION%.iso -boot order=d