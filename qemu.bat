@echo off
REM Dell Latitude D630, 2 gigs ram
REM Press PageUp to stop the pc
REM Press PageDown to restart the pc
REM Press F12 to open terminal
cd /d "%~dp0"
qemu-system-x86_64.exe -m 2048 -cpu core2duo -nographic -kernel build/bin/x86_64/kernel.elf