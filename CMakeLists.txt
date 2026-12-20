cmake_minimum_required(VERSION 3.20)
project(ArmchairDetective LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(chair_sherlock WIN32
    src/main.cpp
    src/ai_engine.cpp
    src/storyline.cpp
    src/storyline_ko.cpp
    src/storyline_en.cpp
    src/storyline_ja.cpp
)

target_link_libraries(chair_sherlock PRIVATE gdiplus gdi32 user32 winmm winhttp)

if(MSVC)
    target_compile_options(chair_sherlock PRIVATE /utf-8)
endif()
