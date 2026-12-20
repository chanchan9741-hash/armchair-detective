@echo off
chcp 65001 > nul
cd /d "%~dp0"
echo [Build] Compiling Armchair Detective (C++20 / Win32 + GDI+)...
g++ -std=c++20 -O2 src/main.cpp src/ai_engine.cpp src/storyline.cpp src/storyline_ko.cpp src/storyline_en.cpp src/storyline_ja.cpp -o chair_sherlock.exe -static -static-libgcc -static-libstdc++ -lgdiplus -lgdi32 -luser32 -lwinmm -lwinhttp -mwindows
if %ERRORLEVEL% equ 0 (
    echo [Build Success] chair_sherlock.exe built successfully.
) else (
    echo [Build Failed] Please check the compiler messages above.
    exit /b 1
)
