@echo off
setlocal
cd /d "%~dp0"
set CC65=%USERPROFILE%\cc65
set PATH=%CC65%\bin;%PATH%

cl65 -O -t vic20 -C "%CC65%\cfg\vic20-32k.cfg" -o keytest.prg keytest.c
if errorlevel 1 exit /b 1

set VICE=%USERPROFILE%\GTK3VICE-3.10-win64\bin

"%VICE%\xvic.exe"  -joyopposite -memory all -autostart keytest.prg
