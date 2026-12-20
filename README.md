<div align="center">

# Armchair Detective — 안락의자 탐정 루시엔

**제1화 : 서비톤 백작 저택 밀실 살인사건**

**한국어** · [English](docs/README.en.md) · [日本語](docs/README.ja.md)

[![C++20](https://img.shields.io/badge/C%2B%2B-20-00599C?style=flat-square&logo=cplusplus&logoColor=white)](https://en.cppreference.com/w/cpp/20)
[![Platform](https://img.shields.io/badge/Platform-Windows%20%28Win32%20%2F%20GDI%2B%29-0078D6?style=flat-square&logo=windows&logoColor=white)](#빌드-및-실행-방법)
[![Languages](https://img.shields.io/badge/Languages-KO%20%7C%20EN%20%7C%20JA-D4A843?style=flat-square)](#주요-특징)
[![AI Engine](https://img.shields.io/badge/AI-Ollama%20%2B%20Offline%20Engine-2EA043?style=flat-square)](#설정-파일-configini)
[![License](https://img.shields.io/badge/License-MIT-blue?style=flat-square)](LICENSE)

<br>

<img src="docs/screenshots/title_ko.jpg" alt="Armchair Detective Title Screen" width="840">

</div>

---

## 게임 소개

**2129년, 론니디아.**  
가벼운 비가 내리는 실비우스 거리, 안락의자 탐정 **루시엔**과 현장을 직접 발로 뛰는 **조수(플레이어)**는 서비톤 백작 **아서 각하 피살 사건**을 수사하게 됩니다.

1. **현장 조사 (오후 1시 ~)** — 응접실, 서재, 정원, 하인들의 침소를 오가며 인물들의 증언을 청취하고 현장 단서를 수집합니다.
2. **심층 추리 (오후 5시)** — 수집한 단서를 바탕으로 루시엔과 마주 앉아, 사건 속 **3가지 핵심 모순**을 자유로운 자연어 문장으로 논증합니다.

> 본 게임은 `docs/대사 1.txt`의 원문 대사와 흐름을 충실히 반영하여 제작되었습니다.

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

## 주요 특징

- **빅토리안 비주얼 노벨 UI & 경량 렌더링**  
  네이티브 Win32 + GDI+ (1280×720) 기반으로 제작되었으며, `PixelFormat32bppPARGB` 사전 스케일 캐시와 32비트 DIB 백버퍼 더블 버퍼링, 유휴 상태 타이머 스로틀링, Windows 다크 타이틀바를 적용해 가볍고 매끄럽게 동작합니다.
- **이중 추리 엔진 (Ollama 로컬 AI + 내장 논리 엔진)**  
  - [Ollama](https://ollama.com)가 실행 중이면 `deepseek-r1:8b` 모델이 플레이어의 자연어 추리를 실시간으로 채점합니다. (오후 5시 추리 세션 진입 시 지연 워밍업으로 초기 실행 속도 최적화)
  - Ollama가 설치되어 있지 않거나 오프라인 환경이어도 **내장 인과 논리 검증 엔진**으로 자동 전환되어 끊김 없이 끝까지 플레이할 수 있습니다.
- **실시간 3개 국어 전환 (한국어 / English / 日本語)**  
  타이틀 화면 우측 상단 또는 게임 내 상단 툴바(`KO` / `EN` / `JA`)에서 언제든 즉시 언어를 전환할 수 있습니다. 언어별 맞춤 폰트, 타이핑 효과음 블립, AI 프롬프트 및 내장 논리 판정까지 모두 3개 국어를 지원하며, 선택한 언어는 `config.ini`에 자동 저장됩니다.
- **원작 대본 충실 반영**  
  한국어 시나리오(`src/storyline_ko.cpp`)는 `docs/대사 1.txt`의 원문 대사를 그대로 유지하고 있습니다.
- **쾌적한 수사 편의 기능**  
  인물·단서 수사 수첩(`C` / `Tab`), 대화 기록(`L`), 저택 이동 안내도(`M`), 세이브/로드 3슬롯(`S`), 음향 ON/OFF(`V`)를 지원합니다.

---

## 프로젝트 구조

```text
Armchair detective/
├── src/
│   ├── main.cpp             # 윈도우, GDI+ 렌더링, UI, 상태 머신, 세이브/로드
│   ├── game_types.h         # 공통 열거형/구조체 및 경로 헬퍼
│   ├── localization.h       # KO / EN / JA UI 문자열 및 언어 설정 관리
│   ├── audio_manager.h      # BGM / 효과음 / 타이핑 블립 / 음소거 관리
│   ├── ai_engine.h/.cpp     # Ollama LLM 연동 및 내장 논리 엔진 폴백
│   ├── storyline.h/.cpp     # 공통 시나리오 인터페이스 및 단서 DB
│   ├── storyline_ko.cpp     # 한국어 원문 시나리오 (docs/대사 1.txt 기반)
│   ├── storyline_en.cpp     # 영어 시나리오
│   └── storyline_ja.cpp     # 일본어 시나리오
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
│   └── screenshots/         # README 스크린샷 이미지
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
