@echo off
setlocal

cd /d "%~dp0"
set "PATH=%~dp0runtime;%PATH%"

if not exist "%~dp0GeometryDash.exe" (
    echo GeometryDash.exe was not found next to this launcher.
    exit /b 1
)

start "" "%~dp0GeometryDash.exe"
