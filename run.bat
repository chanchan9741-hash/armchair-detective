@echo off
setlocal
cd /d "%~dp0"
set "PATH=%LOCALAPPDATA%\Programs\Ollama;%PATH%"

REM Optional: auto-start Ollama server if installed
where ollama >nul 2>nul
if not errorlevel 1 (
    curl.exe -s http://127.0.0.1:11434 >nul 2>nul
    if errorlevel 1 (
        start "" /b ollama serve >nul 2>nul
        timeout /t 2 /nobreak >nul
    )
)

start "" "chair_sherlock.exe"
