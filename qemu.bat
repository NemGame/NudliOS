@echo off
REM Dell Latitude D630, 2 gigs ram
cd /d "%~dp0"
qemu-system-x86_64.exe -m 2048 -cpu core2duo -nographic -kernel build/bin/x86_64/kernel.elf