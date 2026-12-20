# Armchair Detective — 안락의자 탐정 루시엔

> **제1화 : 서비톤 백작 저택 밀실 살인사건**  
> C++20 · Win32/GDI+ · Ollama 로컬 AI(`deepseek-r1:8b`) 추리 어드벤처

2129년 론니디아를 배경으로, 현장을 직접 발로 뛰는 조수와 안락의자에서 사건을 추리하는 탐정 **루시엔**이 함께 서비톤 백작 아서 각하 피살 사건을 수사하는 인터랙티브 추리 게임입니다.

---

## 주요 특징

- **네이티브 Win32 + GDI+ 비주얼 노벨 UI (1280×720)**  
  비율을 유지한 배경 크로스페이드, 캐릭터 활성 화자 강조, 동적 이름표, 스크롤 가능한 수사 수첩·대화 기록, 세이브/로드(3슬롯), 음향 ON/OFF 지원
- **로컬 AI + 내장 논리 엔진 이중 지원**  
  - [Ollama](https://ollama.com)가 실행 중이면 `deepseek-r1:8b` 모델이 플레이어의 자연어 추리를 실시간으로 채점합니다.
  - Ollama가 설치되어 있지 않거나 꺼져 있어도 **내장 논리 검증 엔진(오프라인 모드)**으로 자동 전환되어 끊김 없이 끝까지 플레이할 수 있습니다.
- **다국어 지원 (한국어 / English / 日本語)**  
  타이틀 화면 우측 상단 또는 게임 중 상단 툴바(`KO` / `EN` / `JA`)에서 언제든 즉시 언어를 전환할 수 있으며, 선택한 언어는 `config.ini`에 자동 저장됩니다. AI 추리 채점과 내장 논리 엔진도 3개 국어를 모두 지원합니다.
- **원작 대본 기반 시나리오**  
  `docs/대사 1.txt`의 원문 대사와 흐름을 그대로 반영했습니다. (`src/storyline_ko.cpp` / `src/storyline_en.cpp` / `src/storyline_ja.cpp`)

---

## 프로젝트 구조

```text
Armchair detective/
├── src/
│   ├── main.cpp           # 윈도우, 렌더링, UI, 상태 머신, 세이브/로드
│   ├── game_types.h       # 공통 열거형/구조체 및 경로 헬퍼
│   ├── audio_manager.h    # BGM / 효과음 / 음소거 관리
│   ├── ai_engine.h/.cpp   # Ollama LLM 연동 및 내장 논리 엔진 폴백
│   └── storyline.h/.cpp   # 대사 1.txt 원문 시나리오 및 단서 DB
├── assets/
│   ├── backgrounds/       # 배경 이미지 (6종)
│   ├── characters/        # 인물 스프라이트 (루시엔 표정 5종 포함)
│   ├── music/             # BGM (2곡)
│   └── sfx/               # 효과음 및 텍스트 블립 (5종)
├── docs/
│   ├── 대사 1.txt         # 1일차 원문 대본
│   └── 대사 2_초안.txt    # 2일차 초안
├── config.ini             # AI 모델 및 Ollama 접속 설정
├── build.bat              # MinGW g++ 정적 빌드 스크립트
├── run.bat                # 실행 스크립트 (Ollama 자동 기동 포함)
├── setup_ai.bat           # Ollama + deepseek-r1:8b 설치 마법사 (선택)
└── CMakeLists.txt         # CMake 빌드 설정
```

---

## 빌드 방법 (Windows)

### MinGW-w64 (`g++` C++20)
```bat
build.bat
```
성공 시 루트에 `chair_sherlock.exe`가 생성됩니다.

### CMake
```powershell
cmake -B build
cmake --build build --config Release
```

---

## 실행 방법

1. **`run.bat`** 또는 빌드된 **`chair_sherlock.exe`**를 실행합니다.
2. *(선택)* 로컬 LLM 추리를 사용하려면 **`setup_ai.bat`**을 실행하거나 직접 아래 명령을 준비합니다.
   ```powershell
   ollama pull deepseek-r1:8b
   ```
   설치하지 않아도 게임 내 내장 논리 엔진으로 모든 추리 과제를 진행할 수 있습니다.

---

## 조작키

| 키 / 입력 | 기능 |
| :--- | :--- |
| `Space` / `Enter` / 클릭 | 대사 진행 (타이핑 중에는 즉시 전체 표시) |
| `1` ~ `6` / 클릭 | 질문 선택, 장소 조사 및 이동 |
| `M` | 저택 이동 안내도 열기/닫기 |
| `L` | 대화 기록(Backlog) 열기/닫기 |
| `C` / `Tab` | 수사 수첩(인물·단서 메모) 열기/닫기 |
| `S` | 저장 / 불러오기 창 열기/닫기 |
| `V` | 음향 ON / OFF |
| `↑` / `↓` / 마우스 휠 | 수사 수첩·대화 기록 스크롤 |
| `Esc` | 열린 팝업 닫기 |

---

## 라이선스

[MIT License](LICENSE)
