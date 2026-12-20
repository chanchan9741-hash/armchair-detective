<div align="center">

# Armchair Detective — Lucien's Casebook

**Episode 1: Murder at Surbiton Manor**

[한국어](../README.md) · **English** · [日本語](README.ja.md)

[![C++20](https://img.shields.io/badge/C%2B%2B-20-00599C?style=flat-square&logo=cplusplus&logoColor=white)](https://en.cppreference.com/w/cpp/20)
[![Platform](https://img.shields.io/badge/Platform-Windows%20%28Win32%20%2F%20GDI%2B%29-0078D6?style=flat-square&logo=windows&logoColor=white)](#build--run)
[![Languages](https://img.shields.io/badge/Languages-KO%20%7C%20EN%20%7C%20JA-D4A843?style=flat-square)](#key-features)
[![AI Engine](https://img.shields.io/badge/AI-Ollama%20%2B%20Offline%20Engine-2EA043?style=flat-square)](#configuration-configini)
[![License](https://img.shields.io/badge/License-MIT-blue?style=flat-square)](../LICENSE)

<br>

<img src="screenshots/title_ko.jpg" alt="Armchair Detective Title Screen" width="840">

</div>

---

## Overview

**Lonidia, 2129.**  
On a rain-slicked afternoon on Silvius Street, armchair detective **Lucien** and his field **assistant (the player)** take on the locked-room murder of **Earl Arthur of Surbiton**.

1. **Field Investigation (1:00 PM –)** — Explore the drawing room, study, garden, and servants' quarters to gather testimony and physical clues.
2. **Deep Deduction Session (5:00 PM)** — Sit across from Lucien and argue **three core contradictions** in the case using free-form natural language.

> The Korean script is faithfully preserved from the original manuscript (`docs/대사 1.txt`).

---

## Screenshots

| English Visual Novel UI | Manor Navigation Map |
| :---: | :---: |
| ![English Dialogue](screenshots/dialogue_en.jpg) | ![Manor Map](screenshots/manor_ko.jpg) |
| **5:00 PM AI / Logic Deduction Session** | **Korean Dialogue UI (Original Script)** |
| ![Deduction Session](screenshots/deduction_ko.jpg) | ![Korean Dialogue](screenshots/dialogue_ko.jpg) |

<details>
<summary>Preview Japanese (JA) Casebook UI</summary>
<div align="center">
<img src="screenshots/casebook_ja.jpg" alt="Japanese Casebook" width="680">
</div>
</details>

---

## Key Features

- **Victorian Visual Novel UI & Lightweight Rendering**  
  Built on native Win32 + GDI+ (1280×720) with `PixelFormat32bppPARGB` pre-scaled asset caching, a persistent 32-bit DIB double buffer, idle timer throttling, and Windows dark title bar integration.
- **Dual Deduction Engine (Ollama Local AI + Built-in Logic Engine)**  
  - When [Ollama](https://ollama.com) is running, `deepseek-r1:8b` evaluates your free-form deductions in real time (lazy-warmed when entering the 5:00 PM session to keep startup instant).
  - When Ollama is absent or offline, the game seamlessly falls back to a **built-in causal logic verifier**, allowing 100% completion without external setup.
- **Live 3-Language Switching (Korean / English / Japanese)**  
  Switch instantly between `KO`, `EN`, and `JA` from the title screen or the in-game top HUD. Fonts, typewriter audio blips, AI prompts, and offline logic checks all adapt live and persist to `config.ini`.
- **Faithful Original Scenario**  
  The Korean storyline (`src/storyline_ko.cpp`) retains the verbatim dialogue from `docs/대사 1.txt`, accompanied by full English and Japanese scripts.
- **Investigation QoL**  
  Character & clue Casebook (`C` / `Tab`), Dialogue Backlog (`L`), Manor Map (`M`), 3 Save/Load slots (`S`), and Audio toggle (`V`).

---

## Project Structure

```text
Armchair detective/
├── src/
│   ├── main.cpp             # Window, GDI+ rendering, UI, state machine, save/load
│   ├── game_types.h         # Shared enums, structs, and path helpers
│   ├── localization.h       # KO / EN / JA UI strings and language persistence
│   ├── audio_manager.h      # BGM, SFX, typing blips, and mute state
│   ├── ai_engine.h/.cpp     # Ollama LLM integration & built-in logic fallback
│   ├── storyline.h/.cpp     # Common scenario interface & clue database
│   ├── storyline_ko.cpp     # Korean original script (from docs/대사 1.txt)
│   ├── storyline_en.cpp     # English script
│   └── storyline_ja.cpp     # Japanese script
├── assets/
│   ├── backgrounds/         # Scene backgrounds (6 PNGs)
│   ├── characters/          # Character sprites (incl. 5 Lucien expressions, 10 total)
│   ├── music/               # Background music (2 MP3s)
│   └── sfx/                 # Sound effects & text blips (5 WAVs)
├── docs/
│   ├── 대사 1.txt           # Original Day 1 manuscript (Korean)
│   ├── 대사 2_초안.txt      # Day 2 draft (Korean)
│   ├── README.en.md         # This file
│   ├── README.ja.md         # Japanese README
│   └── screenshots/         # README screenshots
├── config.ini               # Language & AI engine settings
├── build.bat                # MinGW-w64 g++ static build script
├── run.bat                  # Launcher (auto-starts Ollama if installed)
├── setup_ai.bat             # Optional Ollama + deepseek-r1:8b setup wizard
├── CMakeLists.txt           # CMake build configuration
└── LICENSE                  # MIT License
```

---

## Build & Run

### Requirements
- **OS**: Windows 10 / 11
- **Compiler**: MinGW-w64 (`g++` C++20) or MSVC + CMake 3.20+
- *(Optional)* [Ollama](https://ollama.com) + `deepseek-r1:8b` (~5 GB disk space) for local LLM deduction grading

### 1. Build

**MinGW-w64 (`g++`)**
```bat
build.bat
```
Produces a statically linked `chair_sherlock.exe` in the repository root.

**CMake**
```powershell
cmake -B build
cmake --build build --config Release
```

### 2. Run

- Launch **`run.bat`** (auto-checks/starts Ollama if installed) or **`chair_sherlock.exe`** directly.
- *(Optional)* To enable local LLM deduction, run **`setup_ai.bat`** or pull the model manually:
  ```powershell
  ollama pull deepseek-r1:8b
  ```
  You can play through the entire game without Ollama using the built-in logic engine.

---

## Configuration (`config.ini`)

| Section | Key | Default | Description |
| :--- | :--- | :--- | :--- |
| `[GAME_SETTINGS]` | `LANGUAGE` | `KO` | Active UI/script language (`KO`, `EN`, `JA`) — auto-saved when switched in-game |
| `[AI_SETTINGS]` | `MODE` | `OLLAMA` | Deduction engine mode |
| `[AI_SETTINGS]` | `CHAT_MODEL` | `gemma2:2b` | Auxiliary Ollama chat model |
| `[AI_SETTINGS]` | `REASONING_MODEL` | `deepseek-r1:8b` | Ollama model used during the 5:00 PM deduction session |
| `[AI_SETTINGS]` | `OLLAMA_HOST` | `127.0.0.1` | Ollama server host |
| `[AI_SETTINGS]` | `OLLAMA_PORT` | `11434` | Ollama server port |

---

## Controls

| Key / Input | Action |
| :--- | :--- |
| `Space` / `Enter` / Click | Advance dialogue (skip typewriter animation if active) |
| `1` – `6` / Click | Select choices, inspect, or move between rooms |
| `M` | Open / close Manor Map |
| `L` | Open / close Dialogue Backlog |
| `C` / `Tab` | Open / close Casebook (characters & clues) |
| `S` | Open / close Save / Load menu (3 slots) |
| `V` | Toggle Audio ON / OFF |
| `↑` / `↓` / Mouse Wheel | Scroll Casebook & Backlog |
| `Esc` | Close active modal |

---

## Troubleshooting & Notes

- **Playing without Ollama**  
  If Ollama is not detected, the deduction badge automatically switches to the built-in logic engine so all three reasoning stages remain fully playable.
- **Inspecting deduction logs**  
  Engine requests and grading results during the deduction session are logged to `ai_deduction.log` next to the executable.
- **Save file location**  
  Save slots are stored in the `save/` folder next to the executable.

---

## License

[MIT License](../LICENSE)
