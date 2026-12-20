#pragma once

#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif

#include <windows.h>
#include <string>
#include <vector>
#include <memory>
#include <functional>
#include <mutex>
#include <fstream>
#include <sstream>
#include <chrono>
#include <thread>
#include <utility>

#define WM_APP_DEDUCTION_RESULT (WM_APP + 101)

// ============================================================================
// Enums & Game Definitions
// ============================================================================
enum GameLanguage {
    LANG_KO = 0,
    LANG_EN = 1,
    LANG_JA = 2
};

enum YakumoExpression {
    EXPR_IDLE = 0,
    EXPR_THINKING = 1,
    EXPR_SMUG = 2,
    EXPR_SHOCKED = 3,
    EXPR_OBJECTION = 4
};

enum CharacterId {
    CHAR_NONE = 0,
    CHAR_LUCIEN,
    CHAR_PROTAGONIST,
    CHAR_WILLIAM,
    CHAR_KELLER,
    CHAR_VALERIA,
    CHAR_VICTORIA,
    CHAR_ARTHUR
};

enum SceneBg {
    BG_AUTO = 0,
    BG_OFFICE,
    BG_MANSION_GATE,
    BG_CRIME_SCENE,
    BG_STUDY,
    BG_PORTRAIT_ZOOM,
    BG_WINDOW_ZOOM
};

enum InterMode {
    MODE_TITLE_SCREEN = 0,     // 타이틀 화면
    MODE_OPENING_SCRIPT,       // 오프닝 ~ 켈러 공조 & 응접실 이동
    MODE_MANOR_NAV,            // 저택 이동 안내도 모달
    MODE_RECEPTION_MENU,       // 응접실 질문 목록
    MODE_SERVANTS_MENU,        // 하인들의 침소 질문 목록
    MODE_STUDY_MENU,           // 서재 조사 목록
    MODE_ACTIVE_SEQUENCE,      // 활성 대화 시퀀스 재생 중
    MODE_AI_DEDUCTION,         // 오후 5시 AI 추리 세션 (토픽 1, 2, 3)
    MODE_COURT_RECORD,         // 수사 수첩 / 법정기록 모달
    MODE_SAVE_LOAD,            // 세이브 / 로드 모달
    MODE_BACKLOG,              // 대화 기록 모달
    MODE_DAY1_COMPLETE         // 1일차 수사 완료 화면
};

enum RecordTab {
    TAB_PROFILES = 0,
    TAB_EVIDENCE = 1
};

enum ManorLocation {
    LOC_NONE = 0,
    LOC_RECEPTION,
    LOC_STUDY,
    LOC_GARDEN,
    LOC_SERVANTS
};

// ============================================================================
// Core Structs
// ============================================================================
struct DeductionResult {
    bool passed;
    std::wstring feedback;
    int score = 0;
    bool usedOfflineEngine = false;
};

struct CharacterProfile {
    std::wstring id;
    std::wstring name;
    std::wstring role;
    std::wstring desc;
    bool unlocked;
};

struct EvidenceItem {
    std::wstring id;
    std::wstring title;
    std::wstring tag;
    std::wstring desc;
    bool unlocked;
};

struct ScriptLine {
    std::wstring speaker;        // 대사 화자 표시명
    std::wstring text;           // 대사 본문 (접두사 없이 원문 그대로)
    YakumoExpression expression; // 루시엔 표정
    CharacterId leftChar;        // 좌측 인물
    CharacterId rightChar;       // 우측 인물
    CharacterId activeChar;      // 현재 발언 중인 인물 (CHAR_NONE이면 나레이션)
    std::wstring unlockProfileId;
    std::wstring unlockEvidenceId;
    bool playBeep;
    SceneBg bg = BG_AUTO;        // 지정 배경 (BG_AUTO면 현재 위치 기준)
};

struct UnlockNotice {
    bool active = false;
    int timer = 0;
    std::wstring title;
    std::wstring name;
    bool isProfile = true;
};

struct SaveSlotInfo {
    int slotNum = 1;
    bool exists = false;
    std::wstring timestamp = L"-";
    std::wstring locationName = L"-";
    std::wstring previewSpeaker = L"-";
    std::wstring previewText = L"비어 있는 저장 슬롯입니다.";

    int savedMode = 1;
    int savedLocation = 0;
    int openingIndex = 0;
    int curLeftChar = 1;
    int curRightChar = 2;
    int curActiveChar = 0;
    int currentExpression = 0;
    std::wstring currentSpeaker = L"";
    std::wstring fullDialogueText = L"";

    bool unlockedVictoriaTopic = false;
    bool unlockedChamberlainTopic = false;
    bool discussedChamberlain = false;
    bool hatchetLost = false;
    bool visitedGarden = false;
    bool visitedServants = false;

    bool topicDoneReception[5] = { false, false, false, false, false };
    bool topicDoneServants[4] = { false, false, false, false };
    bool studyExamined[4] = { false, false, false, false };

    int deductionStep = 0;
    bool deductionCleared[3] = { false, false, false };
    bool deductionHintGiven[3] = { false, false, false };

    std::vector<std::wstring> unlockedProfileIds;
    std::vector<std::wstring> unlockedEvidenceIds;
};

// ============================================================================
// Executable Directory Helper
// ============================================================================
inline std::wstring getExeDir() {
    static std::wstring s_dir;
    if (!s_dir.empty()) return s_dir;
    wchar_t buf[MAX_PATH] = { 0 };
    DWORD len = GetModuleFileNameW(NULL, buf, MAX_PATH);
    if (len > 0 && len < MAX_PATH) {
        std::wstring full(buf, len);
        size_t pos = full.find_last_of(L"\\/");
        if (pos != std::wstring::npos) {
            s_dir = full.substr(0, pos + 1);
            return s_dir;
        }
    }
    s_dir = L".\\";
    return s_dir;
}

inline std::wstring resolveProjectPath(const std::wstring& relPath) {
    std::wstring fromExe = getExeDir() + relPath;
    DWORD attr = GetFileAttributesW(fromExe.c_str());
    if (attr != INVALID_FILE_ATTRIBUTES) return fromExe;
    return relPath;
}
