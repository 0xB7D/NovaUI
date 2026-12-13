@echo off
cd /d "%~dp0"
if not exist build\NovaShowcase.exe (
    call build.bat
    if errorlevel 1 exit /b 1
)
start "" "%~dp0build\NovaShowcase.exe"
