@echo off
cd /d "%~dp0"
gcc -Iinclude src/main.c src/db/database.c src/db/lampu.c src/db/rekap.c src/db/ruangan.c src/ui/input.c src/ui/menu.c -o penerangan.exe && penerangan.exe
pause
