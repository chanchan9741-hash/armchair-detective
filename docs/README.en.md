<div align="center">

# Armchair Detective — Lucien's Casebook

**Episode 1: Murder at Surbiton Manor**

[한국어](../README.md) · **English** · [日本語](README.ja.md)

[![C++20](https://img.shields.io/badge/C%2B%2B-20-00599C?style=flat-square&logo=cplusplus&logoColor=white)](https://en.cppreference.com/w/cpp/20)
[![Win32 GDI+](https://img.shields.io/badge/UI-Win32%20%2F%20GDI%2B-0078D6?style=flat-square&logo=windows&logoColor=white)](#tech-stack)
[![WinHTTP](https://img.shields.io/badge/HTTP-WinHTTP%20Native-512BD4?style=flat-square)](#tech-stack)
[![AI Engine](https://img.shields.io/badge/AI-Ollama%20%C2%B7%20DeepSeek--R1%3A8B-2EA043?style=flat-square)](#core-engineering--troubleshooting-star)
[![Languages](https://img.shields.io/badge/Languages-KO%20%7C%20EN%20%7C%20JA-D4A843?style=flat-square)](#core-engineering--troubleshooting-star)
[![Zero External Deps](https://img.shields.io/badge/Dependencies-Zero%203rd--Party-6E7681?style=flat-square)](#project-overview)
[![License](https://img.shields.io/badge/License-MIT-blue?style=flat-square)](../LICENSE)

<br>

<img src="screenshots/title_ko.jpg" alt="Armchair Detective Title Screen" width="840">

<br>

[Overview](#project-overview) · [Tech Stack](#tech-stack) · [Architecture](#system-architecture) · [Engineering (STAR)](#core-engineering--troubleshooting-star) · [Screenshots](#screenshots) · [Structure](#project-structure) · [Build & Run](#build--run) · [Controls](#controls)

</div>

---

## Project Overview

**Lonidia, 2129.**  
On a rain-slicked afternoon on Silvius Street, armchair detective **Lucien** and his field **assistant (the player)** investigate the locked-room murder of **Earl Arthur of Surbiton** in a **native C++20 interactive mystery adventure**.

| Metric | Details |
| :--- | :--- |
| **Project Type** | Native C++20 visual novel mystery game (local LLM + offline dual deduction engine) |
| **Codebase Scale** | **11 C++20 source/header files · ~6,030 LoC** (**0** third-party libraries, single static executable) |
| **Core Systems** | Custom Win32/GDI+ rendering pipeline · WinHTTP local LLM client & JSON parser · Live 3-language i18n · State machine & Save/Load |
| **Performance** | **846ms** startup · **0.78%** title idle CPU · **2.34%** dialogue idle CPU |
| **Environment** | Windows 10/11 · MinGW-w64 (`g++` C++20) / MSVC + CMake 3.20+ |

### Gameplay Loop
1. **Field Investigation (1:00 PM –)** — Explore the drawing room, study, garden, and servants' quarters to gather testimony and physical clues.
2. **Deep Deduction Session (5:00 PM)** — Sit across from Lucien and argue **three core contradictions** in the case using free-form natural language.

> The Korean script (`src/storyline_ko.cpp`) faithfully preserves the verbatim manuscript from `docs/대사 1.txt`.

---

## Tech Stack

Every subsystem—rendering, networking, concurrency, audio, and i18n—is engineered with **standard C++20 and native Windows APIs** with zero external dependencies.

| Category | Tech / API | Usage | Rationale |
| :--- | :--- | :--- | :--- |
| **Core & Build** | `C++20`, `MinGW-w64 (g++ -O2 -static)`, `CMake 3.20+`, `Batch` | Game engine, state machine, static build scripts | Ships as a single standalone `.exe` with no runtime DLLs and fine-grained memory/thread control |
| **Graphics & UI** | `Win32 API`, `GDI+` (`PixelFormat32bppPARGB`, `CreateDIBSection`), `DWM API` (dynamic `dwmapi.dll`) | 1280×720 Victorian UI, double buffering, crossfades, dark titlebar | Lightweight native UI without a heavy engine; eliminates alpha-blending artifacts |
| **AI & Networking** | `Ollama REST API`, `DeepSeek-R1:8B`, `WinHTTP`, Custom JSON/UTF-8 Parser | Free-form deduction grading, `<think>` parsing, lazy warmup/unload | Zero HTTP/JSON deps; local LLM provides free, private, offline-capable grading |
| **Fallback & Safety** | Custom Causal-Logic Engine (`evaluateOfflineLogic`), Prompt-Injection Filter | Automatic offline fallback, jailbreak & trivial-question blocking | Guarantees 100% completion without Ollama and prevents LLM rubric gaming |
| **Concurrency** | `std::thread`, `std::mutex`, `std::atomic`, `PostMessage` (`WM_APP_DEDUCTION_RESULT`) | Async deduction evaluation, background Ollama probe/warmup | Keeps the Win32 UI thread 100% non-blocking during multi-second LLM inference |
| **Audio** | `WinMM` (`mciSendStringW`, `PlaySoundW` `SND_MEMORY`) | Looping MP3 BGM, per-speaker in-memory WAV typing blips & SFX | Low-latency typewriter SFX without disk I/O and instant mute toggling |
| **i18n & Storage** | UTF-16 (`std::wstring`) / UTF-8 bridge, `GetPrivateProfile*` (`config.ini`), Custom Save Slots | Live KO/EN/JA switching, config & 3-slot save persistence | Instant runtime language switch without restart and reliable state recovery |

---

## System Architecture

```mermaid
flowchart LR
    subgraph UI["UI & Rendering Layer"]
        WL["Win32 Message Loop"]
        GR["GDI+ Renderer (PARGB Cache & DIB Backbuffer)"]
        DWM["DWM Dark Titlebar (dwmapi.dll)"]
    end

    subgraph CORE["Core Engine (GameEngine)"]
        SM["State Machine & Investigation Flags"]
        SR["Script Runner (KO / EN / JA)"]
        LOC["Localization & Save/Load (config.ini, save/)"]
        AUD["AudioManager (WinMM MCI + WAV)"]
    end

    subgraph AI["Async Deduction Pipeline"]
        WT["Worker Thread (std::thread)"]
        GF["Guardrail (Injection / Question Filter)"]
        OL["Ollama Client (WinHTTP /api/generate · DeepSeek-R1:8B)"]
        OLG["Offline Causal-Logic Engine"]
    end

    WL --> SM
    SM --> GR
    SM --> AUD
    SM --> LOC
    SR --> SM
    SM -. "Submit hypothesis" .-> WT
    WT --> GF
    GF -- "Valid" --> OL
    OL -. "Fallback if offline" .-> OLG
    OL -- "PostMessage (WM_APP_DEDUCTION_RESULT)" --> WL
    OLG -- "PostMessage (WM_APP_DEDUCTION_RESULT)" --> WL
    GF -- "Blocked (0 pts)" --> WL
    DWM -. "Window frame" .-> WL
```

- **Decoupled UI & AI**: The Win32 UI thread handles rendering and input only. Deduction evaluation and Ollama probes execute on detached `std::thread` workers and marshal results back via `PostMessage(WM_APP_DEDUCTION_RESULT)`.
- **Rendering Pipeline**: Source PNGs are pre-scaled into `PixelFormat32bppPARGB` at load time, composited onto a persistent 32-bit DIB backbuffer, and presented with a single `BitBlt`.

---

## Core Engineering & Troubleshooting (STAR)

### Before / After Impact Summary

| Area | Before | After | Key Technique |
| :--- | :--- | :--- | :--- |
| **Cold Startup** | ~4.2s (eager 5 GB LLM warmup + raw decode) | **846ms** *(~80% faster)* | 800ms lightweight HTTP probe + lazy 5:00 PM warmup |
| **Title Idle CPU** | ~20% (fixed 60 FPS full-scene redraw) | **0.78%** *(~96% lower)* | `33ms` timer + 0 Hz idle throttling |
| **Dialogue Idle CPU** | ~18% (per-frame bicubic resampling) | **2.34%** *(~87% lower)* | `PixelFormat32bppPARGB` pre-scale cache + persistent DIB backbuffer |
| **Deduction Reliability** | Unplayable without Ollama · UI freeze on sync calls | **100% offline completion · 0 UI freezes** | `std::thread` + `PostMessage` + built-in causal-logic fallback |
| **Rendering Fidelity** | White speckles on translucent modals · white titlebar | **0 pixel artifacts · dark titlebar** | Unified `CreateDIBSection` 32bpp PARGB + dynamic `dwmapi.dll` |
| **Deps & Localization** | Hardcoded single language · external lib risk | **0 third-party deps · live KO/EN/JA switch** | Native WinHTTP/JSON parser · isolated language modules |

---

### 1. Eliminating GDI+ Real-Time Resampling Bottlenecks & Input Lag
> Files: [`src/main.cpp`](../src/main.cpp) · [`src/ai_engine.cpp`](../src/ai_engine.cpp)

- **Situation**: Real-time bicubic resampling of 2–3 MB PNGs every frame, combined with a fixed 60 FPS (`16ms`) timer redrawing idle screens, pushed CPU usage near ~20% and caused noticeable mouse/keyboard lag. Eagerly warming a 5 GB LLM at launch further delayed the title screen past 4 seconds.
- **Task**: Eliminate perceived input lag on pure Win32 + GDI+ without migrating to Direct2D/SDL2, keeping idle CPU below 3% and startup under 1 second.
- **Action**:
  - *Trade-off*: Kept GDI+ instead of migrating engines to preserve single-`.exe` deployment and existing rendering code.
  1. **Pre-scaled and cached** backgrounds (1280×720), character sprites, manor thumbnails (104×62), and radial glows as `PixelFormat32bppPARGB` at load time.
  2. Replaced per-paint buffer reallocation with a persistent **32-bit DIB backbuffer (`CreateDIBSection` + `BitBlt`)**.
  3. Tuned the frame timer to `33ms` (~30 FPS) and applied **idle throttling** (0 Hz on title, ~2.5 Hz in dialogue when no animation/typing/fade is active).
  4. Replaced eager launch warmup with an **800ms lightweight HTTP probe (`probeOllamaAsync`)**, deferring `warmupAiModel` until entering the 5:00 PM deduction session (**lazy warmup**).
- **Result**: Startup ~4.2s → **846ms**, title idle CPU ~20% → **0.78%**, dialogue idle CPU ~18% → **2.34%**, eliminating input lag completely.
- **Key Takeaway**: *"Profiling and removing the true bottlenecks—per-frame resampling, idle redraws, and eager initialization—delivers low-latency performance even on native GDI+."*

---

### 2. Zero-Dependency Async Local LLM Pipeline, Guardrails & Offline Fallback
> Files: [`src/ai_engine.cpp`](../src/ai_engine.cpp)

- **Situation**: Grading free-form deductions with a local LLM (`deepseek-r1:8b`) introduced four constraints: (1) unplayable without Ollama installed, (2) prompt-injection and trivial-question exploits, (3) UI freezing during multi-second inference, and (4) zero external HTTP/JSON libraries.
- **Task**: Build a non-blocking, exploit-resistant, zero-dependency grading pipeline with guaranteed 100% offline completion.
- **Action**:
  - *Trade-off*: Implemented native `WinHTTP` and a minimal custom JSON parser instead of `libcurl` + `nlohmann/json` to keep the static binary lightweight and self-contained.
  1. Built a native **`WinHTTP` REST client**, a **custom JSON parser** with UTF-8/`\uXXXX` decoding, and a DeepSeek-R1 **`<think>` tag splitter**.
  2. Offloaded grading to **`std::thread` workers**, returning results via **`PostMessage(WM_APP_DEDUCTION_RESULT)`** for a fully non-blocking UI thread.
  3. Added a 3-language **prompt-injection and trivial-question guardrail** that rejects exploits at 0 pts before calling the LLM.
  4. Implemented a 3-language **causal-logic fallback verifier (`evaluateOfflineLogic`)** when Ollama is unreachable, and sent `keep_alive: 0` on exit to free VRAM/RAM.
- **Result**: **100% game completion** with or without Ollama, **0 UI freezes** during inference, and structured diagnostics in `ai_deduction.log`.
- **Key Takeaway**: *"AI features should bake in graceful degradation and input guardrails by default so core gameplay never breaks when models are offline or inputs are adversarial."*

---

### 3. Fixing GDI+ Alpha Artifacts & Building a Victorian Design System
> Files: [`src/main.cpp`](../src/main.cpp)

- **Situation**: Premultiplied alpha mismatches caused white pixel speckles on translucent modal overlays, while the default white Windows titlebar and fixed-width nameplates broke Victorian immersion.
- **Task**: Create a cohesive 2129 Victorian mystery design system and eliminate all translucent compositing artifacts.
- **Action**:
  - *Trade-off*: Unified the backbuffer pixel format instead of retreating to flat opaque popups, preserving visual depth.
  1. Standardized the backbuffer (`CreateDIBSection`) and all cached bitmaps on **`PixelFormat32bppPARGB`** to fix alpha blending.
  2. Built `Theme` color tokens (Brass / Parchment / Sepia / Emerald / Crimson), dynamic measured nameplates, a 3-step deduction stepper, manor thumbnail cards, background crossfades, and smooth speaker focus interpolation (`leftFocus` / `rightFocus`).
  3. Dynamically loaded `dwmapi.dll` via `LoadLibrary` / `GetProcAddress` to apply `DwmSetWindowAttribute` **dark titlebar** styling safely across Windows versions.
- **Result**: **0** overlay pixel artifacts and a cohesive, smooth Victorian UI across every screen.
- **Key Takeaway**: *"Low-level graphics defects like pixel-format mismatches are cheaper to maintain when solved at the pipeline level rather than patched around."*

---

### 4. Lossless Live 3-Language Switching (KO / EN / JA)
> Files: [`src/localization.h`](../src/localization.h) · [`src/storyline_ko.cpp`](../src/storyline_ko.cpp) · [`src/storyline_en.cpp`](../src/storyline_en.cpp) · [`src/storyline_ja.cpp`](../src/storyline_ja.cpp) · [`src/ai_engine.cpp`](../src/ai_engine.cpp) · [`src/audio_manager.h`](../src/audio_manager.h)

- **Situation**: The original Korean manuscript (`docs/대사 1.txt`) was tightly coupled in a single-language codebase, yet the game needed instant English/Japanese switching without restart while keeping the Korean text 100% verbatim.
- **Task**: Refactor UI, scripts, casebook DB, fonts, typing SFX, AI rubrics, and offline logic checks for lossless runtime switching.
- **Action**:
  - *Trade-off*: Used compiled per-language modules (`storyline_ko/en/ja.cpp`) instead of external JSON/CSV files to eliminate missing-asset/encoding failures and keep single-`.exe` integrity.
  1. Extracted UI strings into `localization.h` and isolated `storyline_ko.cpp` **100% untouched**.
  2. Preserved live progression state (unlock flags, dialogue cursor, deduction step) across switches while updating fonts, speaker blips (`AudioManager::playTextBlip`), and `config.ini`.
  3. Extended LLM grading prompts, score parsing (`점수:` / `Score:` / `スコア:`), and offline keyword rules symmetrically across all 3 languages.
- **Result**: Instant **KO / EN / JA switching** without restart, **100% verbatim Korean script fidelity**, and consistent deduction behavior in every language.
- **Key Takeaway**: *"True localization extends beyond string replacement—fonts, audio mappings, LLM prompts, and parsers must share clean data boundaries."*

---

### 5. Deterministic State Machine, 3-Slot Save Serialization & Zero-I/O Audio
> Files: [`src/main.cpp`](../src/main.cpp) · [`src/audio_manager.h`](../src/audio_manager.h) · [`src/game_types.h`](../src/game_types.h)

- **Situation**: Multi-room exploration (drawing room, study, garden, servants' quarters), conditional clue/topic unlocks, backlog, and save/load interacted tightly, creating state-desync risk. Loading WAV blips from disk on each typed character would also risk I/O stutter.
- **Task**: Deliver predictable state transitions, reliable 3-slot persistence, and zero-runtime-disk-I/O audio without a game framework.
- **Action**:
  1. Modeled transitions with a 2-layer `InterMode` × `ManorLocation` state machine and explicit unlock flags (`topicDone*`, `studyExamined`, `deductionCleared`).
  2. Serialized progression flags, room, dialogue context, deduction step, and timestamps into 3 slots under `save/`.
  3. Preloaded all 5 WAVs into `std::vector<char>` memory during `AudioManager::init()` for zero-latency `PlaySoundW(..., SND_ASYNC | SND_MEMORY)` playback, controlling looping MP3 BGM and mute toggle (`V`) via `mciSendStringW`.
- **Result**: **0** state-desync bugs across explore → save → load → deduce flows, **0** runtime disk I/O calls for typing SFX, and clean mute/shutdown teardown.
- **Key Takeaway**: *"Explicitly modeling state transitions and resource lifetimes gives you framework-grade reliability and responsiveness in plain C++."*

<details>
<summary><b>Resume-Ready Highlights (Copy-Paste)</b></summary>

- **Architected & shipped a native C++20 mystery game engine (~6,030 LoC, 0 external deps)**: Built rendering, networking, audio, i18n, and save/load on Win32/GDI+, WinHTTP, and WinMM as a single static `.exe`.
- **Optimized GDI+ rendering & startup latency**: Pre-scaled `PixelFormat32bppPARGB` caching, persistent 32-bit DIB backbuffer, idle timer throttling, and lazy LLM warmup achieved **846ms** startup, **0.78%** title idle CPU, and **2.34%** dialogue idle CPU.
- **Engineered async local LLM grading with offline resilience**: Native `WinHTTP` + custom JSON/`<think>` parser + `std::thread`/`PostMessage` delivered **0 UI freezes**, prompt-injection guardrails, and **100% offline completion** via causal-logic fallback.
- **Delivered lossless live KO/EN/JA localization & deterministic state management**: Isolated per-language modules preserving the verbatim Korean manuscript **100%**, synchronized fonts/blips/AI rubrics, and achieved **0** state-desync issues across 3-slot save/load.

</details>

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

## Project Structure

```text
Armchair detective/
├── src/                     # 11 C++20 source/header files (~6,030 LoC)
│   ├── main.cpp             # Window, GDI+ PARGB rendering, UI, state machine, save/load (3,455 lines)
│   ├── ai_engine.cpp        # WinHTTP Ollama client, JSON parser, guardrails, offline engine (684 lines)
│   ├── ai_engine.h          # AI deduction / probe / warmup interface (21 lines)
│   ├── storyline_ko.cpp     # Korean original script — docs/대사 1.txt preserved (499 lines)
│   ├── storyline_en.cpp     # English script (414 lines)
│   ├── storyline_ja.cpp     # Japanese script (407 lines)
│   ├── storyline.cpp/.h     # Common scenario interface & clue DB (170 lines)
│   ├── game_types.h         # Shared enums, structs, and path helpers (197 lines)
│   ├── audio_manager.h      # WinMM BGM / in-memory WAV SFX / mute (131 lines)
│   └── localization.h       # KO / EN / JA UI strings and language persistence (56 lines)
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
│   └── screenshots/         # README screenshots (6 JPEGs)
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
  You can complete the entire game without Ollama using the built-in logic engine.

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
