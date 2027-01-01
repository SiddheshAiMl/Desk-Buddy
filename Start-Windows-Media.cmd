@echo off
cd /d "%~dp0"
powershell.exe -NoProfile -NonInteractive -WindowStyle Hidden -File "%~dp0Windows-Media.ps1" -Wifi
