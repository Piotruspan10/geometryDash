@echo off
setlocal
set "GAME_DIR=%~dp0.."
cd /d "%GAME_DIR%"
set "PATH=%~dp0;%PATH%"
"%GAME_DIR%\GeometryDash.exe"
