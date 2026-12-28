@echo off
rem Doble clic, o arrastra encima "arrest of a stone buddha.exe" / Double-click, or drop the Steam .exe here
chcp 65001 >nul
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%~dp0preparar.ps1" "%~1"
set R=%errorlevel%
echo.
if not defined SIN_PAUSA pause
exit /b %R%
