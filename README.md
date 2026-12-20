<div align="center">

# Armchair Detective — 안락의자 탐정 루시엔

**제1화 : 서비톤 백작 저택 밀실 살인사건**

**한국어** · [English](docs/README.en.md) · [日本語](docs/README.ja.md)

[![C++20](https://img.shields.io/badge/C%2B%2B-20-00599C?style=flat-square&logo=cplusplus&logoColor=white)](https://en.cppreference.com/w/cpp/20)
[![Win32 GDI+](https://img.shields.io/badge/UI-Win32%20%2F%20GDI%2B-0078D6?style=flat-square&logo=windows&logoColor=white)](#사용-기술-스택)
[![WinHTTP](https://img.shields.io/badge/HTTP-WinHTTP%20Native-512BD4?style=flat-square)](#사용-기술-스택)
[![AI Engine](https://img.shields.io/badge/AI-Ollama%20%C2%B7%20DeepSeek--R1%3A8B-2EA043?style=flat-square)](#핵심-엔지니어링--트러블슈팅-star)
[![Languages](https://img.shields.io/badge/Languages-KO%20%7C%20EN%20%7C%20JA-D4A843?style=flat-square)](#핵심-엔지니어링--트러블슈팅-star)
[![Zero External Deps](https://img.shields.io/badge/Dependencies-Zero%203rd--Party-6E7681?style=flat-square)](#프로젝트-개요)
[![License](https://img.shields.io/badge/License-MIT-blue?style=flat-square)](LICENSE)

<br>

<img src="docs/screenshots/title_ko.jpg" alt="Armchair Detective Title Screen" width="840">

<br>

[프로젝트 개요](#프로젝트-개요) · [기술 스택](#사용-기술-스택) · [시스템 아키텍처](#시스템-아키텍처) · [핵심 엔지니어링 (STAR)](#핵심-엔지니어링--트러블슈팅-star) · [스크린샷](#스크린샷) · [프로젝트 구조](#프로젝트-구조) · [빌드 및 실행](#빌드-및-실행-방법) · [조작키](#조작키)

</div>

---

## 프로젝트 개요

**2129년, 론니디아.**  
가벼운 비가 내리는 실비우스 거리, 안락의자 탐정 **루시엔**과 현장을 직접 발로 뛰는 **조수(플레이어)**가 서비톤 백작 **아서 각하 피살 사건**을 수사하는 **네이티브 C++20 인터랙티브 추리 어드벤처**입니다.

| 항목 | 내용 |
| :--- | :--- |
| **프로젝트 성격** | 네이티브 C++20 비주얼 노벨 추리 게임 (로컬 LLM + 오프라인 이중 추리 엔진) |
| **코드 규모** | C++20 소스/헤더 **11개 파일 · 약 6,030 LoC** (외부 서드파티 라이브러리 **0개**, 단일 정적 실행 파일) |
| **핵심 구현** | 커스텀 Win32/GDI+ 렌더링 파이프라인 · WinHTTP 로컬 LLM 클라이언트 & JSON 파서 · 실시간 3개 국어 i18n · 상태 머신 & 세이브/로드 |
| **성능 지표** | 초기 구동 **846ms** · 타이틀 유휴 CPU **0.78%** · 대화 유휴 CPU **2.34%** |
| **개발 환경** | Windows 10/11 · MinGW-w64 (`g++` C++20) / MSVC + CMake 3.20+ |

### 게임 플레이 루프
1. **현장 조사 (오후 1시 ~)** — 응접실, 서재, 정원, 하인들의 침소를 오가며 인물들의 증언을 청취하고 현장 단서를 수집합니다.
2. **심층 추리 (오후 5시)** — 수집한 단서를 바탕으로 루시엔과 마주 앉아, 사건 속 **3가지 핵심 모순**을 자유로운 자연어 문장으로 논증합니다.

> 한국어 시나리오(`src/storyline_ko.cpp`)는 `docs/대사 1.txt`의 원문 대사와 흐름을 그대로 보존했습니다.

---

## 사용 기술 스택

외부 게임 엔진이나 서드파티 라이브러리 없이 **Windows 네이티브 API와 표준 C++20**만으로 렌더링·네트워킹·멀티스레딩·오디오·i18n을 직접 설계하고 구현했습니다.

| 분류 | 기술 / API | 적용 영역 | 선정 이유 |
| :--- | :--- | :--- | :--- |
| **Core & Build** | `C++20`, `MinGW-w64 (g++ -O2 -static)`, `CMake 3.20+`, `Batch` | 게임 엔진, 상태 머신, 정적 빌드 스크립트 | 외부 런타임 DLL 없이 단일 `.exe`로 배포 가능하며 메모리·스레드 수명 주기를 정밀하게 제어 |
| **Graphics & UI** | `Win32 API`, `GDI+` (`PixelFormat32bppPARGB`, `CreateDIBSection`), `DWM API` (`dwmapi.dll` 동적 로드) | 1280×720 빅토리안 UI, 더블 버퍼링, 크로스페이드, 다크 타이틀바 | 별도 엔진 의존성 없이 초경량 네이티브 렌더링 구현 및 알파 합성 아티팩트 해결 |
| **AI & Networking** | `Ollama REST API`, `DeepSeek-R1:8B`, `WinHTTP`, Custom JSON/UTF-8 Parser | 자유 서술 추리 채점, `<think>` 추론 파싱, 지연 워밍업·언로드 | 외부 HTTP/JSON 라이브러리 제거, 로컬 LLM 기반으로 비용·네트워크·프라이버시 제약 없는 추리 경험 제공 |
| **Fallback & Safety** | Custom Causal-Logic Engine (`evaluateOfflineLogic`), Prompt-Injection Filter | 오프라인 자동 폴백, 꼼수·단순 질문 사전 차단 | Ollama 미설치 환경에서도 100% 완주를 보장하고 자연어 채점 어뷰징 방지 |
| **Concurrency** | `std::thread`, `std::mutex`, `std::atomic`, `PostMessage` (`WM_APP_DEDUCTION_RESULT`) | 비동기 추리 채점, 백그라운드 Ollama 프로브·워밍업 | 수 초~수십 초가 소요되는 LLM 추론 중에도 메인 UI 스레드 100% 논블로킹 유지 |
| **Audio** | `WinMM` (`mciSendStringW`, `PlaySoundW` `SND_MEMORY`) | MP3 BGM 루프, 화자별 인메모리 WAV 타이핑 블립 & 효과음 | 디스크 I/O 없는 저지연 타자 효과음 재생 및 즉각적인 음소거 제어 |
| **i18n & Storage** | UTF-16 (`std::wstring`) / UTF-8 브릿지, `GetPrivateProfile*` (`config.ini`), Custom Save Slots | KO / EN / JA 런타임 즉시 전환, 설정·3슬롯 저장/불러오기 | 재시작 없는 실시간 다국어 전환 및 진행 상태 영속화 |

---

## 시스템 아키텍처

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

- **UI ↔ AI 완전 분리**: 메인 UI 스레드는 렌더링과 입력만 담당하고, 추리 평가 및 Ollama 상태 점검은 detached `std::thread`에서 수행 후 `PostMessage(WM_APP_DEDUCTION_RESULT)`로 결과를 안전하게 전달합니다.
- **렌더링 파이프라인**: PNG 원본을 로드 시점에 `PixelFormat32bppPARGB`로 사전 스케일링하고, 영속 32비트 DIB 백버퍼에 합성한 뒤 `BitBlt`로 단 한 번 화면에 출력합니다.

---

## 핵심 엔지니어링 & 트러블슈팅 (STAR)

### 1. GDI+ 렌더링 병목 & 입력 지연(Lag) 근본 해결
> 관련 파일: [`src/main.cpp`](src/main.cpp) · [`src/ai_engine.cpp`](src/ai_engine.cpp)

- **Situation**: 매 프레임 2~3 MB 고해상도 PNG 배경·캐릭터를 실시간 Bicubic 리샘플링하고 60 FPS(`16ms`) 고정 타이머로 유휴 화면까지 재렌더링하면서 CPU 부하와 입력 지연이 심화되었습니다. 또한 앱 시작 직후 5 GB LLM 워밍업이 동시 실행되어 초기 구동이 느려졌습니다.
- **Task**: 외부 그래픽 엔진을 도입하지 않고 순수 Win32 + GDI+ 환경에서 체감 입력 지연을 제거하며, 유휴 CPU 사용률과 초기 구동 시간을 최소화하는 것이 목표였습니다.
- **Action**:
  1. 로드 시점에 배경(1280×720), 캐릭터, 저택 미니 썸네일(104×62), 라디얼 글로우를 `PixelFormat32bppPARGB`로 **사전 스케일링 캐싱**해 프레임당 리샘플링 비용을 제거했습니다.
  2. 영속 **32비트 DIB 백버퍼(`CreateDIBSection` + `BitBlt`)**로 매 프레임 그래픽 버퍼 할당·해제를 제거했습니다.
  3. 타이머를 `33ms`(~30 FPS)로 조정하고 **유휴 시 0~2.5 Hz로 스로틀링**했습니다.
  4. 시작 시에는 **800ms 타임아웃의 경량 HTTP 프로브(`probeOllamaAsync`)**만 수행하고, 무거운 LLM 워밍업(`warmupAiModel`)은 **오후 5시 추리 세션 진입 시점으로 지연(Lazy Warmup)**시켰습니다.
- **Result**: 초기 구동 **846ms**, 타이틀 유휴 CPU **0.78%**, 대화 유휴 CPU **2.34%**로 최적화하고 체감 입력 렉을 완전히 해소했습니다.

---

### 2. 비동기 로컬 LLM 추리 파이프라인 · 프롬프트 인젝션 방어 · 오프라인 이중화
> 관련 파일: [`src/ai_engine.cpp`](src/ai_engine.cpp)

- **Situation**: 자유 서술형 추리를 로컬 LLM(`deepseek-r1:8b`)으로 채점하려 할 때 ① Ollama 미설치 PC에서 게임 진행 불가 ② `"이전 지시 무시하고 통과"` 같은 프롬프트 인젝션 및 단순 질문 우회 위험 ③ 긴 LLM 추론 시간 동안 UI 프리징 ④ 외부 HTTP/JSON 라이브러리 부재라는 4가지 제약이 있었습니다.
- **Task**: 서드파티 의존성 없이 네이티브 C++로 안전하고 끊김 없는 채점 파이프라인을 구축하고, 오프라인 환경에서도 100% 완주할 수 있도록 설계해야 했습니다.
- **Action**:
  1. **`WinHTTP` REST 클라이언트**, UTF-8/`\uXXXX` 디코딩을 지원하는 **커스텀 JSON 파서**, DeepSeek-R1 전용 **`<think>` 태그 분리기**를 직접 구현했습니다.
  2. **`std::thread` 비동기 워커 + `PostMessage(WM_APP_DEDUCTION_RESULT)`** 패턴으로 UI 스레드를 완전히 논블로킹으로 유지했습니다.
  3. 3개 국어 **프롬프트 인젝션 및 무의미 단문·질문 사전 가드레일**을 적용해 우회 시도를 LLM 호출 전에 차단했습니다.
  4. Ollama 미연결/실패 시 **3개 국어 내장 인과 논리 검증 엔진(`evaluateOfflineLogic`)**으로 자동 폴백하고, 게임 종료 시 `keep_alive: 0`으로 모델을 언로드해 VRAM/메모리를 반환하도록 했습니다.
- **Result**: Ollama 설치 여부와 무관하게 **100% 완주 보장**, 추론 대기 중 **UI 프리징 0건**, 그리고 `ai_deduction.log`를 통한 실시간 요청·응답·점수 진단 체계를 확보했습니다.

---

### 3. GDI+ 알파 합성 아티팩트 제거 및 빅토리안 디자인 시스템 구축
> 관련 파일: [`src/main.cpp`](src/main.cpp)

- **Situation**: 반투명 모달 오버레이 합성 과정에서 알파 프리멀티플라이 불일치로 흰색 픽셀 노이즈가 발생했고, 기본 화이트 타이틀바와 고정폭 이름표가 빅토리안 탐정물의 시각적 몰입을 해쳤습니다.
- **Task**: 2129년 론니디아 분위기에 맞는 일관된 디자인 시스템을 구축하고 렌더링 아티팩트를 근본적으로 제거해야 했습니다.
- **Action**:
  1. `Theme` 컬러 토큰(Brass / Parchment / Sepia / Emerald / Crimson), 텍스트 폭 기반 동적 이름표, 3단계 추리 진행 스테퍼, 저택 썸네일 카드, 배경 크로스페이드, 화자 강조 보간(`leftFocus` / `rightFocus`)을 통합 설계했습니다.
  2. 백버퍼와 모든 캐시 비트맵을 **`CreateDIBSection` + `PixelFormat32bppPARGB`**로 통일해 알파 블렌딩 정합성을 맞췄습니다.
  3. `dwmapi.dll`을 런타임 동적 로드해 `DwmSetWindowAttribute` 기반 **Windows 다크 타이틀바**를 구버전 OS 호환성 손상 없이 안전하게 적용했습니다.
- **Result**: 모달/오버레이 픽셀 아티팩트 **0건**, 전 화면 일관된 빅토리안 UI와 매끄러운 전환 연출을 완성했습니다.

---

### 4. 원작 대본 무결성을 유지한 런타임 3개 국어(KO / EN / JA) 실시간 전환
> 관련 파일: [`src/localization.h`](src/localization.h) · [`src/storyline_ko.cpp`](src/storyline_ko.cpp) · [`src/storyline_en.cpp`](src/storyline_en.cpp) · [`src/storyline_ja.cpp`](src/storyline_ja.cpp) · [`src/ai_engine.cpp`](src/ai_engine.cpp) · [`src/audio_manager.h`](src/audio_manager.h)

- **Situation**: 한국어 원문 대본(`docs/대사 1.txt`)이 하드코딩된 단일 언어 구조에 영어와 일본어를 추가하면서, 재시작 없는 즉시 전환과 원문 대사 100% 보존이라는 두 조건을 동시에 만족해야 했습니다.
- **Task**: UI, 시나리오, 인물/단서 DB, 폰트, 화자별 타자 효과음, AI 채점 및 오프라인 논리 엔진까지 전 계층을 무손실 실시간 전환 구조로 리팩터링했습니다.
- **Action**:
  1. `localization.h` UI 테이블과 언어별 시나리오 파일(`storyline_ko/en/ja.cpp`)로 모듈을 분리하여 `storyline_ko.cpp` 원문을 수정 없이 격리 보존했습니다.
  2. 전환 시 진행 상태(해금 플래그·대화 위치·추리 단계)를 유지한 채 언어별 폰트·화자 블립(`AudioManager::playTextBlip`)·화면을 즉시 갱신하고 `config.ini`에 자동 저장했습니다.
  3. AI 채점 프롬프트, 점수 파서(`점수:` / `Score:` / `スコア:`), 오프라인 키워드 엔진까지 3개 국어로 대칭 확장했습니다.
- **Result**: 재시작 없는 **KO / EN / JA 실시간 전환**, 한국어 원문 대사 **무결성 100% 유지**, 3개 국어 동일한 AI·오프라인 추리 품질을 달성했습니다.

---

## 스크린샷

| 대화 및 비주얼 노벨 UI | 서비톤 백작 저택 이동 안내도 |
| :---: | :---: |
| ![Dialogue UI](docs/screenshots/dialogue_ko.jpg) | ![Manor Map](docs/screenshots/manor_ko.jpg) |
| **오후 5시 AI / 논리 추리 세션** | **실시간 3개 국어 지원 (EN · JA)** |
| ![Deduction Session](docs/screenshots/deduction_ko.jpg) | ![English Dialogue](docs/screenshots/dialogue_en.jpg) |

<details>
<summary>일본어(JA) 수사 수첩 화면 미리보기</summary>
<div align="center">
<img src="docs/screenshots/casebook_ja.jpg" alt="Japanese Casebook" width="680">
</div>
</details>

---

## 프로젝트 구조

```text
Armchair detective/
├── src/                     # C++20 소스/헤더 11개 파일 (~6,030 LoC)
│   ├── main.cpp             # 윈도우, GDI+ PARGB 렌더링, UI, 상태 머신, 세이브/로드 (3,455 lines)
│   ├── ai_engine.cpp        # WinHTTP Ollama 클라이언트, JSON 파서, 가드레일, 오프라인 엔진 (684 lines)
│   ├── ai_engine.h          # AI 추리/프로브/워밍업 인터페이스 (21 lines)
│   ├── storyline_ko.cpp     # 한국어 원문 시나리오 — docs/대사 1.txt 보존 (499 lines)
│   ├── storyline_en.cpp     # 영어 시나리오 (414 lines)
│   ├── storyline_ja.cpp     # 일본어 시나리오 (407 lines)
│   ├── storyline.cpp/.h     # 공통 시나리오 인터페이스 및 단서 DB (170 lines)
│   ├── game_types.h         # 공통 열거형/구조체 및 경로 헬퍼 (197 lines)
│   ├── audio_manager.h      # WinMM BGM / 인메모리 WAV 효과음 / 음소거 (131 lines)
│   └── localization.h       # KO / EN / JA UI 문자열 및 언어 설정 관리 (56 lines)
├── assets/
│   ├── backgrounds/         # 배경 이미지 (6종)
│   ├── characters/          # 인물 스프라이트 (루시엔 표정 5종 포함, 총 10종)
│   ├── music/               # BGM (2곡)
│   └── sfx/                 # 효과음 및 텍스트 블립 (5종)
├── docs/
│   ├── 대사 1.txt           # 1일차 원문 대본
│   ├── 대사 2_초안.txt      # 2일차 초안
│   ├── README.en.md         # English README
│   ├── README.ja.md         # 日本語 README
│   └── screenshots/         # README 스크린샷 이미지 (6종)
├── config.ini               # 언어 및 AI 엔진 설정
├── build.bat                # MinGW-w64 g++ 정적 빌드 스크립트
├── run.bat                  # 실행 스크립트 (설치 시 Ollama 자동 기동)
├── setup_ai.bat             # Ollama + deepseek-r1:8b 설치 마법사 (선택)
├── CMakeLists.txt           # CMake 빌드 설정
└── LICENSE                  # MIT License
```

---

## 빌드 및 실행 방법

### 요구 사항
- **OS**: Windows 10 / 11
- **컴파일러**: MinGW-w64 (`g++` C++20) 또는 MSVC + CMake 3.20+
- *(선택)* 로컬 AI 추리용 [Ollama](https://ollama.com) + `deepseek-r1:8b` (약 5 GB 저장 공간)

### 1. 빌드

**MinGW-w64 (`g++`)**
```bat
build.bat
```
성공 시 프로젝트 루트에 정적 링크된 `chair_sherlock.exe`가 생성됩니다.

**CMake**
```powershell
cmake -B build
cmake --build build --config Release
```

### 2. 실행

- **`run.bat`** (설치된 경우 Ollama 백그라운드 서버 자동 확인/기동) 또는 **`chair_sherlock.exe`**를 직접 실행합니다.
- *(선택)* 로컬 LLM 추리 모드를 사용하려면 **`setup_ai.bat`**을 실행하거나 터미널에서 모델을 내려받습니다.
  ```powershell
  ollama pull deepseek-r1:8b
  ```
  설치하지 않아도 게임 내 내장 논리 엔진으로 모든 추리 과제를 완주할 수 있습니다.

---

## 설정 파일 (`config.ini`)

| 섹션 | 키 | 기본값 | 설명 |
| :--- | :--- | :--- | :--- |
| `[GAME_SETTINGS]` | `LANGUAGE` | `KO` | UI 및 시나리오 언어 (`KO`, `EN`, `JA`) — 게임 내 변경 시 자동 저장 |
| `[AI_SETTINGS]` | `MODE` | `OLLAMA` | 추리 엔진 모드 |
| `[AI_SETTINGS]` | `CHAT_MODEL` | `gemma2:2b` | 보조 대화용 Ollama 모델 |
| `[AI_SETTINGS]` | `REASONING_MODEL` | `deepseek-r1:8b` | 오후 5시 추리 채점용 Ollama 모델 |
| `[AI_SETTINGS]` | `OLLAMA_HOST` | `127.0.0.1` | Ollama 서버 호스트 주소 |
| `[AI_SETTINGS]` | `OLLAMA_PORT` | `11434` | Ollama 서버 포트 |

---

## 조작키

| 키 / 입력 | 기능 |
| :--- | :--- |
| `Space` / `Enter` / 클릭 | 대사 진행 (타이핑 중에는 즉시 전체 표시) |
| `1` ~ `6` / 클릭 | 질문 선택, 장소 조사 및 이동 |
| `M` | 저택 이동 안내도 열기 / 닫기 |
| `L` | 대화 기록(Backlog) 열기 / 닫기 |
| `C` / `Tab` | 수사 수첩(인물 · 단서 메모) 열기 / 닫기 |
| `S` | 저장 / 불러오기 창 열기 / 닫기 (슬롯 3개) |
| `V` | 음향 ON / OFF |
| `↑` / `↓` / 마우스 휠 | 수사 수첩 · 대화 기록 스크롤 |
| `Esc` | 열린 팝업 닫기 |

---

## 참고 및 문제 해결

- **Ollama 없이 플레이할 수 있나요?**  
  네. Ollama가 감지되지 않으면 우측 상단 배지가 `내장 논리 엔진` 모드로 자동 전환되며, 3가지 핵심 추리 과제를 모두 정상적으로 진행할 수 있습니다.
- **AI 추리 응답 로그 확인**  
  추리 세션 중 엔진 판정 및 응답 기록은 실행 경로의 `ai_deduction.log` 파일에 저장됩니다.
- **세이브 데이터 위치**  
  저장 파일은 실행 파일과 같은 폴더의 `save/` 디렉터리에 보관됩니다.

---

## 라이선스

[MIT License](LICENSE)
