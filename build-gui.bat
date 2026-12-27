@echo off
setlocal
cd /d "%~dp0"
windres -I. gui.rc gui_res.o
if errorlevel 1 (
  echo Resource compile failed.
  exit /b 1
)
gcc -g -O0 -std=c99 -municode -mwindows -Wall -Wextra -Iinclude src/common.c src/lookup.c src/storage.c src/room.c src/member.c src/price.c src/reading.c src/billing.c src/report.c src/payment.c src/arrears.c src/member_elec.c src/notice.c src/settings.c src/dataman.c src/globals.c src/gui.c gui_res.o -lcomctl32 -lm -o iot-store-gui.exe
if errorlevel 1 (
  echo Build failed.
  exit /b 1
)
echo Build OK: iot-store-gui.exe
endlocal
