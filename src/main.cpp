#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif

#include <windows.h>
#include <gdiplus.h>
#include <algorithm>
#include <cmath>
#include <ctime>

#include "game_types.h"
#include "audio_manager.h"
#include "ai_engine.h"
#include "storyline.h"

#pragma comment(lib, "gdiplus.lib")

using namespace Gdiplus;

static const int VIEW_W = 1280;
static const int VIEW_H = 720;

extern HWND g_hMainWindow;
extern HWND g_hwndDeductionEdit;

// ============================================================================
// UI Rect Helpers & Hit Testing
// ============================================================================
struct UiRect {
    int x = 0, y = 0, w = 0, h = 0;
    bool contains(int px, int py) const {
        return px >= x && px <= x + w && py >= y && py <= y + h;
    }
};

// ============================================================================
// Game Engine (State Machine, Save/Load, Resources, History, Animations)
// ============================================================================
class GameEngine {
public:
    InterMode currentMode = MODE_TITLE_SCREEN;
    InterMode returnMode = MODE_TITLE_SCREEN;
    RecordTab currentRecordTab = TAB_PROFILES;
    int selectedRecordIndex = 0;
    int recordScrollOffset = 0;
    int backlogScrollOffset = 0;
    ManorLocation currentLocation = LOC_NONE;
    SceneBg explicitBg = BG_AUTO;

    // 배경 크로스페이드 상태
    SceneBg lastDrawnBgKey = BG_OFFICE;
    SceneBg fadeFromBgKey = BG_OFFICE;
    float bgFadeAlpha = 1.0f; // 1.0 = fade complete

    // 애니메이션 상태
    int animTick = 0;
    int typingTick = 0;

    // 세이브 / 로드 상태
    bool isSaveModeInModal = true;
    SaveSlotInfo saveSlots[3];

    int examineTarget = -1;

    // 대화 및 타이핑 상태
    std::wstring currentSpeaker;
    std::wstring fullDialogueText;
    std::wstring displayedDialogueText;
    size_t typingIndex = 0;
    int blipCounter = 0;
    bool isTyping = false;

    // 대화 기록 (Backlog)
    std::vector<std::pair<std::wstring, std::wstring>> dialogueHistory;

    // 현재 표시 중인 인물 및 표정
    CharacterId curLeftChar = CHAR_LUCIEN;
    CharacterId curRightChar = CHAR_PROTAGONIST;
    CharacterId curActiveChar = CHAR_NONE;
    YakumoExpression currentExpression = EXPR_IDLE;

    // 진행 상태 및 해금 플래그
    bool unlockedVictoriaTopic = false;
    bool unlockedChamberlainTopic = false;
    bool discussedChamberlain = false;
    bool hatchetLost = false;
    bool visitedGarden = false;
    bool visitedServants = false;

    bool topicDoneReception[5] = { false, false, false, false, false };
    bool topicDoneServants[4] = { false, false, false, false };
    bool studyExamined[4] = { false, false, false, false };

    // AI 추리 진행 상태 (오후 5시)
    int deductionStep = 0; // 0, 1, 2, 3(완료)
    bool deductionCleared[3] = { false, false, false };
    bool deductionHintGiven[3] = { false, false, false };
    bool isDeductionEvaluating = false;
    int deductionThinkTick = 0;

    // 스크립트 / 시퀀스
    std::vector<ScriptLine> openingScript;
    int openingIndex = 0;

    std::vector<ScriptLine> activeSequence;
    int sequenceIndex = 0;
    std::function<void()> sequenceOnComplete;

    // 인물 파일 & 증거품/메모
    std::vector<CharacterProfile> profiles;
    std::vector<EvidenceItem> evidences;
    UnlockNotice notice;

    std::mutex dialogueMutex;

    // 배경 이미지
    std::unique_ptr<Gdiplus::Image> imgBgStudy;
    std::unique_ptr<Gdiplus::Image> imgBgOffice;
    std::unique_ptr<Gdiplus::Image> imgBgMansionGate;
    std::unique_ptr<Gdiplus::Image> imgBgCrimeScene;
    std::unique_ptr<Gdiplus::Image> imgBgPortraitZoom;
    std::unique_ptr<Gdiplus::Image> imgBgWindowZoom;

    // 루시엔 5종 표정
    std::unique_ptr<Gdiplus::Image> imgLucienIdle;
    std::unique_ptr<Gdiplus::Image> imgLucienThinking;
    std::unique_ptr<Gdiplus::Image> imgLucienSmug;
    std::unique_ptr<Gdiplus::Image> imgLucienShocked;
    std::unique_ptr<Gdiplus::Image> imgLucienObjection;

    // 등장인물 스프라이트
    std::unique_ptr<Gdiplus::Image> imgWilliam;
    std::unique_ptr<Gdiplus::Image> imgKeller;
    std::unique_ptr<Gdiplus::Image> imgValeria;
    std::unique_ptr<Gdiplus::Image> imgProtagonist;
    std::unique_ptr<Gdiplus::Image> imgVictoria;

    GameEngine() {
        initDatabase();
        initOpeningScript();
        refreshAllSaveSlots();
    }

    void loadImages() {
        auto loadFirstValid = [](std::initializer_list<const wchar_t*> candidates) -> std::unique_ptr<Gdiplus::Image> {
            for (const wchar_t* filename : candidates) {
                std::wstring resolved = resolveProjectPath(filename);
                DWORD attr = GetFileAttributesW(resolved.c_str());
                if (attr != INVALID_FILE_ATTRIBUTES && !(attr & FILE_ATTRIBUTE_DIRECTORY)) {
                    auto img = std::make_unique<Gdiplus::Image>(resolved.c_str());
                    if (img && img->GetLastStatus() == Gdiplus::Ok) {
                        return img;
                    }
                }
            }
            return nullptr;
        };

        imgBgStudy = loadFirstValid({ L"assets/backgrounds/bg_study.png", L"backgrounds/bg_study.png" });
        imgBgOffice = loadFirstValid({ L"assets/backgrounds/bg_office.png", L"backgrounds/bg_office.png" });
        imgBgMansionGate = loadFirstValid({ L"assets/backgrounds/bg_mansion_gate.png", L"backgrounds/bg_mansion_gate.png" });
        imgBgCrimeScene = loadFirstValid({ L"assets/backgrounds/bg_crime_scene.png", L"backgrounds/bg_crime_scene.png" });
        imgBgPortraitZoom = loadFirstValid({ L"assets/backgrounds/bg_portrait_zoom.png", L"backgrounds/bg_portrait_zoom.png" });
        imgBgWindowZoom = loadFirstValid({ L"assets/backgrounds/bg_window_zoom.png", L"backgrounds/bg_window_zoom.png" });

        imgLucienIdle = loadFirstValid({ L"assets/characters/lucien/idle.png", L"characters/lucien/idle.png" });
        imgLucienThinking = loadFirstValid({ L"assets/characters/lucien/thinking.png", L"characters/lucien/thinking.png" });
        imgLucienSmug = loadFirstValid({ L"assets/characters/lucien/smug.png", L"characters/lucien/smug.png" });
        imgLucienShocked = loadFirstValid({ L"assets/characters/lucien/shocked.png", L"characters/lucien/shocked.png" });
        imgLucienObjection = loadFirstValid({ L"assets/characters/lucien/objection.png", L"characters/lucien/objection.png" });

        imgWilliam = loadFirstValid({ L"assets/characters/william/default.png", L"characters/william/default.png" });
        imgKeller = loadFirstValid({ L"assets/characters/keller/default.png", L"characters/keller/default.png" });
        imgValeria = loadFirstValid({ L"assets/characters/valeria/default.png", L"characters/valeria/default.png" });
        imgProtagonist = loadFirstValid({ L"assets/characters/protagonist/default.png", L"characters/protagonist/default.png" });
        imgVictoria = loadFirstValid({ L"assets/characters/victoria/default.png", L"characters/victoria/default.png" });
    }

    void initDatabase() {
        initStoryDatabase(profiles, evidences);
    }

    void initOpeningScript() {
        openingScript = getOpeningScript();
        openingIndex = 0;
    }

    void resetAllState() {
        currentLocation = LOC_NONE;
        explicitBg = BG_AUTO;
        examineTarget = -1;
        unlockedVictoriaTopic = false;
        unlockedChamberlainTopic = false;
        discussedChamberlain = false;
        hatchetLost = false;
        visitedGarden = false;
        visitedServants = false;
        for (int i = 0; i < 5; ++i) topicDoneReception[i] = false;
        for (int i = 0; i < 4; ++i) {
            topicDoneServants[i] = false;
            studyExamined[i] = false;
        }
        deductionStep = 0;
        for (int i = 0; i < 3; ++i) {
            deductionCleared[i] = false;
            deductionHintGiven[i] = false;
        }
        isDeductionEvaluating = false;
        deductionThinkTick = 0;
        activeSequence.clear();
        sequenceIndex = 0;
        sequenceOnComplete = nullptr;
        dialogueHistory.clear();
        selectedRecordIndex = 0;
        recordScrollOffset = 0;
        backlogScrollOffset = 0;
        notice.active = false;
        initDatabase();
        initOpeningScript();
    }

    bool hasCoreClues() const {
        return topicDoneReception[0] && topicDoneReception[2] && topicDoneReception[3] && topicDoneServants[2];
    }

    int countCollectedClues() const {
        int c = 0;
        if (topicDoneReception[0]) c++;
        if (topicDoneReception[2]) c++;
        if (topicDoneReception[3]) c++;
        if (topicDoneServants[0]) c++;
        if (topicDoneServants[2]) c++;
        if (topicDoneServants[3]) c++;
        return c;
    }

    int countUnlockedProfiles() const {
        int c = 0;
        for (const auto& p : profiles) if (p.unlocked) c++;
        return c;
    }

    int countUnlockedEvidences() const {
        int c = 0;
        for (const auto& e : evidences) if (e.unlocked) c++;
        return c;
    }

    bool hasAnySave() const {
        for (int i = 0; i < 3; ++i) if (saveSlots[i].exists) return true;
        return false;
    }

    SceneBg resolveCurrentBgKey() const {
        if (currentMode == MODE_TITLE_SCREEN) return BG_OFFICE;
        if (currentMode == MODE_DAY1_COMPLETE) return BG_MANSION_GATE;
        if (explicitBg != BG_AUTO) return explicitBg;
        if (currentMode == MODE_OPENING_SCRIPT) {
            if (openingIndex >= 54) return BG_STUDY;
            if (openingIndex == 21) return BG_PORTRAIT_ZOOM;
            if (openingIndex >= 15) return BG_CRIME_SCENE;
            if (openingIndex >= 12) return BG_MANSION_GATE;
            return BG_OFFICE;
        }
        if (currentLocation == LOC_GARDEN) return BG_WINDOW_ZOOM;
        if (currentLocation == LOC_STUDY) {
            if (examineTarget == 0) return BG_PORTRAIT_ZOOM;
            if (examineTarget == 3) return BG_WINDOW_ZOOM;
            return BG_CRIME_SCENE;
        }
        if (currentLocation == LOC_SERVANTS) return BG_MANSION_GATE;
        return BG_STUDY;
    }

    Gdiplus::Image* getBgImageByKey(SceneBg key) const {
        switch (key) {
        case BG_OFFICE: return imgBgOffice ? imgBgOffice.get() : imgBgStudy.get();
        case BG_MANSION_GATE: return imgBgMansionGate ? imgBgMansionGate.get() : imgBgStudy.get();
        case BG_CRIME_SCENE: return imgBgCrimeScene ? imgBgCrimeScene.get() : imgBgStudy.get();
        case BG_PORTRAIT_ZOOM: return imgBgPortraitZoom ? imgBgPortraitZoom.get() : imgBgCrimeScene.get();
        case BG_WINDOW_ZOOM: return imgBgWindowZoom ? imgBgWindowZoom.get() : imgBgStudy.get();
        case BG_STUDY:
        default: return imgBgStudy ? imgBgStudy.get() : imgBgOffice.get();
        }
    }

    void notifyBgCheck() {
        SceneBg target = resolveCurrentBgKey();
        if (target != lastDrawnBgKey) {
            fadeFromBgKey = lastDrawnBgKey;
            lastDrawnBgKey = target;
            bgFadeAlpha = 0.0f;
        }
    }

    void showNotice(const std::wstring& title, const std::wstring& name, bool isProfile = false, int timer = 140) {
        notice.active = true;
        notice.timer = timer;
        notice.title = title;
        notice.name = name;
        notice.isProfile = isProfile;
    }

    std::wstring getSlotFilePath(int slotNum) const {
        return getExeDir() + L"save/slot" + std::to_wstring(slotNum) + L".dat";
    }

    std::wstring getCurrentTimeString() const {
        time_t now = time(nullptr);
        tm localTime;
        localtime_s(&localTime, &now);
        wchar_t buf[64];
        wcsftime(buf, 64, L"%Y-%m-%d %H:%M", &localTime);
        return buf;
    }

    std::wstring getLocationDisplayName() const {
        if (currentMode == MODE_TITLE_SCREEN) return L"타이틀 화면";
        if (currentMode == MODE_DAY1_COMPLETE) return L"1일차 수사 종료";
        if (currentMode == MODE_OPENING_SCRIPT) {
            if (openingIndex >= 54) return L"서비톤 저택 응접실 · 오전";
            if (openingIndex >= 15) return L"서비톤 저택 서재 · 오전";
            if (openingIndex >= 12) return L"서비톤 저택 정문 · 오전";
            return L"실비우스 거리 탐정사무소";
        }
        if (currentMode == MODE_AI_DEDUCTION) return L"응접실 · 오후 5시 추리";
        if (currentLocation == LOC_RECEPTION) return L"서비톤 저택 응접실 · 오후 1시";
        if (currentLocation == LOC_STUDY) return L"서비톤 저택 서재 · 오후 1시";
        if (currentLocation == LOC_GARDEN) return L"서비톤 저택 정원 · 오후 1시";
        if (currentLocation == LOC_SERVANTS) return L"하인들의 침소 · 오후 1시";
        return L"서비톤 백작 저택 · 오후 1시";
    }

    void refreshAllSaveSlots() {
        std::wstring saveDir = getExeDir() + L"save";
        CreateDirectoryW(saveDir.c_str(), NULL);
        for (int i = 1; i <= 3; ++i) {
            saveSlots[i - 1] = SaveSlotInfo();
            saveSlots[i - 1].slotNum = i;

            std::wstring path = getSlotFilePath(i);
            std::ifstream fin(path.c_str(), std::ios::binary);
            if (!fin.is_open()) continue;

            saveSlots[i - 1].exists = true;
            std::string lineStr;
            while (std::getline(fin, lineStr)) {
                if (!lineStr.empty() && lineStr.back() == '\r') lineStr.pop_back();
                std::wstring line = utf8_decode(lineStr);
                size_t eqPos = line.find(L'=');
                if (eqPos == std::wstring::npos) continue;
                std::wstring key = line.substr(0, eqPos);
                std::wstring val = line.substr(eqPos + 1);

                // unescape \\n -> space for preview
                auto unescapePreview = [](std::wstring s) {
                    size_t p = 0;
                    while ((p = s.find(L"\\n", p)) != std::wstring::npos) {
                        s.replace(p, 2, L" ");
                        p += 1;
                    }
                    return s;
                };

                try {
                    if (key == L"TIMESTAMP") saveSlots[i - 1].timestamp = val;
                    else if (key == L"LOCATION_NAME") saveSlots[i - 1].locationName = val;
                    else if (key == L"SPEAKER") saveSlots[i - 1].previewSpeaker = val;
                    else if (key == L"TEXT") saveSlots[i - 1].previewText = unescapePreview(val);
                    else if (key == L"MODE") saveSlots[i - 1].savedMode = std::stoi(val);
                    else if (key == L"LOC") saveSlots[i - 1].savedLocation = std::stoi(val);
                    else if (key == L"OPENING_INDEX") saveSlots[i - 1].openingIndex = std::stoi(val);
                    else if (key == L"DEDUCTION_STEP") saveSlots[i - 1].deductionStep = std::stoi(val);
                } catch (...) {}
            }
            fin.close();
        }
    }

    InterMode getSafeSaveMode() const {
        InterMode base = currentMode;
        if (base == MODE_SAVE_LOAD || base == MODE_COURT_RECORD || base == MODE_MANOR_NAV || base == MODE_BACKLOG) {
            base = returnMode;
        }
        if (base == MODE_ACTIVE_SEQUENCE) {
            if (currentLocation == LOC_STUDY) return MODE_STUDY_MENU;
            if (currentLocation == LOC_SERVANTS) return MODE_SERVANTS_MENU;
            if (deductionStep >= 3) return MODE_DAY1_COMPLETE;
            if (discussedChamberlain && hasCoreClues()) return MODE_AI_DEDUCTION;
            return MODE_RECEPTION_MENU;
        }
        return base;
    }

    bool saveToSlot(int slotNum) {
        if (slotNum < 1 || slotNum > 3) return false;
        std::wstring saveDir = getExeDir() + L"save";
        CreateDirectoryW(saveDir.c_str(), NULL);

        std::wstring path = getSlotFilePath(slotNum);
        std::ofstream fout(path.c_str(), std::ios::binary);
        if (!fout.is_open()) return false;

        auto writeLine = [&](const std::string& key, const std::wstring& val) {
            std::wstring escaped = val;
            size_t pos = 0;
            while ((pos = escaped.find(L"\n", pos)) != std::wstring::npos) {
                escaped.replace(pos, 1, L"\\n");
                pos += 2;
            }
            fout << key << "=" << utf8_encode(escaped) << "\n";
        };
        auto writeInt = [&](const std::string& key, int val) {
            fout << key << "=" << std::to_string(val) << "\n";
        };

        InterMode safeMode = getSafeSaveMode();
        writeLine("VERSION", L"2");
        writeLine("TIMESTAMP", getCurrentTimeString());
        writeLine("LOCATION_NAME", getLocationDisplayName());
        writeLine("SPEAKER", currentSpeaker);
        writeLine("TEXT", fullDialogueText);
        writeInt("MODE", (int)safeMode);
        writeInt("LOC", (int)currentLocation);
        writeInt("OPENING_INDEX", openingIndex);
        writeInt("LEFT_CHAR", (int)curLeftChar);
        writeInt("RIGHT_CHAR", (int)curRightChar);
        writeInt("ACTIVE_CHAR", (int)curActiveChar);
        writeInt("EXPR", (int)currentExpression);
        writeInt("FLAG_VIC", unlockedVictoriaTopic ? 1 : 0);
        writeInt("FLAG_CHAM", unlockedChamberlainTopic ? 1 : 0);
        writeInt("FLAG_DISC", discussedChamberlain ? 1 : 0);
        writeInt("FLAG_HATCH", hatchetLost ? 1 : 0);
        writeInt("FLAG_GARDEN", visitedGarden ? 1 : 0);
        writeInt("FLAG_SERVANTS", visitedServants ? 1 : 0);
        writeInt("DEDUCTION_STEP", deductionStep);

        std::string recDone;
        for (int i = 0; i < 5; ++i) recDone += (topicDoneReception[i] ? "1" : "0");
        fout << "TOPIC_REC=" << recDone << "\n";

        std::string srvDone;
        for (int i = 0; i < 4; ++i) srvDone += (topicDoneServants[i] ? "1" : "0");
        fout << "TOPIC_SRV=" << srvDone << "\n";

        std::string stdDone;
        for (int i = 0; i < 4; ++i) stdDone += (studyExamined[i] ? "1" : "0");
        fout << "STUDY_EX=" << stdDone << "\n";

        writeInt("EXAMINE_TARGET", examineTarget);

        std::string dedDone;
        for (int i = 0; i < 3; ++i) dedDone += (deductionCleared[i] ? "1" : "0");
        fout << "DED_CLEARED=" << dedDone << "\n";

        std::string dedHint;
        for (int i = 0; i < 3; ++i) dedHint += (deductionHintGiven[i] ? "1" : "0");
        fout << "DED_HINT=" << dedHint << "\n";

        std::wstring profStr;
        bool first = true;
        for (const auto& p : profiles) {
            if (p.unlocked) {
                if (!first) profStr += L",";
                profStr += p.id;
                first = false;
            }
        }
        writeLine("PROFILES", profStr);

        std::wstring evStr;
        first = true;
        for (const auto& ev : evidences) {
            if (ev.unlocked) {
                if (!first) evStr += L",";
                evStr += ev.id;
                first = false;
            }
        }
        writeLine("EVIDENCES", evStr);

        fout.close();
        refreshAllSaveSlots();

        showNotice(L"저장 완료", L"슬롯 " + std::to_wstring(slotNum) + L"에 현재 진행 상황을 저장했습니다.", false);
        g_audio.playEvidenceUnlock();
        return true;
    }

    bool loadFromSlot(int slotNum) {
        if (slotNum < 1 || slotNum > 3) return false;
        std::wstring path = getSlotFilePath(slotNum);
        std::ifstream fin(path.c_str(), std::ios::binary);
        if (!fin.is_open()) return false;

        resetAllState();

        std::string lineStr;
        int targetMode = (int)MODE_RECEPTION_MENU;
        std::wstring loadedSpeaker = L"루시엔";
        std::wstring loadedDialogue = L"진행 상황을 불러왔습니다.";

        while (std::getline(fin, lineStr)) {
            if (!lineStr.empty() && lineStr.back() == '\r') lineStr.pop_back();
            std::wstring line = utf8_decode(lineStr);
            size_t eqPos = line.find(L'=');
            if (eqPos == std::wstring::npos) continue;
            std::wstring key = line.substr(0, eqPos);
            std::wstring val = line.substr(eqPos + 1);

            try {
                if (key == L"MODE") targetMode = std::stoi(val);
                else if (key == L"LOC") currentLocation = (ManorLocation)std::stoi(val);
                else if (key == L"OPENING_INDEX") openingIndex = std::stoi(val);
                else if (key == L"SPEAKER") loadedSpeaker = val;
                else if (key == L"TEXT") loadedDialogue = val;
                else if (key == L"LEFT_CHAR") curLeftChar = (CharacterId)std::stoi(val);
                else if (key == L"RIGHT_CHAR") curRightChar = (CharacterId)std::stoi(val);
                else if (key == L"ACTIVE_CHAR") curActiveChar = (CharacterId)std::stoi(val);
                else if (key == L"EXPR") currentExpression = (YakumoExpression)std::stoi(val);
                else if (key == L"FLAG_VIC") unlockedVictoriaTopic = (val == L"1");
                else if (key == L"FLAG_CHAM") unlockedChamberlainTopic = (val == L"1");
                else if (key == L"FLAG_DISC") discussedChamberlain = (val == L"1");
                else if (key == L"FLAG_HATCH") hatchetLost = (val == L"1");
                else if (key == L"FLAG_GARDEN") visitedGarden = (val == L"1");
                else if (key == L"FLAG_SERVANTS") visitedServants = (val == L"1");
                else if (key == L"DEDUCTION_STEP") deductionStep = std::stoi(val);
                else if (key == L"EXAMINE_TARGET") examineTarget = std::stoi(val);
                else if (key == L"TOPIC_REC") {
                    for (size_t i = 0; i < val.size() && i < 5; ++i) topicDoneReception[i] = (val[i] == L'1');
                } else if (key == L"TOPIC_SRV") {
                    for (size_t i = 0; i < val.size() && i < 4; ++i) topicDoneServants[i] = (val[i] == L'1');
                } else if (key == L"STUDY_EX") {
                    for (size_t i = 0; i < val.size() && i < 4; ++i) studyExamined[i] = (val[i] == L'1');
                } else if (key == L"DED_CLEARED") {
                    for (size_t i = 0; i < val.size() && i < 3; ++i) deductionCleared[i] = (val[i] == L'1');
                } else if (key == L"DED_HINT") {
                    for (size_t i = 0; i < val.size() && i < 3; ++i) deductionHintGiven[i] = (val[i] == L'1');
                } else if (key == L"PROFILES") {
                    std::wstringstream ss(val);
                    std::wstring item;
                    while (std::getline(ss, item, L',')) {
                        for (auto& prof : profiles) if (prof.id == item) prof.unlocked = true;
                    }
                } else if (key == L"EVIDENCES") {
                    std::wstringstream ss(val);
                    std::wstring item;
                    while (std::getline(ss, item, L',')) {
                        for (auto& ev : evidences) if (ev.id == item) ev.unlocked = true;
                    }
                }
            } catch (...) {}
        }
        fin.close();

        explicitBg = BG_AUTO;
        if (targetMode == MODE_OPENING_SCRIPT) {
            currentMode = MODE_OPENING_SCRIPT;
            applyOpeningLine(openingIndex);
        } else if (targetMode == MODE_DAY1_COMPLETE) {
            currentMode = MODE_DAY1_COMPLETE;
            g_audio.playBgm(L"assets/music/Before_the_City_Wakes.mp3");
        } else {
            if (targetMode == MODE_ACTIVE_SEQUENCE || targetMode == MODE_TITLE_SCREEN ||
                targetMode == MODE_MANOR_NAV || targetMode == MODE_COURT_RECORD ||
                targetMode == MODE_SAVE_LOAD || targetMode == MODE_BACKLOG) {
                targetMode = MODE_RECEPTION_MENU;
            }
            currentMode = (InterMode)targetMode;
            currentSpeaker = loadedSpeaker;
            setDialogue(loadedDialogue, false);
            if (currentLocation == LOC_NONE) currentLocation = LOC_RECEPTION;
            g_audio.playBgm(L"assets/music/Beneath_the_Iron_Bridge.mp3");
            updateDeductionEditVisibility();
        }

        notifyBgCheck();
        showNotice(L"불러오기 완료", L"슬롯 " + std::to_wstring(slotNum) + L"의 기록을 불러왔습니다.", false);
        g_audio.playEvidenceUnlock();
        return true;
    }

    void updateDeductionEditVisibility() {
        if (!g_hwndDeductionEdit) return;
        if (currentMode == MODE_AI_DEDUCTION && deductionStep < 3 && !isDeductionEvaluating) {
            ShowWindow(g_hwndDeductionEdit, SW_SHOW);
            SetFocus(g_hwndDeductionEdit);
        } else {
            ShowWindow(g_hwndDeductionEdit, SW_HIDE);
        }
    }

    bool isOverlayModal(InterMode m) const {
        return (m == MODE_SAVE_LOAD || m == MODE_COURT_RECORD || m == MODE_MANOR_NAV || m == MODE_BACKLOG);
    }

    bool isDetectivePart() const {
        return (currentMode == MODE_RECEPTION_MENU ||
                currentMode == MODE_STUDY_MENU ||
                currentMode == MODE_SERVANTS_MENU);
    }

    void openSaveLoadModal(bool saveMode) {
        if (g_hwndDeductionEdit) ShowWindow(g_hwndDeductionEdit, SW_HIDE);
        refreshAllSaveSlots();
        isSaveModeInModal = saveMode;
        if (!isOverlayModal(currentMode)) returnMode = currentMode;
        currentMode = MODE_SAVE_LOAD;
    }

    void openCourtRecord() {
        if (g_hwndDeductionEdit) ShowWindow(g_hwndDeductionEdit, SW_HIDE);
        if (!isOverlayModal(currentMode)) returnMode = currentMode;
        currentMode = MODE_COURT_RECORD;
        selectedRecordIndex = 0;
        recordScrollOffset = 0;
    }

    void openBacklog() {
        if (g_hwndDeductionEdit) ShowWindow(g_hwndDeductionEdit, SW_HIDE);
        if (!isOverlayModal(currentMode)) returnMode = currentMode;
        currentMode = MODE_BACKLOG;
        backlogScrollOffset = 0;
    }

    void openMoveModal() {
        if (!isDetectivePart()) return;
        if (g_hwndDeductionEdit) ShowWindow(g_hwndDeductionEdit, SW_HIDE);
        if (!isOverlayModal(currentMode)) returnMode = currentMode;
        currentMode = MODE_MANOR_NAV;
    }

    void closeModal() {
        currentMode = returnMode;
        if (isOverlayModal(currentMode)) {
            if (currentLocation == LOC_STUDY) currentMode = MODE_STUDY_MENU;
            else if (currentLocation == LOC_SERVANTS) currentMode = MODE_SERVANTS_MENU;
            else if (currentMode != MODE_TITLE_SCREEN && currentMode != MODE_DAY1_COMPLETE) {
                currentLocation = LOC_RECEPTION;
                currentMode = MODE_RECEPTION_MENU;
            }
        }
        updateDeductionEditVisibility();
        notifyBgCheck();
    }

    void moveToLocation(int locIndex) {
        if (g_hwndDeductionEdit) ShowWindow(g_hwndDeductionEdit, SW_HIDE);
        explicitBg = BG_AUTO;
        if (locIndex == 0) { // 응접실
            currentLocation = LOC_RECEPTION;
            currentMode = MODE_RECEPTION_MENU;
            curLeftChar = CHAR_LUCIEN;
            curRightChar = CHAR_PROTAGONIST;
            curActiveChar = CHAR_LUCIEN;
            currentSpeaker = L"루시엔";
            currentExpression = EXPR_IDLE;
            setDialogue(L"루시엔 씨는 제국 경찰에게서 받은 사건 파일을 유심히 읽고 있다.", false);
            currentSpeaker = L"나레이션";
            curActiveChar = CHAR_NONE;
        } else if (locIndex == 1) { // 서재
            currentLocation = LOC_STUDY;
            currentMode = MODE_STUDY_MENU;
            examineTarget = -1;
            curLeftChar = CHAR_NONE;
            curRightChar = CHAR_NONE;
            curActiveChar = CHAR_NONE;
            currentSpeaker = L"나레이션";
            currentExpression = EXPR_IDLE;
            setDialogue(L"서재에는 아무도 없다. 벽난로 위에는 아서 각하의 초상화가 걸려있다.", false);
        } else if (locIndex == 2) { // 정원
            currentLocation = LOC_GARDEN;
            if (!visitedGarden) {
                visitedGarden = true;
                unlockedVictoriaTopic = true;
                startSequence(getGardenSequence(), [this]() {
                    explicitBg = BG_AUTO;
                    currentLocation = LOC_RECEPTION;
                    currentMode = MODE_RECEPTION_MENU;
                    curLeftChar = CHAR_LUCIEN;
                    curRightChar = CHAR_PROTAGONIST;
                    curActiveChar = CHAR_NONE;
                    currentSpeaker = L"나레이션";
                    currentExpression = EXPR_IDLE;
                    setDialogue(L"응접실 '빅토리아 양에 대해서' 질문이 해금되었습니다.", false);
                    showNotice(L"새 질문 해금", L"응접실: 빅토리아 양에 대해서", true);
                    notifyBgCheck();
                });
            } else {
                curLeftChar = CHAR_PROTAGONIST;
                curRightChar = CHAR_VICTORIA;
                curActiveChar = CHAR_NONE;
                currentSpeaker = L"나레이션";
                currentExpression = EXPR_IDLE;
                currentMode = MODE_ACTIVE_SEQUENCE;
                activeSequence = {
                    { L"나레이션", getGardenRevisitText(), EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VICTORIA, CHAR_NONE, L"", L"", false, BG_WINDOW_ZOOM }
                };
                sequenceIndex = 0;
                sequenceOnComplete = [this]() {
                    explicitBg = BG_AUTO;
                    currentLocation = LOC_RECEPTION;
                    currentMode = MODE_RECEPTION_MENU;
                    curLeftChar = CHAR_LUCIEN;
                    curRightChar = CHAR_PROTAGONIST;
                    curActiveChar = CHAR_NONE;
                    currentSpeaker = L"나레이션";
                    setDialogue(L"루시엔 씨는 제국 경찰에게서 받은 사건 파일을 유심히 읽고 있다.", false);
                    notifyBgCheck();
                };
                applySequenceLine(0);
            }
        } else if (locIndex == 3) { // 하인들의 침소
            currentLocation = LOC_SERVANTS;
            if (!visitedServants) {
                visitedServants = true;
                startSequence(getServantsGreetingSequence(), [this]() {
                    explicitBg = BG_AUTO;
                    currentMode = MODE_SERVANTS_MENU;
                    curLeftChar = CHAR_PROTAGONIST;
                    curRightChar = CHAR_VALERIA;
                    curActiveChar = CHAR_VALERIA;
                    currentSpeaker = L"발레리아";
                    setDialogue(L"어찌 됐든 궁금한 사항이 있다면 다른 하인들한테 묻지 말고 저에게 질문해 주십시오.", false);
                    notifyBgCheck();
                });
            } else {
                currentMode = MODE_SERVANTS_MENU;
                curLeftChar = CHAR_PROTAGONIST;
                curRightChar = CHAR_VALERIA;
                curActiveChar = CHAR_VALERIA;
                currentSpeaker = L"발레리아";
                currentExpression = EXPR_IDLE;
                setDialogue(L"어찌 됐든 궁금한 사항이 있다면 다른 하인들한테 묻지 말고 저에게 질문해 주십시오.", false);
            }
        } else if (locIndex == 4) { // 오후 5시 추리
            if (!discussedChamberlain) {
                closeModal();
                showNotice(L"아직 잠겨 있습니다", L"하인들의 침소에서 체임벌린 정보를 얻고 응접실에서 대화하세요.", false);
                return;
            }
            startAfternoonDeduction();
        }
        notifyBgCheck();
    }

    void checkUnlocks(const ScriptLine& line) {
        if (!line.unlockProfileId.empty()) {
            for (auto& prof : profiles) {
                if (prof.id == line.unlockProfileId && !prof.unlocked) {
                    prof.unlocked = true;
                    showNotice(L"인물 등록", prof.name, true);
                    g_audio.playEvidenceUnlock();
                    break;
                }
            }
        }
        if (!line.unlockEvidenceId.empty()) {
            for (auto& ev : evidences) {
                if (ev.id == line.unlockEvidenceId && !ev.unlocked) {
                    ev.unlocked = true;
                    showNotice(L"수사 수첩 갱신", ev.title, false);
                    g_audio.playEvidenceUnlock();
                    break;
                }
            }
        }
    }

    void pushHistory(const std::wstring& speaker, const std::wstring& text) {
        if (text.empty()) return;
        if (!dialogueHistory.empty() && dialogueHistory.back().first == speaker && dialogueHistory.back().second == text) {
            return;
        }
        dialogueHistory.push_back({ speaker, text });
        if (dialogueHistory.size() > 80) {
            dialogueHistory.erase(dialogueHistory.begin());
        }
    }

    void applyOpeningLine(int index) {
        if (index >= 0 && index < (int)openingScript.size()) {
            const auto& line = openingScript[index];
            currentSpeaker = line.speaker;
            currentExpression = line.expression;
            curLeftChar = line.leftChar;
            curRightChar = line.rightChar;
            curActiveChar = line.activeChar;
            explicitBg = line.bg;
            setDialogue(line.text, true);
            checkUnlocks(line);
            notifyBgCheck();

            if (index >= 12) g_audio.playBgm(L"assets/music/Beneath_the_Iron_Bridge.mp3");
            else g_audio.playBgm(L"assets/music/Before_the_City_Wakes.mp3");

            if (line.expression == EXPR_SHOCKED || line.expression == EXPR_OBJECTION) {
                if (line.playBeep) g_audio.playShockSting();
            } else if (line.playBeep) {
                g_audio.playEvidenceUnlock();
            }
        }
    }

    void startSequence(const std::vector<ScriptLine>& lines, std::function<void()> onComplete) {
        if (lines.empty()) {
            if (onComplete) onComplete();
            return;
        }
        activeSequence = lines;
        sequenceIndex = 0;
        sequenceOnComplete = onComplete;
        currentMode = MODE_ACTIVE_SEQUENCE;
        applySequenceLine(0);
    }

    void applySequenceLine(int index) {
        if (index >= 0 && index < (int)activeSequence.size()) {
            const auto& line = activeSequence[index];
            currentSpeaker = line.speaker;
            currentExpression = line.expression;
            curLeftChar = line.leftChar;
            curRightChar = line.rightChar;
            curActiveChar = line.activeChar;
            explicitBg = line.bg;
            setDialogue(line.text, true);
            checkUnlocks(line);
            notifyBgCheck();

            if (line.playBeep) {
                if (line.expression == EXPR_SHOCKED || line.expression == EXPR_OBJECTION) g_audio.playShockSting();
                else g_audio.playEvidenceUnlock();
            }
        }
    }

    void advanceSequence() {
        if (sequenceIndex < (int)activeSequence.size() - 1) {
            sequenceIndex++;
            applySequenceLine(sequenceIndex);
        } else {
            auto cb = sequenceOnComplete;
            sequenceOnComplete = nullptr;
            if (cb) cb();
        }
    }

    void advanceOpening() {
        if (openingIndex < (int)openingScript.size() - 1) {
            openingIndex++;
            applyOpeningLine(openingIndex);
        } else {
            explicitBg = BG_AUTO;
            currentLocation = LOC_RECEPTION;
            currentMode = MODE_RECEPTION_MENU;
            curLeftChar = CHAR_LUCIEN;
            curRightChar = CHAR_PROTAGONIST;
            curActiveChar = CHAR_NONE;
            currentSpeaker = L"나레이션";
            currentExpression = EXPR_IDLE;
            setDialogue(L"루시엔 씨는 제국 경찰에게서 받은 사건 파일을 유심히 읽고 있다.", false);
            notifyBgCheck();
        }
    }

    void triggerReceptionTopic(int index) {
        if (index == 2 && !unlockedVictoriaTopic) {
            currentSpeaker = L"루시엔";
            curActiveChar = CHAR_LUCIEN;
            currentExpression = EXPR_THINKING;
            setDialogue(L"정원에서 빅토리아 양을 먼저 만나보고 오게.", false);
            showNotice(L"잠긴 질문", L"정원을 먼저 방문하세요.", false);
            return;
        }
        if (index == 4 && !unlockedChamberlainTopic) {
            currentSpeaker = L"루시엔";
            curActiveChar = CHAR_LUCIEN;
            currentExpression = EXPR_THINKING;
            setDialogue(L"하인들의 침소에서 발레리아 여사와 이야기를 나누고 오게.", false);
            showNotice(L"잠긴 질문", L"하인들의 침소 '아서 각하에 대해서'를 먼저 확인하세요.", false);
            return;
        }

        topicDoneReception[index] = true;
        bool lost = false;
        std::vector<ScriptLine> seq = getReceptionTopicSequence(index, lost);
        if (lost) {
            discussedChamberlain = true;
            hatchetLost = true;
        }
        startSequence(seq, [this, index]() {
            explicitBg = BG_AUTO;
            if (index == 4) {
                if (hasCoreClues()) {
                    startAfternoonDeduction();
                    return;
                }
                currentLocation = LOC_RECEPTION;
                currentMode = MODE_RECEPTION_MENU;
                curLeftChar = CHAR_LUCIEN;
                curRightChar = CHAR_PROTAGONIST;
                curActiveChar = CHAR_NONE;
                currentSpeaker = L"나레이션";
                currentExpression = EXPR_THINKING;
                setDialogue(L"오후 5시 추리 세션이 해금되었습니다. 남은 단서를 더 조사하거나 [6] 오후 5시 추리 시작을 선택하세요.", false);
                showNotice(L"추리 해금", L"언제든 오후 5시 추리를 시작할 수 있습니다.", false);
            } else {
                currentLocation = LOC_RECEPTION;
                currentMode = MODE_RECEPTION_MENU;
                curLeftChar = CHAR_LUCIEN;
                curRightChar = CHAR_PROTAGONIST;
                curActiveChar = CHAR_NONE;
                currentSpeaker = L"나레이션";
                currentExpression = EXPR_IDLE;
                setDialogue(L"루시엔 씨는 제국 경찰에게서 받은 사건 파일을 유심히 읽고 있다.", false);
            }
            notifyBgCheck();
        });
    }

    void triggerServantsTopic(int index) {
        topicDoneServants[index] = true;
        bool unlockChamberlain = false;
        std::vector<ScriptLine> seq = getServantsTopicSequence(index, unlockChamberlain);
        if (unlockChamberlain && !unlockedChamberlainTopic) {
            unlockedChamberlainTopic = true;
        }
        startSequence(seq, [this, index, unlockChamberlain]() {
            explicitBg = BG_AUTO;
            currentLocation = LOC_SERVANTS;
            currentMode = MODE_SERVANTS_MENU;
            curLeftChar = CHAR_PROTAGONIST;
            curRightChar = CHAR_VALERIA;
            curActiveChar = CHAR_VALERIA;
            currentSpeaker = L"발레리아";
            currentExpression = EXPR_IDLE;
            setDialogue(L"어찌 됐든 궁금한 사항이 있다면 다른 하인들한테 묻지 말고 저에게 질문해 주십시오.", false);
            if (unlockChamberlain) {
                showNotice(L"새 질문 해금", L"응접실: 앤드루 체임벌린에 대해서", true);
            }
            notifyBgCheck();
        });
    }

    void triggerStudyExamine(int index) {
        examineTarget = index;
        studyExamined[index] = true;
        currentSpeaker = L"나레이션";
        curActiveChar = CHAR_NONE;
        currentExpression = EXPR_IDLE;
        setDialogue(getStudyExamineDialogue(index), true);
        notifyBgCheck();
    }

    void startAfternoonDeduction() {
        currentLocation = LOC_RECEPTION;
        explicitBg = BG_STUDY;
        startSequence(getAfternoonDeductionIntroSequence(), [this]() {
            enterDeductionStep(deductionStep);
        });
        notifyBgCheck();
    }

    void enterDeductionStep(int step) {
        deductionStep = step;
        if (step >= 3) {
            startSequence(getDay1EpilogueSequence(), [this]() {
                currentMode = MODE_DAY1_COMPLETE;
                explicitBg = BG_MANSION_GATE;
                notifyBgCheck();
            });
            return;
        }

        auto leadIn = getDeductionTopicLeadInSequence(step);
        if (!leadIn.empty()) {
            startSequence(leadIn, [this]() {
                currentMode = MODE_AI_DEDUCTION;
                applyDeductionTopicPrompt();
            });
        } else {
            currentMode = MODE_AI_DEDUCTION;
            applyDeductionTopicPrompt();
        }
    }

    void applyDeductionTopicPrompt() {
        explicitBg = BG_STUDY;
        currentSpeaker = L"루시엔";
        curLeftChar = CHAR_LUCIEN;
        curRightChar = CHAR_PROTAGONIST;
        curActiveChar = CHAR_LUCIEN;
        currentExpression = EXPR_THINKING;
        setDialogue(getDeductionTopicPromptText(deductionStep), true);
        updateDeductionEditVisibility();
        notifyBgCheck();
    }

    void triggerDeductionHint() {
        if (deductionStep >= 3) return;
        deductionHintGiven[deductionStep] = true;
        currentSpeaker = L"루시엔";
        curActiveChar = CHAR_LUCIEN;
        currentExpression = EXPR_THINKING;
        setDialogue(getDeductionHintText(deductionStep), true);
    }

    void onDeductionPassed(const std::wstring& aiFeedback) {
        deductionCleared[deductionStep] = true;
        g_audio.playObjection();
        int nextStep = deductionStep + 1;
        startSequence(getDeductionPassSequence(deductionStep, aiFeedback), [this, nextStep]() {
            enterDeductionStep(nextStep);
        });
    }

    void onDeductionFailed(const std::wstring& aiFeedback) {
        currentSpeaker = L"루시엔";
        curActiveChar = CHAR_LUCIEN;
        currentExpression = EXPR_THINKING;
        setDialogue(getDeductionFailDialogue(deductionStep, aiFeedback), true);
    }

    void startAsyncDeductionEvaluation(HWND hWnd, const std::wstring& userInput) {
        if (isDeductionEvaluating) return;
        isDeductionEvaluating = true;
        deductionThinkTick = 0;
        currentSpeaker = L"루시엔";
        curActiveChar = CHAR_LUCIEN;
        currentExpression = EXPR_THINKING;
        {
            std::lock_guard<std::mutex> lock(dialogueMutex);
            fullDialogueText = L"음... 자네의 가설을 꼼꼼히 따져보겠네. 잠시만 기다리게.";
            displayedDialogueText = fullDialogueText;
            isTyping = false;
        }
        if (g_hwndDeductionEdit) ShowWindow(g_hwndDeductionEdit, SW_HIDE);
        InvalidateRect(hWnd, NULL, FALSE);
        evaluateDeductionAsync(hWnd, deductionStep, userInput);
    }

    void restartStory() {
        resetAllState();
        currentMode = MODE_OPENING_SCRIPT;
        if (g_hwndDeductionEdit) {
            SetWindowTextW(g_hwndDeductionEdit, L"");
            ShowWindow(g_hwndDeductionEdit, SW_HIDE);
        }
        g_audio.playBgm(L"assets/music/Before_the_City_Wakes.mp3");
        applyOpeningLine(0);
        bgFadeAlpha = 1.0f;
        lastDrawnBgKey = resolveCurrentBgKey();
    }

    Gdiplus::Image* getCharacterImage(CharacterId id, YakumoExpression expr) const {
        switch (id) {
        case CHAR_LUCIEN:
            switch (expr) {
            case EXPR_THINKING: return imgLucienThinking ? imgLucienThinking.get() : imgLucienIdle.get();
            case EXPR_SMUG: return imgLucienSmug ? imgLucienSmug.get() : imgLucienIdle.get();
            case EXPR_SHOCKED: return imgLucienShocked ? imgLucienShocked.get() : imgLucienIdle.get();
            case EXPR_OBJECTION: return imgLucienObjection ? imgLucienObjection.get() : imgLucienIdle.get();
            default: return imgLucienIdle.get();
            }
        case CHAR_WILLIAM: return imgWilliam.get();
        case CHAR_KELLER: return imgKeller.get();
        case CHAR_VALERIA: return imgValeria.get();
        case CHAR_PROTAGONIST: return imgProtagonist.get();
        case CHAR_VICTORIA: return imgVictoria.get();
        default: return nullptr;
        }
    }

    Gdiplus::Image* getProfilePortrait(const std::wstring& id) const {
        if (id == L"lucien") return imgLucienIdle.get();
        if (id == L"protagonist") return imgProtagonist.get();
        if (id == L"william") return imgWilliam.get();
        if (id == L"keller") return imgKeller.get();
        if (id == L"valeria") return imgValeria.get();
        if (id == L"victoria") return imgVictoria.get();
        return nullptr;
    }

    void setDialogue(const std::wstring& text, bool addToHistory = true) {
        std::lock_guard<std::mutex> lock(dialogueMutex);
        std::wstring cleaned = text;
        size_t pos = 0;
        while ((pos = cleaned.find(L"\\n", pos)) != std::wstring::npos) {
            cleaned.replace(pos, 2, L"\n");
            pos += 1;
        }
        fullDialogueText = cleaned;
        displayedDialogueText = L"";
        typingIndex = 0;
        blipCounter = 0;
        isTyping = true;
        if (addToHistory) pushHistory(currentSpeaker, cleaned);
    }

    void finishTyping() {
        std::lock_guard<std::mutex> lock(dialogueMutex);
        displayedDialogueText = fullDialogueText;
        typingIndex = fullDialogueText.size();
        isTyping = false;
    }

    void updateTyping() {
        std::lock_guard<std::mutex> lock(dialogueMutex);
        if (!isTyping) return;
        if (typingIndex < fullDialogueText.size()) {
            wchar_t c = fullDialogueText[typingIndex];
            displayedDialogueText += c;
            typingIndex++;

            bool isPunct = (c == L' ' || c == L'\t' || c == L'\n' || c == L'\r' ||
                            c == L'.' || c == L',' || c == L'!' || c == L'?' ||
                            c == L'~' || c == L'(' || c == L')' || c == L'-');
            if (!isPunct) {
                blipCounter++;
                if (blipCounter % 2 == 1) {
                    g_audio.playTextBlip(currentSpeaker);
                }
            }
        } else {
            isTyping = false;
        }
    }
};

GameEngine g_game;
int g_hoverId = -1;

// Hover IDs:
// 100..104: Top HUD buttons (Move, Backlog, Record, Save, Mute)
// 200..210: Active Choice / Title / Complete / Modal buttons
// 300..320: List items in Court Record

HWND g_hMainWindow = NULL;
HWND g_hwndDeductionEdit = NULL;
static WNDPROC g_oldEditProc = NULL;

// ============================================================================
// Graphics Helpers (Cover Fit, Rounded Rect, Victorian Panel, Character)
// ============================================================================
void drawImageCover(Graphics& g, Image* img, int x, int y, int w, int h, float alpha = 1.0f) {
    if (!img || w <= 0 || h <= 0) return;
    int iw = (int)img->GetWidth();
    int ih = (int)img->GetHeight();
    if (iw <= 0 || ih <= 0) return;

    float targetAspect = (float)w / (float)h;
    float srcAspect = (float)iw / (float)ih;

    int sx = 0, sy = 0, sw = iw, sh = ih;
    if (srcAspect > targetAspect) {
        sw = (int)(ih * targetAspect);
        sx = (iw - sw) / 2;
    } else {
        sh = (int)(iw / targetAspect);
        sy = (ih - sh) / 2;
    }

    Rect dest(x, y, w, h);
    if (alpha >= 0.999f) {
        g.DrawImage(img, dest, sx, sy, sw, sh, UnitPixel);
    } else {
        ImageAttributes attr;
        ColorMatrix cm = {
            1, 0, 0, 0, 0,
            0, 1, 0, 0, 0,
            0, 0, 1, 0, 0,
            0, 0, 0, alpha, 0,
            0, 0, 0, 0, 1
        };
        attr.SetColorMatrix(&cm, ColorMatrixFlagsDefault, ColorAdjustTypeBitmap);
        g.DrawImage(img, dest, sx, sy, sw, sh, UnitPixel, &attr);
    }
}

void drawSprite(Graphics& g, Image* img, int x, int y, int w, int h, bool flipX, bool dimmed) {
    if (!img) return;
    int iw = (int)img->GetWidth();
    int ih = (int)img->GetHeight();

    ImageAttributes imgAttr;
    if (dimmed) {
        ColorMatrix cm = {
            0.52f, 0.0f,  0.0f,  0.0f, 0.0f,
            0.0f,  0.52f, 0.0f,  0.0f, 0.0f,
            0.0f,  0.0f,  0.56f, 0.0f, 0.0f,
            0.0f,  0.0f,  0.0f,  0.88f, 0.0f,
            0.0f,  0.0f,  0.0f,  0.0f, 1.0f
        };
        imgAttr.SetColorMatrix(&cm, ColorMatrixFlagsDefault, ColorAdjustTypeBitmap);
    }

    if (flipX) {
        Point destPts[3] = { Point(x + w, y), Point(x, y), Point(x + w, y + h) };
        g.DrawImage(img, destPts, 3, 0, 0, iw, ih, UnitPixel, dimmed ? &imgAttr : NULL);
    } else {
        Rect dest(x, y, w, h);
        g.DrawImage(img, dest, 0, 0, iw, ih, UnitPixel, dimmed ? &imgAttr : NULL);
    }
}

void addRoundRect(GraphicsPath& path, int x, int y, int w, int h, int r) {
    int d = r * 2;
    if (d > w) d = w;
    if (d > h) d = h;
    path.AddArc(x, y, d, d, 180, 90);
    path.AddArc(x + w - d, y, d, d, 270, 90);
    path.AddArc(x + w - d, y + h - d, d, d, 0, 90);
    path.AddArc(x, y + h - d, d, d, 90, 90);
    path.CloseFigure();
}

void fillRoundRect(Graphics& g, int x, int y, int w, int h, int r, Color fill) {
    GraphicsPath path;
    addRoundRect(path, x, y, w, h, r);
    SolidBrush b(fill);
    g.FillPath(&b, &path);
}

void drawRoundRectBorder(Graphics& g, int x, int y, int w, int h, int r, Color stroke, float width = 1.0f) {
    GraphicsPath path;
    addRoundRect(path, x, y, w, h, r);
    Pen p(stroke, width);
    g.DrawPath(&p, &path);
}

void drawCornerFlourish(Graphics& g, int x, int y, int size, int corner, Color color) {
    Pen p(color, 1.3f);
    if (corner == 0) {
        g.DrawLine(&p, x, y + size, x, y);
        g.DrawLine(&p, x, y, x + size, y);
    } else if (corner == 1) {
        g.DrawLine(&p, x, y + size, x, y);
        g.DrawLine(&p, x, y, x - size, y);
    } else if (corner == 2) {
        g.DrawLine(&p, x, y - size, x, y);
        g.DrawLine(&p, x, y, x + size, y);
    } else {
        g.DrawLine(&p, x, y - size, x, y);
        g.DrawLine(&p, x, y, x - size, y);
    }
}

void drawDialoguePanel(Graphics& g, int x, int y, int w, int h) {
    // 은은한 드롭 섀도우
    fillRoundRect(g, x + 2, y + 4, w, h, 10, Color(110, 0, 0, 0));
    // 다크 벨벳 반투명 배경
    fillRoundRect(g, x, y, w, h, 10, Color(232, 14, 13, 19));
    // 외곽 황동 보더
    drawRoundRectBorder(g, x, y, w, h, 10, Color(235, 200, 165, 65), 1.6f);
    // 내부 미세 라인
    drawRoundRectBorder(g, x + 5, y + 5, w - 10, h - 10, 7, Color(90, 212, 175, 55), 1.0f);
    // 네 모서리 절제된 오너먼트
    Color cGold(210, 232, 198, 95);
    drawCornerFlourish(g, x + 10, y + 10, 12, 0, cGold);
    drawCornerFlourish(g, x + w - 10, y + 10, 12, 1, cGold);
    drawCornerFlourish(g, x + 10, y + h - 10, 12, 2, cGold);
    drawCornerFlourish(g, x + w - 10, y + h - 10, 12, 3, cGold);
}

void drawModalPanel(Graphics& g, int x, int y, int w, int h) {
    fillRoundRect(g, x + 4, y + 8, w, h, 12, Color(140, 0, 0, 0));
    fillRoundRect(g, x, y, w, h, 12, Color(246, 18, 16, 22));
    drawRoundRectBorder(g, x, y, w, h, 12, Color(235, 205, 170, 65), 1.6f);
    drawRoundRectBorder(g, x + 5, y + 5, w - 10, h - 10, 9, Color(75, 212, 175, 55), 1.0f);
}

static inline void drawTextStr(Graphics& g, const std::wstring& s, const Gdiplus::Font& f, const RectF& r, const StringFormat* sf, Color c) {
    SolidBrush b(c);
    g.DrawString(s.c_str(), -1, &f, r, sf, &b);
}

static inline void drawTextPt(Graphics& g, const std::wstring& s, const Gdiplus::Font& f, const PointF& pt, Color c) {
    SolidBrush b(c);
    g.DrawString(s.c_str(), -1, &f, pt, &b);
}

void drawPillButton(Graphics& g, const UiRect& r, const wchar_t* label, bool hovered, Color baseBg, Color hoverBg, Color border, Color textClr, Gdiplus::Font& font) {
    fillRoundRect(g, r.x, r.y, r.w, r.h, 7, hovered ? hoverBg : baseBg);
    drawRoundRectBorder(g, r.x, r.y, r.w, r.h, 7, hovered ? Color(255, 245, 215, 120) : border, hovered ? 1.4f : 1.0f);
    StringFormat sf;
    sf.SetAlignment(StringAlignmentCenter);
    sf.SetLineAlignment(StringAlignmentCenter);
    SolidBrush tb(hovered ? Color(255, 255, 252, 240) : textClr);
    RectF rf((REAL)r.x, (REAL)r.y, (REAL)r.w, (REAL)r.h);
    g.DrawString(label, -1, &font, rf, &sf, &tb);
}

Color getSpeakerAccent(const std::wstring& speaker) {
    if (speaker == L"루시엔") return Color(255, 212, 175, 65);
    if (speaker == L"나") return Color(255, 86, 138, 204);
    if (speaker == L"켈러 경감") return Color(255, 205, 118, 56);
    if (speaker == L"발레리아") return Color(255, 168, 98, 178);
    if (speaker == L"빅토리아") return Color(255, 218, 108, 138);
    if (speaker == L"윌리엄") return Color(255, 72, 168, 132);
    if (speaker == L"신문 기사" || speaker == L"메모 추가") return Color(255, 205, 84, 72);
    return Color(255, 160, 155, 145);
}

std::wstring getSpeakerNameOfChar(CharacterId id) {
    switch (id) {
    case CHAR_LUCIEN: return L"루시엔";
    case CHAR_PROTAGONIST: return L"나";
    case CHAR_WILLIAM: return L"윌리엄";
    case CHAR_KELLER: return L"켈러 경감";
    case CHAR_VALERIA: return L"발레리아";
    case CHAR_VICTORIA: return L"빅토리아";
    case CHAR_ARTHUR: return L"아서 각하";
    default: return L"";
    }
}

void drawCharacterPortrait(Graphics& g, CharacterId id, YakumoExpression expr, bool onLeft, bool isActive) {
    if (id == CHAR_NONE) return;
    Image* img = g_game.getCharacterImage(id, expr);
    if (!img) return;

    // 896x1200 비율 유지 (0.7467)
    int charH = 540;
    int charW = (int)(charH * ((float)img->GetWidth() / (float)img->GetHeight()));
    int lift = isActive ? -10 : 0;
    int x = onLeft ? 68 : (VIEW_W - 68 - charW);
    int y = VIEW_H - charH + 30 + lift;

    // 루시엔은 왼쪽을 향해 정면/오른쪽 포인트(원본이 오른쪽을 향함), 나머지는 원본이 왼쪽을 향함
    bool flipX = (id == CHAR_LUCIEN) ? !onLeft : onLeft;
    drawSprite(g, img, x, y, charW, charH, flipX, !isActive);
}

// ============================================================================
// Dynamic Layout Calculations
// ============================================================================
struct TopHudButtons {
    UiRect move, backlog, record, save, mute;
};

TopHudButtons getTopHudButtons() {
    TopHudButtons b;
    int y = 10, h = 34, gap = 8;
    int curX = VIEW_W - 24;

    b.mute    = { curX - 88,  y, 88,  h }; curX = b.mute.x - gap;
    b.save    = { curX - 110, y, 110, h }; curX = b.save.x - gap;
    b.record  = { curX - 116, y, 116, h }; curX = b.record.x - gap;
    b.backlog = { curX - 102, y, 102, h }; curX = b.backlog.x - gap;
    b.move    = { curX - 116, y, 116, h };
    return b;
}

struct ChoiceEntry {
    std::wstring key;
    std::wstring label;
    std::wstring badge;
    Color badgeColor;
    bool locked = false;
    bool highlight = false;
    int actionId = 0; // 0..N
};

std::vector<ChoiceEntry> buildCurrentChoices() {
    std::vector<ChoiceEntry> list;
    if (g_game.currentMode == MODE_RECEPTION_MENU) {
        list.push_back({ L"1", L"서류의 내용은 어떤가요?", g_game.topicDoneReception[0] ? L"완료" : L"", Color(255, 88, 198, 138), false, false, 0 });
        list.push_back({ L"2", L"켈러 경감과 아는 사이신가요?", g_game.topicDoneReception[1] ? L"완료" : L"", Color(255, 88, 198, 138), false, false, 1 });
        list.push_back({ L"3", L"빅토리아 양에 대해서",
            !g_game.unlockedVictoriaTopic ? L"잠김" : (g_game.topicDoneReception[2] ? L"완료" : L"신규"),
            !g_game.unlockedVictoriaTopic ? Color(255, 160, 145, 135) : (g_game.topicDoneReception[2] ? Color(255, 88, 198, 138) : Color(255, 245, 200, 90)),
            !g_game.unlockedVictoriaTopic, false, 2 });
        list.push_back({ L"4", L"베네딕트 씨에 대해서", g_game.topicDoneReception[3] ? L"완료" : L"", Color(255, 88, 198, 138), false, false, 3 });
        list.push_back({ L"5", L"앤드루 체임벌린에 대해서",
            !g_game.unlockedChamberlainTopic ? L"잠김" : (g_game.topicDoneReception[4] ? L"완료" : L"신규"),
            !g_game.unlockedChamberlainTopic ? Color(255, 160, 145, 135) : (g_game.topicDoneReception[4] ? Color(255, 88, 198, 138) : Color(255, 245, 200, 90)),
            !g_game.unlockedChamberlainTopic, false, 4 });
        if (g_game.discussedChamberlain && g_game.deductionStep < 3) {
            list.push_back({ L"6", L"오후 5시 AI 추리 시작", L"진행", Color(255, 255, 215, 100), false, true, 10 });
        }
        list.push_back({ L"M", L"다른 장소로 이동", L"", Color(255, 212, 175, 55), false, false, 99 });
    } else if (g_game.currentMode == MODE_SERVANTS_MENU) {
        list.push_back({ L"1", L"오늘 사건에 대해서", g_game.topicDoneServants[0] ? L"완료" : L"", Color(255, 88, 198, 138), false, false, 0 });
        list.push_back({ L"2", L"경찰을 믿지 않는 이유", g_game.topicDoneServants[1] ? L"완료" : L"", Color(255, 88, 198, 138), false, false, 1 });
        list.push_back({ L"3", L"사건 신고의 경위", g_game.topicDoneServants[2] ? L"완료" : L"", Color(255, 88, 198, 138), false, false, 2 });
        list.push_back({ L"4", L"아서 각하에 대해서", g_game.topicDoneServants[3] ? L"완료" : L"", Color(255, 88, 198, 138), false, false, 3 });
        list.push_back({ L"M", L"다른 장소로 이동", L"", Color(255, 212, 175, 55), false, false, 99 });
    } else if (g_game.currentMode == MODE_STUDY_MENU) {
        list.push_back({ L"1", L"아서 각하의 초상화 조사", g_game.studyExamined[0] ? L"확인" : L"", Color(255, 88, 198, 138), false, false, 0 });
        list.push_back({ L"2", L"마스킹 테이프 조사", g_game.studyExamined[1] ? L"확인" : L"", Color(255, 88, 198, 138), false, false, 1 });
        list.push_back({ L"3", L"서재 출입문 조사", g_game.studyExamined[2] ? L"확인" : L"", Color(255, 88, 198, 138), false, false, 2 });
        list.push_back({ L"4", L"대형 창문 조사", g_game.studyExamined[3] ? L"확인" : L"", Color(255, 88, 198, 138), false, false, 3 });
        list.push_back({ L"M", L"다른 장소로 이동", L"", Color(255, 212, 175, 55), false, false, 99 });
    }
    return list;
}

UiRect getChoiceRect(int idx, int total) {
    int cw = 480;
    int ch = 46;
    int gap = 9;
    int totalH = total * ch + (total - 1) * gap;
    int startY = 82 + (396 - totalH) / 2;
    if (startY < 74) startY = 74;
    int cx = (VIEW_W - cw) / 2;
    return { cx, startY + idx * (ch + gap), cw, ch };
}

void executeChoiceAction(int actionId) {
    if (actionId == 99) {
        g_game.openMoveModal();
        return;
    }
    if (actionId == 10) {
        g_game.startAfternoonDeduction();
        return;
    }
    if (g_game.currentMode == MODE_RECEPTION_MENU) {
        g_game.triggerReceptionTopic(actionId);
    } else if (g_game.currentMode == MODE_SERVANTS_MENU) {
        g_game.triggerServantsTopic(actionId);
    } else if (g_game.currentMode == MODE_STUDY_MENU) {
        g_game.triggerStudyExamine(actionId);
    }
}

void triggerSubmitDeduction(HWND hWnd) {
    if (!g_hwndDeductionEdit || g_game.isDeductionEvaluating) return;
    wchar_t buf[1024] = { 0 };
    GetWindowTextW(g_hwndDeductionEdit, buf, 1023);
    std::wstring inputStr(buf);
    while (!inputStr.empty() && (inputStr.front() == L' ' || inputStr.front() == L'\t' || inputStr.front() == L'\r' || inputStr.front() == L'\n')) inputStr.erase(0, 1);
    while (!inputStr.empty() && (inputStr.back() == L' ' || inputStr.back() == L'\t' || inputStr.back() == L'\r' || inputStr.back() == L'\n')) inputStr.pop_back();

    if (inputStr.empty()) {
        g_game.showNotice(L"추리 미입력", L"입력란에 추리 내용을 작성한 뒤 제출하세요.", false, 110);
        InvalidateRect(hWnd, NULL, FALSE);
        return;
    }
    g_game.startAsyncDeductionEvaluation(hWnd, inputStr);
}

LRESULT CALLBACK DeductionEditSubclassProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == WM_KEYDOWN && wParam == VK_RETURN) {
        SendMessage(GetParent(hWnd), WM_COMMAND, MAKEWPARAM(1001, 1), (LPARAM)hWnd);
        return 0;
    }
    if (msg == WM_CHAR && wParam == VK_RETURN) {
        return 0;
    }
    return CallWindowProc(g_oldEditProc, hWnd, msg, wParam, lParam);
}

// ============================================================================
// Screen Renderers
// ============================================================================
void renderTitleScreen(Graphics& g) {
    drawImageCover(g, g_game.imgBgOffice.get(), 0, 0, VIEW_W, VIEW_H, 1.0f);

    // 좌->우 그라데이션 비네트
    LinearGradientBrush grad(Point(0, 0), Point(VIEW_W, 0), Color(235, 11, 10, 15), Color(95, 11, 10, 15));
    g.FillRectangle(&grad, 0, 0, VIEW_W, VIEW_H);

    // 하단 은은한 비네트
    LinearGradientBrush bGrad(Point(0, VIEW_H - 180), Point(0, VIEW_H), Color(0, 10, 9, 14), Color(200, 10, 9, 14));
    g.FillRectangle(&bGrad, 0, VIEW_H - 180, VIEW_W, 180);

    // 우측 루시엔 전신
    Image* lucien = g_game.getCharacterImage(CHAR_LUCIEN, EXPR_SMUG);
    if (lucien) {
        int ch = 640;
        int cw = (int)(ch * ((float)lucien->GetWidth() / (float)lucien->GetHeight()));
        drawSprite(g, lucien, VIEW_W - cw - 70, VIEW_H - ch + 28, cw, ch, true, false);
    }

    // 타이틀 로고
    Gdiplus::Font fEyebrow(L"Georgia", 13, FontStyleBold, UnitPixel);
    Gdiplus::Font fTitleEn(L"Georgia", 48, FontStyleBold, UnitPixel);
    Gdiplus::Font fTitleKr(L"맑은 고딕", 26, FontStyleBold, UnitPixel);
    Gdiplus::Font fEp(L"맑은 고딕", 14, FontStyleBold, UnitPixel);
    Gdiplus::Font fBtn(L"맑은 고딕", 15, FontStyleBold, UnitPixel);
    Gdiplus::Font fCopy(L"Georgia", 11, FontStyleRegular, UnitPixel);

    SolidBrush gold(Color(255, 240, 210, 115));
    SolidBrush mutedGold(Color(220, 200, 170, 90));
    SolidBrush ivory(Color(255, 245, 240, 228));
    SolidBrush shadow(Color(190, 0, 0, 0));

    g.DrawString(L"VICTORIAN MYSTERY ADVENTURE", -1, &fEyebrow, PointF(84, 116), &mutedGold);
    g.DrawString(L"ARMCHAIR DETECTIVE", -1, &fTitleEn, PointF(86, 144), &shadow);
    g.DrawString(L"ARMCHAIR DETECTIVE", -1, &fTitleEn, PointF(84, 142), &gold);
    g.DrawString(L"안락의자 탐정 루시엔", -1, &fTitleKr, PointF(88, 206), &ivory);

    // 구분선
    Pen divPen(Color(190, 212, 175, 65), 1.4f);
    g.DrawLine(&divPen, 86, 256, 480, 256);
    g.DrawString(L"제1화  ·  서비톤 백작 저택 밀실 살인사건", -1, &fEp, PointF(86, 270), &mutedGold);

    // 버튼 4개
    bool hasSave = g_game.hasAnySave();
    const wchar_t* labels[4] = {
        L"처음부터 시작",
        hasSave ? L"이어하기 (불러오기)" : L"이어하기 (저장 기록 없음)",
        L"수사 수첩 보기",
        L"게임 종료"
    };
    for (int i = 0; i < 4; ++i) {
        UiRect r = { 86, 354 + i * 62, 330, 48 };
        bool hov = (g_hoverId == 200 + i);
        bool dim = (i == 1 && !hasSave);
        Color nBg = (i == 0) ? Color(235, 58, 42, 24) : Color(210, 24, 22, 30);
        Color hBg = (i == 0) ? Color(245, 92, 66, 34) : Color(235, 48, 40, 56);
        Color bdr = (i == 0) ? Color(240, 230, 192, 85) : (dim ? Color(90, 120, 110, 100) : Color(150, 185, 155, 75));
        Color txt = dim ? Color(145, 175, 168, 158) : (i == 0 ? Color(255, 255, 244, 210) : Color(240, 235, 226, 210));
        drawPillButton(g, r, labels[i], hov && !dim, nBg, hBg, bdr, txt, fBtn);
    }

    { SolidBrush _sb(Color(165, 175, 162, 145)); g.DrawString(L"2129 Lonidia · Lucien Detective Agency", -1, &fCopy, PointF(86, 664), &_sb); }
}

void renderTopHud(Graphics& g) {
    // 상단 반투명 바
    LinearGradientBrush topGrad(Point(0, 0), Point(0, 62), Color(205, 10, 10, 14), Color(0, 10, 10, 14));
    g.FillRectangle(&topGrad, 0, 0, VIEW_W, 62);

    // 좌측 장소 배지
    Gdiplus::Font fLoc(L"맑은 고딕", 13, FontStyleBold, UnitPixel);
    std::wstring locText = g_game.getLocationDisplayName();
    RectF measured;
    g.MeasureString(locText.c_str(), -1, &fLoc, PointF(0, 0), &measured);
    int pillW = (int)measured.Width + 32;
    fillRoundRect(g, 24, 10, pillW, 34, 7, Color(205, 16, 15, 22));
    drawRoundRectBorder(g, 24, 10, pillW, 34, 7, Color(165, 200, 165, 65), 1.0f);
    StringFormat sfL;
    sfL.SetAlignment(StringAlignmentCenter);
    sfL.SetLineAlignment(StringAlignmentCenter);
    { SolidBrush _sb(Color(255, 242, 216, 130)); g.DrawString(locText.c_str(), -1, &fLoc, RectF(24, 10, (REAL)pillW, 34), &sfL, &_sb); }

    // 탐정 파트 단서 진행도
    if (g_game.isDetectivePart()) {
        int collected = g_game.countCollectedClues();
        std::wstring prog = L"단서 " + std::to_wstring(collected) + L"/6";
        int px = 24 + pillW + 10;
        int pw = 88;
        fillRoundRect(g, px, 10, pw, 34, 7, Color(195, 18, 24, 22));
        drawRoundRectBorder(g, px, 10, pw, 34, 7, Color(145, 92, 178, 130), 1.0f);
        { SolidBrush _sb(Color(255, 158, 228, 182)); g.DrawString(prog.c_str(), -1, &fLoc, RectF((REAL)px, 10, (REAL)pw, 34), &sfL, &_sb); }
    }

    // 우측 퀵 버튼
    TopHudButtons b = getTopHudButtons();
    Gdiplus::Font fBtn(L"맑은 고딕", 12, FontStyleBold, UnitPixel);
    Color nBg(195, 18, 17, 24);
    Color hBg(235, 52, 42, 34);
    Color bdr(140, 185, 155, 75);
    Color txt(240, 238, 228, 208);

    if (g_game.isDetectivePart()) {
        drawPillButton(g, b.move, L"저택 이동 (M)", g_hoverId == 100, Color(205, 42, 30, 22), Color(240, 74, 52, 34), Color(190, 212, 175, 65), Color(255, 245, 224, 155), fBtn);
    }
    drawPillButton(g, b.backlog, L"기록 (L)", g_hoverId == 101, nBg, hBg, bdr, txt, fBtn);
    drawPillButton(g, b.record,  L"수사 수첩 (C)", g_hoverId == 102, nBg, hBg, bdr, txt, fBtn);
    drawPillButton(g, b.save,    L"저장/로드 (S)", g_hoverId == 103, nBg, hBg, bdr, txt, fBtn);
    drawPillButton(g, b.mute,    g_audio.muted ? L"음향 OFF" : L"음향 ON", g_hoverId == 104,
        g_audio.muted ? Color(195, 44, 22, 24) : nBg, hBg, bdr,
        g_audio.muted ? Color(240, 230, 145, 145) : txt, fBtn);
}

void renderDialogueBox(Graphics& g, int boxX, int boxY, int boxW, int boxH, bool showFooterHint) {
    drawDialoguePanel(g, boxX, boxY, boxW, boxH);

    bool isNarration = (g_game.currentSpeaker.empty() || g_game.currentSpeaker == L"나레이션");
    std::wstring displayText;
    bool typing = false;
    {
        std::lock_guard<std::mutex> lock(g_game.dialogueMutex);
        displayText = g_game.displayedDialogueText;
        typing = g_game.isTyping;
    }

    // 화자 이름표 (나레이션일 때는 생략하여 자연스럽게 표시)
    if (!isNarration) {
        Gdiplus::Font fSpeaker(L"맑은 고딕", 15, FontStyleBold, UnitPixel);
        RectF sm;
        g.MeasureString(g_game.currentSpeaker.c_str(), -1, &fSpeaker, PointF(0, 0), &sm);
        int tagW = (int)sm.Width + 36;
        if (tagW < 110) tagW = 110;
        int tagX = boxX + 24;
        int tagY = boxY - 20;
        int tagH = 34;

        Color accent = getSpeakerAccent(g_game.currentSpeaker);
        fillRoundRect(g, tagX, tagY, tagW, tagH, 7, Color(248, 22, 20, 28));
        drawRoundRectBorder(g, tagX, tagY, tagW, tagH, 7, accent, 1.8f);

        // 좌측 작은 액센트 바
        fillRoundRect(g, tagX + 8, tagY + 8, 4, tagH - 16, 2, accent);

        StringFormat sf;
        sf.SetAlignment(StringAlignmentCenter);
        sf.SetLineAlignment(StringAlignmentCenter);
        { SolidBrush _sb(Color(255, 250, 244, 232)); g.DrawString(g_game.currentSpeaker.c_str(), -1, &fSpeaker, RectF((REAL)(tagX + 6), (REAL)tagY, (REAL)(tagW - 6), (REAL)tagH), &sf, &_sb); }
    }

    // 본문 텍스트 (드롭 섀도우 포함)
    int textTop = isNarration ? (boxY + 24) : (boxY + 28);
    int textH = boxH - 52;
    Gdiplus::Font fBody(L"맑은 고딕", 19, isNarration ? FontStyleItalic : FontStyleRegular, UnitPixel);
    RectF rShadow((REAL)(boxX + 31), (REAL)(textTop + 1), (REAL)(boxW - 60), (REAL)textH);
    RectF rText((REAL)(boxX + 30), (REAL)textTop, (REAL)(boxW - 60), (REAL)textH);

    StringFormat sfBody;
    sfBody.SetLineAlignment(StringAlignmentNear);
    sfBody.SetTrimming(StringTrimmingWord);

    Color textClr = isNarration ? Color(242, 228, 220, 204) : Color(255, 248, 244, 235);
    { SolidBrush _sb(Color(150, 0, 0, 0)); g.DrawString(displayText.c_str(), -1, &fBody, rShadow, &sfBody, &_sb); }
    { SolidBrush _sb(textClr); g.DrawString(displayText.c_str(), -1, &fBody, rText, &sfBody, &_sb); }

    // 다음 대사 인디케이터
    if (showFooterHint && !typing) {
        Gdiplus::Font fHint(L"맑은 고딕", 11, FontStyleRegular, UnitPixel);
        { SolidBrush _sb(Color(180, 210, 192, 145)); g.DrawString(L"Space / 클릭", -1, &fHint, PointF((REAL)(boxX + boxW - 118), (REAL)(boxY + boxH - 28)), &_sb); }

        float bob = sinf((float)g_game.animTick * 0.14f) * 3.0f;
        int ax = boxX + boxW - 32;
        int ay = boxY + boxH - 24 + (int)bob;
        Point pts[3] = { Point(ax - 7, ay - 3), Point(ax + 7, ay - 3), Point(ax, ay + 6) };
        SolidBrush ab(Color(240, 240, 210, 110));
        g.FillPolygon(&ab, pts, 3);
    }
}

void renderChoicePanel(Graphics& g) {
    auto choices = buildCurrentChoices();
    if (choices.empty()) return;

    Gdiplus::Font fKey(L"Georgia", 13, FontStyleBold, UnitPixel);
    Gdiplus::Font fLabel(L"맑은 고딕", 15, FontStyleBold, UnitPixel);
    Gdiplus::Font fBadge(L"맑은 고딕", 11, FontStyleBold, UnitPixel);

    StringFormat sfC;
    sfC.SetAlignment(StringAlignmentCenter);
    sfC.SetLineAlignment(StringAlignmentCenter);
    StringFormat sfL;
    sfL.SetAlignment(StringAlignmentNear);
    sfL.SetLineAlignment(StringAlignmentCenter);

    int total = (int)choices.size();
    for (int i = 0; i < total; ++i) {
        const auto& c = choices[i];
        UiRect r = getChoiceRect(i, total);
        bool hov = (g_hoverId == 200 + i);

        Color bg = c.highlight ? Color(235, 62, 42, 22) : (c.locked ? Color(185, 22, 20, 26) : Color(225, 20, 19, 27));
        if (hov && !c.locked) bg = c.highlight ? Color(248, 96, 66, 32) : Color(240, 48, 40, 54);
        Color bdr = c.highlight ? Color(245, 240, 200, 95) : (hov && !c.locked ? Color(255, 238, 206, 112) : (c.locked ? Color(90, 110, 102, 100) : Color(165, 195, 162, 70)));

        fillRoundRect(g, r.x + 2, r.y + 3, r.w, r.h, 8, Color(95, 0, 0, 0));
        fillRoundRect(g, r.x, r.y, r.w, r.h, 8, bg);
        drawRoundRectBorder(g, r.x, r.y, r.w, r.h, 8, bdr, (hov || c.highlight) ? 1.6f : 1.0f);

        // 키 배지
        fillRoundRect(g, r.x + 10, r.y + 9, 32, r.h - 18, 5, c.locked ? Color(140, 40, 36, 44) : Color(200, 48, 38, 26));
        drawRoundRectBorder(g, r.x + 10, r.y + 9, 32, r.h - 18, 5, c.locked ? Color(90, 110, 105, 100) : Color(180, 212, 175, 65), 1.0f);
        { SolidBrush _sb(c.locked ? Color(145, 165, 158, 150) : Color(255, 245, 218, 128)); g.DrawString(c.key.c_str(), -1, &fKey, RectF((REAL)(r.x + 10), (REAL)(r.y + 9), 32, (REAL)(r.h - 18)), &sfC, &_sb); }

        // 질문 텍스트
        Color txt = c.locked ? Color(165, 165, 158, 150) : (hov ? Color(255, 255, 252, 240) : Color(245, 240, 232, 218));
        { SolidBrush _sb(txt); g.DrawString(c.label.c_str(), -1, &fLabel, RectF((REAL)(r.x + 54), (REAL)r.y, (REAL)(r.w - 130), (REAL)r.h), &sfL, &_sb); }

        // 우측 상태 배지
        if (!c.badge.empty()) {
            int bw = 54, bh = 22;
            int bx = r.x + r.w - bw - 12;
            int by = r.y + (r.h - bh) / 2;
            fillRoundRect(g, bx, by, bw, bh, 5, Color(160, 16, 15, 20));
            drawRoundRectBorder(g, bx, by, bw, bh, 5, c.badgeColor, 1.0f);
            { SolidBrush _sb(c.badgeColor); g.DrawString(c.badge.c_str(), -1, &fBadge, RectF((REAL)bx, (REAL)by, (REAL)bw, (REAL)bh), &sfC, &_sb); }
        }
    }
}

void renderDeductionUi(Graphics& g) {
    // 상단 스텝 진행 바
    int stripW = 680, stripH = 38;
    int stripX = (VIEW_W - stripW) / 2;
    int stripY = 62;
    fillRoundRect(g, stripX, stripY, stripW, stripH, 8, Color(215, 16, 15, 22));
    drawRoundRectBorder(g, stripX, stripY, stripW, stripH, 8, Color(170, 200, 165, 65), 1.0f);

    const wchar_t* stepNames[3] = { L"① 범행 현장의 모습", L"② 빅토리아의 서재 방문", L"③ 도난당한 손도끼" };
    Gdiplus::Font fStep(L"맑은 고딕", 12, FontStyleBold, UnitPixel);
    StringFormat sfC;
    sfC.SetAlignment(StringAlignmentCenter);
    sfC.SetLineAlignment(StringAlignmentCenter);

    for (int i = 0; i < 3; ++i) {
        int sw = 166;
        int sx = stripX + 12 + i * (sw + 6);
        bool done = g_game.deductionCleared[i];
        bool cur = (g_game.deductionStep == i);
        Color sc = done ? Color(255, 108, 212, 152) : (cur ? Color(255, 245, 215, 110) : Color(155, 165, 158, 148));
        if (cur) fillRoundRect(g, sx, stripY + 5, sw, stripH - 10, 5, Color(175, 58, 42, 24));
        { SolidBrush _sb(sc); g.DrawString(stepNames[i], -1, &fStep, RectF((REAL)sx, (REAL)stripY, (REAL)sw, (REAL)stripH), &sfC, &_sb); }
    }

    // 엔진 상태 배지
    bool aiOn = isOllamaAvailable();
    std::wstring engLabel = aiOn ? L"Ollama AI" : L"내장 논리 엔진";
    Color engClr = aiOn ? Color(255, 118, 220, 168) : Color(255, 215, 185, 115);
    int ex = stripX + stripW - 142;
    fillRoundRect(g, ex, stripY + 6, 130, stripH - 12, 5, Color(185, 22, 26, 26));
    drawRoundRectBorder(g, ex, stripY + 6, 130, stripH - 12, 5, engClr, 1.0f);
    Gdiplus::Font fEng(L"맑은 고딕", 11, FontStyleBold, UnitPixel);
    { SolidBrush _sb(engClr); g.DrawString(engLabel.c_str(), -1, &fEng, RectF((REAL)ex, (REAL)stripY, 130, (REAL)stripH), &sfC, &_sb); }

    // 대화창 (루시엔 질문 / 피드백)
    renderDialogueBox(g, 44, 434, VIEW_W - 88, 166, false);

    // 하단 추리 입력 바
    int barX = 44, barY = 612, barW = VIEW_W - 88, barH = 82;
    fillRoundRect(g, barX, barY, barW, barH, 9, Color(236, 14, 14, 20));
    drawRoundRectBorder(g, barX, barY, barW, barH, 9, Color(200, 200, 165, 65), 1.4f);

    if (g_game.isDeductionEvaluating) {
        int dots = (g_game.deductionThinkTick / 18) % 4;
        std::wstring msg = L"루시엔이 추리를 검토하고 있습니다" + std::wstring(dots, L'.');
        Gdiplus::Font fEval(L"맑은 고딕", 16, FontStyleBold, UnitPixel);
        { SolidBrush _sb(Color(255, 245, 215, 110)); g.DrawString(msg.c_str(), -1, &fEval, RectF((REAL)barX, (REAL)barY, (REAL)barW, (REAL)barH), &sfC, &_sb); }
    } else {
        // 입력창 배경 프레임 (Win32 Edit가 놓이는 위치: x=62, y=634, w=826, h=38)
        Gdiplus::Font fLbl(L"맑은 고딕", 11, FontStyleBold, UnitPixel);
        { SolidBrush _sb(Color(200, 212, 185, 115)); g.DrawString(L"추리 가설 입력 (Enter로 제출)", -1, &fLbl, PointF((REAL)(barX + 18), (REAL)(barY + 6)), &_sb); }
        fillRoundRect(g, 58, 636, 836, 44, 6, Color(255, 22, 24, 34));
        drawRoundRectBorder(g, 58, 636, 836, 44, 6, Color(195, 180, 152, 72), 1.2f);

        Gdiplus::Font fBtn(L"맑은 고딕", 14, FontStyleBold, UnitPixel);
        UiRect btnSubmit = { 908, 634, 148, 46 };
        UiRect btnHint   = { 1064, 634, 82, 46 };
        UiRect btnNote   = { 1154, 634, 64, 46 };
        drawPillButton(g, btnSubmit, L"제출 (Enter)", g_hoverId == 200, Color(235, 58, 42, 24), Color(248, 92, 66, 34), Color(235, 230, 192, 85), Color(255, 255, 244, 210), fBtn);
        drawPillButton(g, btnHint,   L"힌트", g_hoverId == 201, Color(220, 32, 28, 38), Color(240, 56, 48, 66), Color(165, 185, 155, 75), Color(240, 235, 225, 205), fBtn);
        drawPillButton(g, btnNote,   L"수첩", g_hoverId == 202, Color(220, 26, 30, 38), Color(240, 48, 56, 68), Color(165, 155, 165, 185), Color(240, 220, 228, 242), fBtn);
    }
}

void renderSaveLoadModal(Graphics& g) {
    SolidBrush dim(Color(200, 6, 5, 8));
    g.FillRectangle(&dim, 0, 0, VIEW_W, VIEW_H);

    int mw = 920, mh = 560;
    int mx = (VIEW_W - mw) / 2, my = (VIEW_H - mh) / 2;
    drawModalPanel(g, mx, my, mw, mh);

    Gdiplus::Font fTab(L"맑은 고딕", 13, FontStyleBold, UnitPixel);
    bool isSave = g_game.isSaveModeInModal;
    drawPillButton(g, { mx + 24, my + 20, 150, 36 }, L"저장하기", g_hoverId == 200,
        isSave ? Color(240, 72, 46, 28) : Color(200, 28, 25, 34), Color(240, 96, 62, 36),
        isSave ? Color(255, 240, 205, 100) : Color(120, 150, 130, 75), Color(255, 248, 238, 210), fTab);
    drawPillButton(g, { mx + 184, my + 20, 150, 36 }, L"불러오기", g_hoverId == 201,
        !isSave ? Color(240, 72, 46, 28) : Color(200, 28, 25, 34), Color(240, 96, 62, 36),
        !isSave ? Color(255, 240, 205, 100) : Color(120, 150, 130, 75), Color(255, 248, 238, 210), fTab);
    drawPillButton(g, { mx + 344, my + 20, 140, 36 }, L"타이틀 화면", g_hoverId == 202,
        Color(200, 34, 26, 36), Color(235, 60, 42, 60), Color(130, 165, 140, 95), Color(240, 235, 226, 212), fTab);
    drawPillButton(g, { mx + mw - 124, my + 20, 100, 36 }, L"닫기 (Esc)", g_hoverId == 203,
        Color(210, 56, 26, 28), Color(240, 92, 38, 42), Color(175, 210, 105, 105), Color(255, 248, 232, 232), fTab);

    Gdiplus::Font fNum(L"Georgia", 15, FontStyleBold, UnitPixel);
    Gdiplus::Font fLoc(L"맑은 고딕", 14, FontStyleBold, UnitPixel);
    Gdiplus::Font fMeta(L"맑은 고딕", 12, FontStyleRegular, UnitPixel);
    StringFormat sfC;
    sfC.SetAlignment(StringAlignmentCenter);
    sfC.SetLineAlignment(StringAlignmentCenter);

    for (int i = 0; i < 3; ++i) {
        const auto& s = g_game.saveSlots[i];
        int sx = mx + 24, sy = my + 78 + i * 144, sw = mw - 48, sh = 128;
        bool hov = (g_hoverId == 210 + i);
        bool enabled = isSave || s.exists;

        fillRoundRect(g, sx, sy, sw, sh, 9, hov && enabled ? Color(240, 42, 34, 38) : Color(220, 26, 22, 30));
        drawRoundRectBorder(g, sx, sy, sw, sh, 9, s.exists ? Color(195, 200, 165, 65) : Color(100, 120, 110, 100), hov && enabled ? 1.5f : 1.0f);

        fillRoundRect(g, sx + 16, sy + 18, 92, 30, 6, s.exists ? Color(220, 62, 40, 28) : Color(160, 38, 34, 42));
        { SolidBrush _sb(Color(255, 242, 212, 120)); g.DrawString((L"SLOT " + std::to_wstring(i + 1)).c_str(), -1, &fNum, RectF((REAL)(sx + 16), (REAL)(sy + 18), 92, 30), &sfC, &_sb); }

        if (s.exists) {
            { SolidBrush _sb(Color(210, 195, 182, 162)); g.DrawString(s.timestamp.c_str(), -1, &fMeta, PointF((REAL)(sx + 122), (REAL)(sy + 24)), &_sb); }
            { SolidBrush _sb(Color(255, 244, 216, 130)); g.DrawString(s.locationName.c_str(), -1, &fLoc, PointF((REAL)(sx + 18), (REAL)(sy + 58)), &_sb); }
            std::wstring prev = s.previewText;
            if (prev.size() > 54) prev = prev.substr(0, 51) + L"...";
            { SolidBrush _sb(Color(225, 222, 214, 202)); g.DrawString(prev.c_str(), -1, &fMeta, PointF((REAL)(sx + 18), (REAL)(sy + 86)), &_sb); }
        } else {
            { SolidBrush _sb(Color(175, 155, 146, 138)); g.DrawString(L"비어 있는 슬롯", -1, &fLoc, PointF((REAL)(sx + 122), (REAL)(sy + 22)), &_sb); }
            { SolidBrush _sb(Color(150, 145, 138, 130)); g.DrawString(L"현재 진행 상황을 이곳에 저장할 수 있습니다.", -1, &fMeta, PointF((REAL)(sx + 18), (REAL)(sy + 68)), &_sb); }
        }

        UiRect act = { sx + sw - 156, sy + 42, 136, 44 };
        drawPillButton(g, act, isSave ? L"저장" : L"불러오기", hov && enabled,
            enabled ? (isSave ? Color(230, 62, 42, 24) : Color(230, 44, 52, 74)) : Color(150, 34, 30, 36),
            isSave ? Color(245, 96, 66, 34) : Color(245, 64, 78, 112),
            enabled ? Color(220, 225, 190, 90) : Color(80, 100, 95, 92),
            enabled ? Color(255, 250, 242, 222) : Color(130, 140, 135, 130), fTab);
    }

    Gdiplus::Font fFoot(L"맑은 고딕", 12, FontStyleRegular, UnitPixel);
    { SolidBrush _sb(Color(185, 195, 180, 155)); g.DrawString(L"숫자키 1~3으로 즉시 저장/불러오기 · Esc로 닫기", -1, &fFoot, RectF((REAL)mx, (REAL)(my + mh - 42), (REAL)mw, 30), &sfC, &_sb); }
}

void renderCourtRecordModal(Graphics& g) {
    SolidBrush dim(Color(200, 6, 5, 8));
    g.FillRectangle(&dim, 0, 0, VIEW_W, VIEW_H);

    int mw = 960, mh = 580;
    int mx = (VIEW_W - mw) / 2, my = (VIEW_H - mh) / 2;
    drawModalPanel(g, mx, my, mw, mh);

    Gdiplus::Font fTab(L"맑은 고딕", 13, FontStyleBold, UnitPixel);
    bool isProf = (g_game.currentRecordTab == TAB_PROFILES);
    std::wstring tProf = L"인물 (" + std::to_wstring(g_game.countUnlockedProfiles()) + L"/" + std::to_wstring((int)g_game.profiles.size()) + L")";
    std::wstring tEv   = L"단서·메모 (" + std::to_wstring(g_game.countUnlockedEvidences()) + L"/" + std::to_wstring((int)g_game.evidences.size()) + L")";

    drawPillButton(g, { mx + 24, my + 20, 180, 36 }, tProf.c_str(), g_hoverId == 200,
        isProf ? Color(240, 72, 46, 28) : Color(200, 28, 25, 34), Color(240, 96, 62, 36),
        isProf ? Color(255, 240, 205, 100) : Color(120, 150, 130, 75), Color(255, 248, 238, 210), fTab);
    drawPillButton(g, { mx + 214, my + 20, 190, 36 }, tEv.c_str(), g_hoverId == 201,
        !isProf ? Color(240, 72, 46, 28) : Color(200, 28, 25, 34), Color(240, 96, 62, 36),
        !isProf ? Color(255, 240, 205, 100) : Color(120, 150, 130, 75), Color(255, 248, 238, 210), fTab);
    drawPillButton(g, { mx + mw - 124, my + 20, 100, 36 }, L"닫기 (Esc)", g_hoverId == 202,
        Color(210, 56, 26, 28), Color(240, 92, 38, 42), Color(175, 210, 105, 105), Color(255, 248, 232, 232), fTab);

    int listX = mx + 24, listY = my + 74, listW = 390, listH = mh - 124;
    fillRoundRect(g, listX, listY, listW, listH, 8, Color(220, 12, 11, 16));
    drawRoundRectBorder(g, listX, listY, listW, listH, 8, Color(145, 175, 145, 65), 1.0f);

    int itemCount = isProf ? (int)g_game.profiles.size() : (int)g_game.evidences.size();
    int rowH = 48, visibleRows = (listH - 16) / rowH;
    int maxScroll = (itemCount > visibleRows) ? (itemCount - visibleRows) : 0;
    if (g_game.recordScrollOffset > maxScroll) g_game.recordScrollOffset = maxScroll;
    if (g_game.recordScrollOffset < 0) g_game.recordScrollOffset = 0;

    Gdiplus::Font fItem(L"맑은 고딕", 13, FontStyleBold, UnitPixel);
    Gdiplus::Font fSub(L"맑은 고딕", 11, FontStyleRegular, UnitPixel);

    for (int v = 0; v < visibleRows; ++v) {
        int idx = v + g_game.recordScrollOffset;
        if (idx >= itemCount) break;
        int ry = listY + 8 + v * rowH;
        bool sel = (idx == g_game.selectedRecordIndex);
        bool hov = (g_hoverId == 300 + v);
        bool unl = isProf ? g_game.profiles[idx].unlocked : g_game.evidences[idx].unlocked;

        fillRoundRect(g, listX + 8, ry, listW - 24, rowH - 6, 6,
            sel ? Color(235, 62, 42, 26) : (hov ? Color(210, 38, 32, 42) : (unl ? Color(180, 24, 22, 30) : Color(130, 16, 15, 20))));
        drawRoundRectBorder(g, listX + 8, ry, listW - 24, rowH - 6, 6,
            sel ? Color(245, 240, 205, 100) : (unl ? Color(110, 155, 130, 68) : Color(60, 80, 75, 75)), sel ? 1.4f : 1.0f);

        if (unl) {
            std::wstring title = isProf ? g_game.profiles[idx].name : g_game.evidences[idx].title;
            std::wstring sub = isProf ? g_game.profiles[idx].role : g_game.evidences[idx].tag;
            { SolidBrush _sb(sel ? Color(255, 255, 248, 225) : Color(240, 234, 226, 212)); g.DrawString(title.c_str(), -1, &fItem, PointF((REAL)(listX + 18), (REAL)(ry + 5)), &_sb); }
            { SolidBrush _sb(Color(210, 205, 175, 92)); g.DrawString(sub.c_str(), -1, &fSub, PointF((REAL)(listX + 18), (REAL)(ry + 23)), &_sb); }
        } else {
            { SolidBrush _sb(Color(145, 135, 128, 122)); g.DrawString(L"???  (미확인)", -1, &fItem, PointF((REAL)(listX + 18), (REAL)(ry + 12)), &_sb); }
        }
    }

    // 스크롤바
    if (maxScroll > 0) {
        int sbX = listX + listW - 10, sbY = listY + 10, sbH = listH - 20;
        fillRoundRect(g, sbX, sbY, 4, sbH, 2, Color(90, 80, 72, 68));
        int thumbH = std::max(32, sbH * visibleRows / itemCount);
        int thumbY = sbY + (sbH - thumbH) * g_game.recordScrollOffset / maxScroll;
        fillRoundRect(g, sbX, thumbY, 4, thumbH, 2, Color(210, 212, 175, 75));
    }

    // 우측 상세 패널
    int dx = mx + 434, dy = my + 74, dw = mw - 458, dh = mh - 124;
    fillRoundRect(g, dx, dy, dw, dh, 8, Color(225, 14, 13, 19));
    drawRoundRectBorder(g, dx, dy, dw, dh, 8, Color(175, 200, 165, 65), 1.2f);

    if (g_game.selectedRecordIndex >= 0 && g_game.selectedRecordIndex < itemCount) {
        bool unl = isProf ? g_game.profiles[g_game.selectedRecordIndex].unlocked : g_game.evidences[g_game.selectedRecordIndex].unlocked;
        if (unl) {
            std::wstring title = isProf ? g_game.profiles[g_game.selectedRecordIndex].name : g_game.evidences[g_game.selectedRecordIndex].title;
            std::wstring sub = isProf ? g_game.profiles[g_game.selectedRecordIndex].role : g_game.evidences[g_game.selectedRecordIndex].tag;
            std::wstring desc = isProf ? g_game.profiles[g_game.selectedRecordIndex].desc : g_game.evidences[g_game.selectedRecordIndex].desc;

            int textX = dx + 26;
            if (isProf) {
                Image* port = g_game.getProfilePortrait(g_game.profiles[g_game.selectedRecordIndex].id);
                if (port) {
                    int pw = 132, ph = 176;
                    fillRoundRect(g, dx + 24, dy + 24, pw, ph, 8, Color(210, 26, 22, 32));
                    drawRoundRectBorder(g, dx + 24, dy + 24, pw, ph, 8, Color(195, 200, 165, 65), 1.2f);
                    drawSprite(g, port, dx + 28, dy + 28, pw - 8, ph - 8, false, false);
                    textX = dx + 174;
                }
            }

            Gdiplus::Font fTitle(L"맑은 고딕", 20, FontStyleBold, UnitPixel);
            Gdiplus::Font fTag(L"맑은 고딕", 13, FontStyleBold, UnitPixel);
            Gdiplus::Font fDesc(L"맑은 고딕", 16, FontStyleRegular, UnitPixel);

            { SolidBrush _sb(Color(255, 245, 218, 125)); g.DrawString(title.c_str(), -1, &fTitle, RectF((REAL)textX, (REAL)(dy + 34), (REAL)(dx + dw - textX - 24), 60), NULL, &_sb); }
            { SolidBrush _sb(Color(225, 205, 175, 92)); g.DrawString(sub.c_str(), -1, &fTag, PointF((REAL)textX, (REAL)(dy + 86)), &_sb); }

            Pen pSep(Color(115, 200, 165, 65), 1.0f);
            int sepY = isProf ? (dy + 220) : (dy + 124);
            g.DrawLine(&pSep, dx + 24, sepY, dx + dw - 24, sepY);

            { SolidBrush _sb(Color(245, 236, 228, 214)); g.DrawString(desc.c_str(), -1, &fDesc, RectF((REAL)(dx + 26), (REAL)(sepY + 20), (REAL)(dw - 52), (REAL)(dh - (sepY - dy) - 36)), NULL, &_sb); }
        } else {
            StringFormat sfC;
            sfC.SetAlignment(StringAlignmentCenter);
            sfC.SetLineAlignment(StringAlignmentCenter);
            Gdiplus::Font fLock(L"맑은 고딕", 15, FontStyleBold, UnitPixel);
            { SolidBrush _sb(Color(165, 155, 146, 138)); g.DrawString(L"아직 확보되지 않은 항목입니다.\n저택을 조사하여 단서를 수집하세요.", -1, &fLock, RectF((REAL)dx, (REAL)dy, (REAL)dw, (REAL)dh), &sfC, &_sb); }
        }
    }

    StringFormat sfC;
    sfC.SetAlignment(StringAlignmentCenter);
    sfC.SetLineAlignment(StringAlignmentCenter);
    Gdiplus::Font fFoot(L"맑은 고딕", 12, FontStyleRegular, UnitPixel);
    { SolidBrush _sb(Color(185, 195, 180, 155)); g.DrawString(L"↑/↓ 또는 마우스 휠로 스크롤 · 1/2 탭 전환 · Esc로 닫기", -1, &fFoot, RectF((REAL)mx, (REAL)(my + mh - 40), (REAL)mw, 28), &sfC, &_sb); }
}

void renderManorNavModal(Graphics& g) {
    SolidBrush dim(Color(205, 6, 5, 8));
    g.FillRectangle(&dim, 0, 0, VIEW_W, VIEW_H);

    int mw = 920, mh = 590;
    int mx = (VIEW_W - mw) / 2, my = (VIEW_H - mh) / 2;
    drawModalPanel(g, mx, my, mw, mh);

    Gdiplus::Font fTitle(L"맑은 고딕", 20, FontStyleBold, UnitPixel);
    Gdiplus::Font fSub(L"맑은 고딕", 12, FontStyleRegular, UnitPixel);
    Gdiplus::Font fTab(L"맑은 고딕", 13, FontStyleBold, UnitPixel);
    { SolidBrush _sb(Color(255, 244, 216, 125)); g.DrawString(L"서비톤 백작 저택 이동", -1, &fTitle, PointF((REAL)(mx + 26), (REAL)(my + 18)), &_sb); }
    { SolidBrush _sb(Color(200, 200, 182, 150)); g.DrawString(L"이동할 장소를 선택하세요 (숫자키 1~5 또는 클릭)", -1, &fSub, PointF((REAL)(mx + 28), (REAL)(my + 48)), &_sb); }
    drawPillButton(g, { mx + mw - 124, my + 20, 100, 36 }, L"닫기 (Esc)", g_hoverId == 205,
        Color(210, 56, 26, 28), Color(240, 92, 38, 42), Color(175, 210, 105, 105), Color(255, 248, 232, 232), fTab);

    struct LocCard {
        const wchar_t* key;
        const wchar_t* name;
        const wchar_t* desc;
        std::wstring status;
        Color statusColor;
        bool isCurrent;
        bool locked;
    };

    bool recAll = g_game.topicDoneReception[0] && g_game.topicDoneReception[1] && g_game.topicDoneReception[2] && g_game.topicDoneReception[3] && g_game.topicDoneReception[4];
    bool srvAll = g_game.topicDoneServants[0] && g_game.topicDoneServants[1] && g_game.topicDoneServants[2] && g_game.topicDoneServants[3];
    bool stdAll = g_game.studyExamined[0] && g_game.studyExamined[1] && g_game.studyExamined[2] && g_game.studyExamined[3];

    LocCard cards[5] = {
        { L"1", L"응접실", L"루시엔이 사건 파일과 용의자들의 관계를 검토 중인 곳",
            (g_game.currentLocation == LOC_RECEPTION) ? L"현재 위치" : (recAll ? L"탐문 완료" : L"조사 가능"),
            (g_game.currentLocation == LOC_RECEPTION) ? Color(255, 245, 215, 110) : (recAll ? Color(255, 98, 205, 145) : Color(255, 180, 205, 235)),
            g_game.currentLocation == LOC_RECEPTION, false },
        { L"2", L"아서 각하의 서재", L"초상화, 마스킹 테이프, 출입문, 창문 등 현장 단서 조사",
            (g_game.currentLocation == LOC_STUDY) ? L"현재 위치" : (stdAll ? L"조사 완료" : L"조사 가능"),
            (g_game.currentLocation == LOC_STUDY) ? Color(255, 245, 215, 110) : (stdAll ? Color(255, 98, 205, 145) : Color(255, 180, 205, 235)),
            g_game.currentLocation == LOC_STUDY, false },
        { L"3", L"정원", L"조각상 뒤에서 울고 있는 빅토리아 양을 만날 수 있는 곳",
            g_game.visitedGarden ? L"방문 완료" : L"신규 이벤트",
            g_game.visitedGarden ? Color(255, 98, 205, 145) : Color(255, 245, 200, 90),
            false, false },
        { L"4", L"하인들의 침소", L"하녀장 발레리아에게 사건 당시 상황과 증언을 듣는 곳",
            (g_game.currentLocation == LOC_SERVANTS) ? L"현재 위치" : (srvAll ? L"탐문 완료" : (g_game.visitedServants ? L"조사 가능" : L"신규 인물")),
            (g_game.currentLocation == LOC_SERVANTS) ? Color(255, 245, 215, 110) : (srvAll ? Color(255, 98, 205, 145) : Color(255, 245, 200, 90)),
            g_game.currentLocation == LOC_SERVANTS, false },
        { L"5", L"오후 5시 AI 추리 세션", L"수집한 단서를 바탕으로 루시엔과 3가지 핵심 모순을 추리",
            g_game.discussedChamberlain ? L"추리 가능" : L"잠김",
            g_game.discussedChamberlain ? Color(255, 255, 218, 108) : Color(255, 155, 145, 138),
            false, !g_game.discussedChamberlain }
    };

    Gdiplus::Font fKey(L"Georgia", 16, FontStyleBold, UnitPixel);
    Gdiplus::Font fName(L"맑은 고딕", 16, FontStyleBold, UnitPixel);
    Gdiplus::Font fDesc(L"맑은 고딕", 13, FontStyleRegular, UnitPixel);
    Gdiplus::Font fBadge(L"맑은 고딕", 11, FontStyleBold, UnitPixel);
    StringFormat sfC;
    sfC.SetAlignment(StringAlignmentCenter);
    sfC.SetLineAlignment(StringAlignmentCenter);

    for (int i = 0; i < 5; ++i) {
        int cx = mx + 26, cy = my + 80 + i * 94, cw = mw - 52, ch = 82;
        bool hov = (g_hoverId == 200 + i);
        Color bg = cards[i].isCurrent ? Color(235, 52, 38, 24) : (hov && !cards[i].locked ? Color(235, 44, 34, 42) : (cards[i].locked ? Color(175, 20, 18, 24) : Color(215, 26, 22, 30)));
        Color bdr = cards[i].isCurrent ? Color(245, 240, 205, 100) : (hov && !cards[i].locked ? Color(245, 232, 198, 102) : (cards[i].locked ? Color(80, 105, 98, 95) : Color(150, 180, 148, 68)));

        fillRoundRect(g, cx, cy, cw, ch, 9, bg);
        drawRoundRectBorder(g, cx, cy, cw, ch, 9, bdr, (cards[i].isCurrent || hov) ? 1.5f : 1.0f);

        fillRoundRect(g, cx + 14, cy + 16, 46, 50, 6, cards[i].locked ? Color(130, 38, 34, 42) : Color(215, 52, 38, 26));
        drawRoundRectBorder(g, cx + 14, cy + 16, 46, 50, 6, cards[i].locked ? Color(80, 110, 102, 100) : Color(190, 212, 175, 65), 1.0f);
        { SolidBrush _sb(cards[i].locked ? Color(140, 155, 148, 142) : Color(255, 248, 222, 130)); g.DrawString(cards[i].key, -1, &fKey, RectF((REAL)(cx + 14), (REAL)(cy + 16), 46, 50), &sfC, &_sb); }

        // 이름 측정 후 상태 배지를 겹치지 않게 배치
        RectF nm;
        g.MeasureString(cards[i].name, -1, &fName, PointF(0, 0), &nm);
        { SolidBrush _sb(cards[i].locked ? Color(165, 162, 156, 150) : Color(255, 248, 242, 228)); g.DrawString(cards[i].name, -1, &fName, PointF((REAL)(cx + 76), (REAL)(cy + 16)), &_sb); }

        int bx = cx + 76 + (int)nm.Width + 14;
        int bw = 86, bh = 22;
        fillRoundRect(g, bx, cy + 18, bw, bh, 5, Color(165, 18, 16, 22));
        drawRoundRectBorder(g, bx, cy + 18, bw, bh, 5, cards[i].statusColor, 1.0f);
        { SolidBrush _sb(cards[i].statusColor); g.DrawString(cards[i].status.c_str(), -1, &fBadge, RectF((REAL)bx, (REAL)(cy + 18), (REAL)bw, (REAL)bh), &sfC, &_sb); }

        { SolidBrush _sb(cards[i].locked ? Color(145, 145, 138, 134) : Color(215, 212, 204, 192)); g.DrawString(cards[i].desc, -1, &fDesc, PointF((REAL)(cx + 76), (REAL)(cy + 48)), &_sb); }

        std::wstring actTxt = cards[i].isCurrent ? L"머무름" : (cards[i].locked ? L"조사 필요" : L"이동 →");
        drawPillButton(g, { cx + cw - 134, cy + 20, 114, 42 }, actTxt.c_str(), hov && !cards[i].locked,
            cards[i].locked ? Color(140, 32, 28, 34) : Color(220, 48, 34, 24),
            Color(245, 84, 58, 32), bdr,
            cards[i].locked ? Color(140, 155, 148, 142) : Color(255, 248, 232, 190), fTab);
    }
}

void renderBacklogModal(Graphics& g) {
    SolidBrush dim(Color(205, 6, 5, 8));
    g.FillRectangle(&dim, 0, 0, VIEW_W, VIEW_H);

    int mw = 920, mh = 580;
    int mx = (VIEW_W - mw) / 2, my = (VIEW_H - mh) / 2;
    drawModalPanel(g, mx, my, mw, mh);

    Gdiplus::Font fTitle(L"맑은 고딕", 18, FontStyleBold, UnitPixel);
    Gdiplus::Font fTab(L"맑은 고딕", 13, FontStyleBold, UnitPixel);
    { SolidBrush _sb(Color(255, 244, 216, 125)); g.DrawString(L"대화 기록", -1, &fTitle, PointF((REAL)(mx + 26), (REAL)(my + 22)), &_sb); }
    drawPillButton(g, { mx + mw - 124, my + 20, 100, 36 }, L"닫기 (Esc)", g_hoverId == 200,
        Color(210, 56, 26, 28), Color(240, 92, 38, 42), Color(175, 210, 105, 105), Color(255, 248, 232, 232), fTab);

    int lx = mx + 26, ly = my + 72, lw = mw - 52, lh = mh - 118;
    fillRoundRect(g, lx, ly, lw, lh, 8, Color(215, 12, 11, 16));
    drawRoundRectBorder(g, lx, ly, lw, lh, 8, Color(145, 175, 145, 65), 1.0f);

    Gdiplus::Font fSp(L"맑은 고딕", 13, FontStyleBold, UnitPixel);
    Gdiplus::Font fTx(L"맑은 고딕", 14, FontStyleRegular, UnitPixel);

    int total = (int)g_game.dialogueHistory.size();
    if (total == 0) {
        StringFormat sfC;
        sfC.SetAlignment(StringAlignmentCenter);
        sfC.SetLineAlignment(StringAlignmentCenter);
        { SolidBrush _sb(Color(165, 165, 158, 150)); g.DrawString(L"아직 대화 기록이 없습니다.", -1, &fTx, RectF((REAL)lx, (REAL)ly, (REAL)lw, (REAL)lh), &sfC, &_sb); }
        return;
    }

    int rowH = 68, visible = (lh - 16) / rowH;
    int maxScroll = (total > visible) ? (total - visible) : 0;
    if (g_game.backlogScrollOffset > maxScroll) g_game.backlogScrollOffset = maxScroll;
    if (g_game.backlogScrollOffset < 0) g_game.backlogScrollOffset = 0;

    int startIdx = total - visible - g_game.backlogScrollOffset;
    if (startIdx < 0) startIdx = 0;

    for (int v = 0; v < visible; ++v) {
        int idx = startIdx + v;
        if (idx >= total) break;
        const auto& entry = g_game.dialogueHistory[idx];
        int ry = ly + 10 + v * rowH;

        Color accent = getSpeakerAccent(entry.first);
        { SolidBrush _sb(accent); g.DrawString(entry.first.c_str(), -1, &fSp, PointF((REAL)(lx + 18), (REAL)ry), &_sb); }
        { SolidBrush _sb(Color(240, 232, 224, 212)); g.DrawString(entry.second.c_str(), -1, &fTx, RectF((REAL)(lx + 130), (REAL)ry, (REAL)(lw - 156), (REAL)(rowH - 12)), NULL, &_sb); }
        Pen pSep(Color(45, 200, 175, 105), 1.0f);
        g.DrawLine(&pSep, lx + 16, ry + rowH - 8, lx + lw - 16, ry + rowH - 8);
    }

    StringFormat sfC;
    sfC.SetAlignment(StringAlignmentCenter);
    sfC.SetLineAlignment(StringAlignmentCenter);
    Gdiplus::Font fFoot(L"맑은 고딕", 12, FontStyleRegular, UnitPixel);
    { SolidBrush _sb(Color(185, 195, 180, 155)); g.DrawString(L"마우스 휠 또는 ↑/↓로 이전 대화 보기 · L / Esc로 닫기", -1, &fFoot, RectF((REAL)mx, (REAL)(my + mh - 40), (REAL)mw, 28), &sfC, &_sb); }
}

void renderDay1CompleteScreen(Graphics& g) {
    drawImageCover(g, g_game.imgBgMansionGate.get(), 0, 0, VIEW_W, VIEW_H, 1.0f);
    SolidBrush dim(Color(190, 10, 10, 15));
    g.FillRectangle(&dim, 0, 0, VIEW_W, VIEW_H);

    int cw = 640, ch = 360;
    int cx = (VIEW_W - cw) / 2, cy = (VIEW_H - ch) / 2;
    drawModalPanel(g, cx, cy, cw, ch);

    StringFormat sfC;
    sfC.SetAlignment(StringAlignmentCenter);
    sfC.SetLineAlignment(StringAlignmentCenter);
    Gdiplus::Font fSub(L"Georgia", 13, FontStyleBold, UnitPixel);
    Gdiplus::Font fTitle(L"맑은 고딕", 28, FontStyleBold, UnitPixel);
    Gdiplus::Font fStat(L"맑은 고딕", 16, FontStyleRegular, UnitPixel);
    Gdiplus::Font fBtn(L"맑은 고딕", 14, FontStyleBold, UnitPixel);

    { SolidBrush _sb(Color(235, 212, 175, 75)); g.DrawString(L"DAY 1 COMPLETE", -1, &fSub, RectF((REAL)cx, (REAL)(cy + 36), (REAL)cw, 24), &sfC, &_sb); }
    { SolidBrush _sb(Color(255, 248, 242, 228)); g.DrawString(L"1일차 수사 종료", -1, &fTitle, RectF((REAL)cx, (REAL)(cy + 68), (REAL)cw, 44), &sfC, &_sb); }

    std::wstring stats = L"등록 인물  " + std::to_wstring(g_game.countUnlockedProfiles()) + L" / " + std::to_wstring((int)g_game.profiles.size()) +
                         L"     ·     확보 단서  " + std::to_wstring(g_game.countUnlockedEvidences()) + L" / " + std::to_wstring((int)g_game.evidences.size());
    { SolidBrush _sb(Color(230, 225, 200, 130)); g.DrawString(stats.c_str(), -1, &fStat, RectF((REAL)cx, (REAL)(cy + 132), (REAL)cw, 32), &sfC, &_sb); }

    Pen sep(Color(115, 200, 165, 65), 1.0f);
    g.DrawLine(&sep, cx + 80, cy + 184, cx + cw - 80, cy + 184);

    const wchar_t* labels[4] = { L"타이틀 화면", L"수사 수첩 보기", L"클리어 기록 저장", L"게임 종료" };
    for (int i = 0; i < 4; ++i) {
        int bx = cx + 56 + (i % 2) * 272;
        int by = cy + 210 + (i / 2) * 60;
        drawPillButton(g, { bx, by, 256, 46 }, labels[i], g_hoverId == 200 + i,
            i == 0 ? Color(235, 58, 42, 24) : Color(220, 28, 25, 34),
            i == 0 ? Color(248, 92, 66, 34) : Color(240, 50, 42, 58),
            i == 0 ? Color(235, 232, 196, 88) : Color(155, 185, 155, 75),
            Color(255, 248, 240, 224), fBtn);
    }
}

void renderToast(Graphics& g) {
    if (!g_game.notice.active) return;
    int tw = 440, th = 56;
    int tx = (VIEW_W - tw) / 2, ty = 60;
    float alphaFactor = 1.0f;
    if (g_game.notice.timer < 25) alphaFactor = (float)g_game.notice.timer / 25.0f;
    BYTE a = (BYTE)(242 * alphaFactor);
    BYTE ab = (BYTE)(235 * alphaFactor);

    fillRoundRect(g, tx, ty, tw, th, 8, Color(a, 18, 16, 22));
    drawRoundRectBorder(g, tx, ty, tw, th, 8, Color(ab, 225, 190, 82), 1.4f);

    Gdiplus::Font fT(L"맑은 고딕", 12, FontStyleBold, UnitPixel);
    Gdiplus::Font fN(L"맑은 고딕", 14, FontStyleBold, UnitPixel);
    StringFormat sfC;
    sfC.SetAlignment(StringAlignmentCenter);
    sfC.SetLineAlignment(StringAlignmentCenter);
    { SolidBrush _sb(Color(a, 240, 208, 105)); g.DrawString(g_game.notice.title.c_str(), -1, &fT, RectF((REAL)tx, (REAL)(ty + 6), (REAL)tw, 20), &sfC, &_sb); }
    { SolidBrush _sb(Color(a, 250, 245, 232)); g.DrawString(g_game.notice.name.c_str(), -1, &fN, RectF((REAL)tx, (REAL)(ty + 26), (REAL)tw, 24), &sfC, &_sb); }
}

// ============================================================================
// Window Procedure
// ============================================================================
LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
    case WM_CREATE: {
        g_hMainWindow = hWnd;
        g_audio.init();
        g_audio.playBgm(L"assets/music/Before_the_City_Wakes.mp3");
        SetTimer(hWnd, 1, 16, NULL); // ~60 FPS smooth animations

        g_hwndDeductionEdit = CreateWindowExW(
            0, L"EDIT", L"",
            WS_CHILD | ES_LEFT | ES_AUTOHSCROLL,
            68, 644, 816, 28,
            hWnd, (HMENU)1001,
            ((LPCREATESTRUCT)lParam)->hInstance, NULL
        );

        HFONT hEditFont = CreateFontW(
            20, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE,
            L"맑은 고딕"
        );
        SendMessage(g_hwndDeductionEdit, WM_SETFONT, (WPARAM)hEditFont, TRUE);
        g_oldEditProc = (WNDPROC)SetWindowLongPtr(g_hwndDeductionEdit, GWLP_WNDPROC, (LONG_PTR)DeductionEditSubclassProc);
        ShowWindow(g_hwndDeductionEdit, SW_HIDE);

        warmupAiModel();
        break;
    }
    case WM_CTLCOLOREDIT: {
        if ((HWND)lParam == g_hwndDeductionEdit) {
            HDC hdcEdit = (HDC)wParam;
            SetTextColor(hdcEdit, RGB(248, 244, 235));
            SetBkColor(hdcEdit, RGB(22, 24, 34));
            static HBRUSH hBrush = CreateSolidBrush(RGB(22, 24, 34));
            return (LRESULT)hBrush;
        }
        break;
    }
    case WM_SETCURSOR: {
        if (LOWORD(lParam) == HTCLIENT) {
            SetCursor(LoadCursor(NULL, (g_hoverId != -1) ? IDC_HAND : IDC_ARROW));
            return TRUE;
        }
        break;
    }
    case WM_COMMAND: {
        if (LOWORD(wParam) == 1001 && HIWORD(wParam) == 1) {
            triggerSubmitDeduction(hWnd);
            return 0;
        }
        break;
    }
    case WM_APP_DEDUCTION_RESULT: {
        DeductionResult* res = (DeductionResult*)lParam;
        if (!res) break;
        g_game.isDeductionEvaluating = false;
        if (res->passed) {
            g_game.onDeductionPassed(res->feedback);
            if (g_hwndDeductionEdit) {
                SetWindowTextW(g_hwndDeductionEdit, L"");
                ShowWindow(g_hwndDeductionEdit, SW_HIDE);
            }
        } else {
            g_game.onDeductionFailed(res->feedback);
            g_game.updateDeductionEditVisibility();
        }
        delete res;
        InvalidateRect(hWnd, NULL, FALSE);
        break;
    }
    case WM_TIMER: {
        if (wParam != 1) break;
        bool redraw = false;
        g_game.animTick++;

        if (g_game.bgFadeAlpha < 1.0f) {
            g_game.bgFadeAlpha += 0.08f;
            if (g_game.bgFadeAlpha > 1.0f) g_game.bgFadeAlpha = 1.0f;
            redraw = true;
        }
        if (g_game.isTyping) {
            g_game.typingTick++;
            if (g_game.typingTick % 2 == 0) {
                g_game.updateTyping();
                redraw = true;
            }
        } else if (g_game.currentMode == MODE_OPENING_SCRIPT || g_game.currentMode == MODE_ACTIVE_SEQUENCE) {
            redraw = true; // ▼ 바운스 애니메이션
        }
        if (g_game.notice.active) {
            g_game.notice.timer--;
            if (g_game.notice.timer <= 0) g_game.notice.active = false;
            redraw = true;
        }
        if (g_game.isDeductionEvaluating) {
            g_game.deductionThinkTick++;
            redraw = true;
        }
        if (redraw) InvalidateRect(hWnd, NULL, FALSE);
        break;
    }
    case WM_MOUSEWHEEL: {
        int delta = GET_WHEEL_DELTA_WPARAM(wParam);
        if (g_game.currentMode == MODE_COURT_RECORD) {
            if (delta > 0) g_game.recordScrollOffset--;
            else g_game.recordScrollOffset++;
            InvalidateRect(hWnd, NULL, FALSE);
            return 0;
        } else if (g_game.currentMode == MODE_BACKLOG) {
            if (delta > 0) g_game.backlogScrollOffset++;
            else g_game.backlogScrollOffset--;
            InvalidateRect(hWnd, NULL, FALSE);
            return 0;
        }
        break;
    }
    case WM_KEYDOWN: {
        // 전역 음소거 토글 (추리 입력 중이 아닐 때)
        if ((wParam == 'V' || wParam == 'v') && g_game.currentMode != MODE_AI_DEDUCTION) {
            g_audio.toggleMute();
            InvalidateRect(hWnd, NULL, FALSE);
            return 0;
        }

        // 타이핑 중이면 즉시 완료
        if (g_game.isTyping && (wParam == VK_SPACE || wParam == VK_RETURN)) {
            g_game.finishTyping();
            InvalidateRect(hWnd, NULL, FALSE);
            return 0;
        }

        if (g_game.currentMode == MODE_TITLE_SCREEN) {
            if (wParam == '1' || wParam == VK_RETURN || wParam == VK_SPACE) g_game.restartStory();
            else if (wParam == '2' && g_game.hasAnySave()) g_game.openSaveLoadModal(false);
            else if (wParam == '3' || wParam == 'C' || wParam == 'c') g_game.openCourtRecord();
            else if (wParam == '4' || wParam == VK_ESCAPE) PostQuitMessage(0);
            InvalidateRect(hWnd, NULL, FALSE);
            return 0;
        }

        if (g_game.currentMode == MODE_DAY1_COMPLETE) {
            if (wParam == '1') {
                g_game.currentMode = MODE_TITLE_SCREEN;
                g_audio.playBgm(L"assets/music/Before_the_City_Wakes.mp3");
                g_game.notifyBgCheck();
            } else if (wParam == '2' || wParam == 'C' || wParam == 'c') {
                g_game.openCourtRecord();
            } else if (wParam == '3' || wParam == 'S' || wParam == 's') {
                g_game.openSaveLoadModal(true);
            } else if (wParam == '4') {
                PostQuitMessage(0);
            }
            InvalidateRect(hWnd, NULL, FALSE);
            return 0;
        }

        if (wParam == 'M' || wParam == 'm') {
            if (g_game.currentMode == MODE_MANOR_NAV) g_game.closeModal();
            else if (g_game.isDetectivePart()) g_game.openMoveModal();
            InvalidateRect(hWnd, NULL, FALSE);
            return 0;
        }
        if (wParam == 'L' || wParam == 'l') {
            if (g_game.currentMode == MODE_BACKLOG) g_game.closeModal();
            else g_game.openBacklog();
            InvalidateRect(hWnd, NULL, FALSE);
            return 0;
        }
        if (wParam == 'S' || wParam == 's') {
            if (g_game.currentMode == MODE_SAVE_LOAD) g_game.closeModal();
            else g_game.openSaveLoadModal(true);
            InvalidateRect(hWnd, NULL, FALSE);
            return 0;
        }
        if (wParam == 'C' || wParam == 'c' || wParam == VK_TAB) {
            if (g_game.currentMode == MODE_COURT_RECORD) g_game.closeModal();
            else g_game.openCourtRecord();
            InvalidateRect(hWnd, NULL, FALSE);
            return 0;
        }

        if (g_game.currentMode == MODE_SAVE_LOAD) {
            if (wParam >= '1' && wParam <= '3') {
                int slot = (int)(wParam - '0');
                if (g_game.isSaveModeInModal) g_game.saveToSlot(slot);
                else if (g_game.saveSlots[slot - 1].exists) g_game.loadFromSlot(slot);
            } else if (wParam == VK_ESCAPE || wParam == VK_BACK) {
                g_game.closeModal();
            }
            InvalidateRect(hWnd, NULL, FALSE);
            return 0;
        }
        if (g_game.currentMode == MODE_COURT_RECORD) {
            int itemCount = (g_game.currentRecordTab == TAB_PROFILES) ? (int)g_game.profiles.size() : (int)g_game.evidences.size();
            if (wParam == '1') { g_game.currentRecordTab = TAB_PROFILES; g_game.selectedRecordIndex = 0; g_game.recordScrollOffset = 0; }
            else if (wParam == '2') { g_game.currentRecordTab = TAB_EVIDENCE; g_game.selectedRecordIndex = 0; g_game.recordScrollOffset = 0; }
            else if (wParam == VK_UP) {
                if (g_game.selectedRecordIndex > 0) g_game.selectedRecordIndex--;
                if (g_game.selectedRecordIndex < g_game.recordScrollOffset) g_game.recordScrollOffset = g_game.selectedRecordIndex;
            } else if (wParam == VK_DOWN) {
                if (g_game.selectedRecordIndex < itemCount - 1) g_game.selectedRecordIndex++;
                if (g_game.selectedRecordIndex >= g_game.recordScrollOffset + 9) g_game.recordScrollOffset = g_game.selectedRecordIndex - 8;
            } else if (wParam == VK_ESCAPE || wParam == VK_BACK) {
                g_game.closeModal();
            }
            InvalidateRect(hWnd, NULL, FALSE);
            return 0;
        }
        if (g_game.currentMode == MODE_BACKLOG) {
            if (wParam == VK_UP) g_game.backlogScrollOffset++;
            else if (wParam == VK_DOWN) g_game.backlogScrollOffset--;
            else if (wParam == VK_ESCAPE || wParam == VK_BACK) g_game.closeModal();
            InvalidateRect(hWnd, NULL, FALSE);
            return 0;
        }
        if (g_game.currentMode == MODE_MANOR_NAV) {
            if (wParam >= '1' && wParam <= '5') g_game.moveToLocation((int)(wParam - '1'));
            else if (wParam == VK_ESCAPE || wParam == VK_BACK) g_game.closeModal();
            InvalidateRect(hWnd, NULL, FALSE);
            return 0;
        }

        if (g_game.currentMode == MODE_OPENING_SCRIPT) {
            if (wParam == VK_SPACE || wParam == VK_RETURN) g_game.advanceOpening();
        } else if (g_game.currentMode == MODE_ACTIVE_SEQUENCE) {
            if (wParam == VK_SPACE || wParam == VK_RETURN) g_game.advanceSequence();
        } else if (g_game.currentMode == MODE_RECEPTION_MENU) {
            if (wParam >= '1' && wParam <= '5') g_game.triggerReceptionTopic((int)(wParam - '1'));
            else if (wParam == '6' && g_game.discussedChamberlain && g_game.deductionStep < 3) g_game.startAfternoonDeduction();
            else if (wParam == VK_ESCAPE) g_game.openMoveModal();
        } else if (g_game.currentMode == MODE_SERVANTS_MENU) {
            if (wParam >= '1' && wParam <= '4') g_game.triggerServantsTopic((int)(wParam - '1'));
            else if (wParam == VK_ESCAPE) g_game.openMoveModal();
        } else if (g_game.currentMode == MODE_STUDY_MENU) {
            if (wParam >= '1' && wParam <= '4') g_game.triggerStudyExamine((int)(wParam - '1'));
            else if (wParam == VK_ESCAPE) g_game.openMoveModal();
        }
        InvalidateRect(hWnd, NULL, FALSE);
        return 0;
    }
    case WM_MOUSEMOVE: {
        int x = LOWORD(lParam), y = HIWORD(lParam);
        int oldHover = g_hoverId;
        g_hoverId = -1;

        if (g_game.currentMode == MODE_TITLE_SCREEN) {
            for (int i = 0; i < 4; ++i) {
                UiRect r = { 86, 354 + i * 62, 330, 48 };
                if (r.contains(x, y)) { g_hoverId = 200 + i; break; }
            }
        } else if (g_game.currentMode == MODE_DAY1_COMPLETE) {
            int cw = 640, ch = 360, cx = (VIEW_W - cw) / 2, cy = (VIEW_H - ch) / 2;
            for (int i = 0; i < 4; ++i) {
                UiRect r = { cx + 56 + (i % 2) * 272, cy + 210 + (i / 2) * 60, 256, 46 };
                if (r.contains(x, y)) { g_hoverId = 200 + i; break; }
            }
        } else if (g_game.currentMode == MODE_SAVE_LOAD) {
            int mw = 920, mh = 560, mx = (VIEW_W - mw) / 2, my = (VIEW_H - mh) / 2;
            if (UiRect{ mx + 24, my + 20, 150, 36 }.contains(x, y)) g_hoverId = 200;
            else if (UiRect{ mx + 184, my + 20, 150, 36 }.contains(x, y)) g_hoverId = 201;
            else if (UiRect{ mx + 344, my + 20, 140, 36 }.contains(x, y)) g_hoverId = 202;
            else if (UiRect{ mx + mw - 124, my + 20, 100, 36 }.contains(x, y)) g_hoverId = 203;
            else {
                for (int i = 0; i < 3; ++i) {
                    if (UiRect{ mx + 24, my + 78 + i * 144, mw - 48, 128 }.contains(x, y)) { g_hoverId = 210 + i; break; }
                }
            }
        } else if (g_game.currentMode == MODE_COURT_RECORD) {
            int mw = 960, mh = 580, mx = (VIEW_W - mw) / 2, my = (VIEW_H - mh) / 2;
            if (UiRect{ mx + 24, my + 20, 180, 36 }.contains(x, y)) g_hoverId = 200;
            else if (UiRect{ mx + 214, my + 20, 190, 36 }.contains(x, y)) g_hoverId = 201;
            else if (UiRect{ mx + mw - 124, my + 20, 100, 36 }.contains(x, y)) g_hoverId = 202;
            else {
                int listX = mx + 24, listY = my + 74, listW = 390, listH = mh - 124;
                int visibleRows = (listH - 16) / 48;
                for (int v = 0; v < visibleRows; ++v) {
                    if (UiRect{ listX + 8, listY + 8 + v * 48, listW - 24, 42 }.contains(x, y)) { g_hoverId = 300 + v; break; }
                }
            }
        } else if (g_game.currentMode == MODE_MANOR_NAV) {
            int mw = 920, mh = 590, mx = (VIEW_W - mw) / 2, my = (VIEW_H - mh) / 2;
            if (UiRect{ mx + mw - 124, my + 20, 100, 36 }.contains(x, y)) g_hoverId = 205;
            else {
                for (int i = 0; i < 5; ++i) {
                    if (UiRect{ mx + 26, my + 80 + i * 94, mw - 52, 82 }.contains(x, y)) { g_hoverId = 200 + i; break; }
                }
            }
        } else if (g_game.currentMode == MODE_BACKLOG) {
            int mw = 920, mh = 580, mx = (VIEW_W - mw) / 2, my = (VIEW_H - mh) / 2;
            if (UiRect{ mx + mw - 124, my + 20, 100, 36 }.contains(x, y)) g_hoverId = 200;
        } else {
            TopHudButtons b = getTopHudButtons();
            if (g_game.isDetectivePart() && b.move.contains(x, y)) g_hoverId = 100;
            else if (b.backlog.contains(x, y)) g_hoverId = 101;
            else if (b.record.contains(x, y)) g_hoverId = 102;
            else if (b.save.contains(x, y)) g_hoverId = 103;
            else if (b.mute.contains(x, y)) g_hoverId = 104;
            else if (g_game.currentMode == MODE_AI_DEDUCTION && !g_game.isDeductionEvaluating) {
                if (UiRect{ 908, 634, 148, 46 }.contains(x, y)) g_hoverId = 200;
                else if (UiRect{ 1064, 634, 82, 46 }.contains(x, y)) g_hoverId = 201;
                else if (UiRect{ 1154, 634, 64, 46 }.contains(x, y)) g_hoverId = 202;
            } else if (g_game.isDetectivePart()) {
                auto choices = buildCurrentChoices();
                for (int i = 0; i < (int)choices.size(); ++i) {
                    if (getChoiceRect(i, (int)choices.size()).contains(x, y)) { g_hoverId = 200 + i; break; }
                }
            }
        }

        if (g_hoverId != oldHover) {
            InvalidateRect(hWnd, NULL, FALSE);
            TRACKMOUSEEVENT tme = { sizeof(TRACKMOUSEEVENT), TME_LEAVE, hWnd, 0 };
            TrackMouseEvent(&tme);
        }
        break;
    }
    case WM_MOUSELEAVE: {
        if (g_hoverId != -1) {
            g_hoverId = -1;
            InvalidateRect(hWnd, NULL, FALSE);
        }
        break;
    }
    case WM_LBUTTONDOWN: {
        int x = LOWORD(lParam), y = HIWORD(lParam);

        if (g_game.currentMode == MODE_TITLE_SCREEN) {
            for (int i = 0; i < 4; ++i) {
                if (UiRect{ 86, 354 + i * 62, 330, 48 }.contains(x, y)) {
                    if (i == 0) g_game.restartStory();
                    else if (i == 1 && g_game.hasAnySave()) g_game.openSaveLoadModal(false);
                    else if (i == 2) g_game.openCourtRecord();
                    else if (i == 3) PostQuitMessage(0);
                    InvalidateRect(hWnd, NULL, FALSE);
                    return 0;
                }
            }
            return 0;
        }

        if (g_game.currentMode == MODE_DAY1_COMPLETE) {
            int cw = 640, ch = 360, cx = (VIEW_W - cw) / 2, cy = (VIEW_H - ch) / 2;
            for (int i = 0; i < 4; ++i) {
                if (UiRect{ cx + 56 + (i % 2) * 272, cy + 210 + (i / 2) * 60, 256, 46 }.contains(x, y)) {
                    if (i == 0) {
                        g_game.currentMode = MODE_TITLE_SCREEN;
                        g_audio.playBgm(L"assets/music/Before_the_City_Wakes.mp3");
                        g_game.notifyBgCheck();
                    } else if (i == 1) g_game.openCourtRecord();
                    else if (i == 2) g_game.openSaveLoadModal(true);
                    else if (i == 3) PostQuitMessage(0);
                    InvalidateRect(hWnd, NULL, FALSE);
                    return 0;
                }
            }
            return 0;
        }

        if (g_game.currentMode == MODE_SAVE_LOAD) {
            int mw = 920, mh = 560, mx = (VIEW_W - mw) / 2, my = (VIEW_H - mh) / 2;
            if (UiRect{ mx + 24, my + 20, 150, 36 }.contains(x, y)) { g_game.isSaveModeInModal = true; }
            else if (UiRect{ mx + 184, my + 20, 150, 36 }.contains(x, y)) { g_game.isSaveModeInModal = false; }
            else if (UiRect{ mx + 344, my + 20, 140, 36 }.contains(x, y)) {
                g_game.currentMode = MODE_TITLE_SCREEN;
                g_audio.playBgm(L"assets/music/Before_the_City_Wakes.mp3");
                g_game.notifyBgCheck();
            } else if (UiRect{ mx + mw - 124, my + 20, 100, 36 }.contains(x, y) || !UiRect{ mx, my, mw, mh }.contains(x, y)) {
                g_game.closeModal();
            } else {
                for (int i = 0; i < 3; ++i) {
                    if (UiRect{ mx + 24, my + 78 + i * 144, mw - 48, 128 }.contains(x, y)) {
                        if (g_game.isSaveModeInModal) g_game.saveToSlot(i + 1);
                        else if (g_game.saveSlots[i].exists) g_game.loadFromSlot(i + 1);
                        break;
                    }
                }
            }
            InvalidateRect(hWnd, NULL, FALSE);
            return 0;
        }

        if (g_game.currentMode == MODE_COURT_RECORD) {
            int mw = 960, mh = 580, mx = (VIEW_W - mw) / 2, my = (VIEW_H - mh) / 2;
            if (UiRect{ mx + 24, my + 20, 180, 36 }.contains(x, y)) {
                g_game.currentRecordTab = TAB_PROFILES; g_game.selectedRecordIndex = 0; g_game.recordScrollOffset = 0;
            } else if (UiRect{ mx + 214, my + 20, 190, 36 }.contains(x, y)) {
                g_game.currentRecordTab = TAB_EVIDENCE; g_game.selectedRecordIndex = 0; g_game.recordScrollOffset = 0;
            } else if (UiRect{ mx + mw - 124, my + 20, 100, 36 }.contains(x, y) || !UiRect{ mx, my, mw, mh }.contains(x, y)) {
                g_game.closeModal();
            } else {
                int listX = mx + 24, listY = my + 74, listW = 390, listH = mh - 124;
                int visibleRows = (listH - 16) / 48;
                int itemCount = (g_game.currentRecordTab == TAB_PROFILES) ? (int)g_game.profiles.size() : (int)g_game.evidences.size();
                for (int v = 0; v < visibleRows; ++v) {
                    int idx = v + g_game.recordScrollOffset;
                    if (idx >= itemCount) break;
                    if (UiRect{ listX + 8, listY + 8 + v * 48, listW - 24, 42 }.contains(x, y)) {
                        g_game.selectedRecordIndex = idx;
                        break;
                    }
                }
            }
            InvalidateRect(hWnd, NULL, FALSE);
            return 0;
        }

        if (g_game.currentMode == MODE_MANOR_NAV) {
            int mw = 920, mh = 590, mx = (VIEW_W - mw) / 2, my = (VIEW_H - mh) / 2;
            if (UiRect{ mx + mw - 124, my + 20, 100, 36 }.contains(x, y) || !UiRect{ mx, my, mw, mh }.contains(x, y)) {
                g_game.closeModal();
            } else {
                for (int i = 0; i < 5; ++i) {
                    if (UiRect{ mx + 26, my + 80 + i * 94, mw - 52, 82 }.contains(x, y)) {
                        g_game.moveToLocation(i);
                        break;
                    }
                }
            }
            InvalidateRect(hWnd, NULL, FALSE);
            return 0;
        }

        if (g_game.currentMode == MODE_BACKLOG) {
            int mw = 920, mh = 580, mx = (VIEW_W - mw) / 2, my = (VIEW_H - mh) / 2;
            if (UiRect{ mx + mw - 124, my + 20, 100, 36 }.contains(x, y) || !UiRect{ mx, my, mw, mh }.contains(x, y)) {
                g_game.closeModal();
            }
            InvalidateRect(hWnd, NULL, FALSE);
            return 0;
        }

        // 상단 HUD 클릭
        TopHudButtons b = getTopHudButtons();
        if (g_game.isDetectivePart() && b.move.contains(x, y)) { g_game.openMoveModal(); InvalidateRect(hWnd, NULL, FALSE); return 0; }
        if (b.backlog.contains(x, y)) { g_game.openBacklog(); InvalidateRect(hWnd, NULL, FALSE); return 0; }
        if (b.record.contains(x, y))  { g_game.openCourtRecord(); InvalidateRect(hWnd, NULL, FALSE); return 0; }
        if (b.save.contains(x, y))    { g_game.openSaveLoadModal(true); InvalidateRect(hWnd, NULL, FALSE); return 0; }
        if (b.mute.contains(x, y))    { g_audio.toggleMute(); InvalidateRect(hWnd, NULL, FALSE); return 0; }

        if (g_game.currentMode == MODE_AI_DEDUCTION) {
            if (!g_game.isDeductionEvaluating) {
                if (UiRect{ 908, 634, 148, 46 }.contains(x, y)) triggerSubmitDeduction(hWnd);
                else if (UiRect{ 1064, 634, 82, 46 }.contains(x, y)) g_game.triggerDeductionHint();
                else if (UiRect{ 1154, 634, 64, 46 }.contains(x, y)) g_game.openCourtRecord();
                else if (g_game.isTyping) g_game.finishTyping();
            }
            InvalidateRect(hWnd, NULL, FALSE);
            return 0;
        }

        if (g_game.isDetectivePart()) {
            auto choices = buildCurrentChoices();
            for (int i = 0; i < (int)choices.size(); ++i) {
                if (getChoiceRect(i, (int)choices.size()).contains(x, y)) {
                    executeChoiceAction(choices[i].actionId);
                    InvalidateRect(hWnd, NULL, FALSE);
                    return 0;
                }
            }
            if (g_game.isTyping) {
                g_game.finishTyping();
                InvalidateRect(hWnd, NULL, FALSE);
            }
            return 0;
        }

        // 대화 진행 모드 (Opening / Active Sequence)
        if (g_game.isTyping) {
            g_game.finishTyping();
        } else if (g_game.currentMode == MODE_OPENING_SCRIPT) {
            g_game.advanceOpening();
        } else if (g_game.currentMode == MODE_ACTIVE_SEQUENCE) {
            g_game.advanceSequence();
        }
        InvalidateRect(hWnd, NULL, FALSE);
        return 0;
    }
    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hWnd, &ps);

        RECT rc;
        GetClientRect(hWnd, &rc);
        int width = rc.right - rc.left;
        int height = rc.bottom - rc.top;

        HDC memDC = CreateCompatibleDC(hdc);
        HBITMAP memBmp = CreateCompatibleBitmap(hdc, width, height);
        HBITMAP oldBmp = (HBITMAP)SelectObject(memDC, memBmp);

        Graphics g(memDC);
        g.SetSmoothingMode(SmoothingModeAntiAlias);
        g.SetInterpolationMode(InterpolationModeHighQualityBicubic);
        g.SetTextRenderingHint(TextRenderingHintClearTypeGridFit);
        g.Clear(Color(255, 14, 12, 16));

        if (g_game.currentMode == MODE_TITLE_SCREEN) {
            renderTitleScreen(g);
        } else if (g_game.currentMode == MODE_DAY1_COMPLETE) {
            renderDay1CompleteScreen(g);
        } else {
            // 배경 + 부드러운 크로스페이드
            g_game.notifyBgCheck();
            Image* curBg = g_game.getBgImageByKey(g_game.lastDrawnBgKey);
            if (g_game.bgFadeAlpha < 1.0f) {
                Image* prevBg = g_game.getBgImageByKey(g_game.fadeFromBgKey);
                drawImageCover(g, prevBg, 0, 0, VIEW_W, VIEW_H, 1.0f);
                drawImageCover(g, curBg, 0, 0, VIEW_W, VIEW_H, g_game.bgFadeAlpha);
            } else {
                drawImageCover(g, curBg, 0, 0, VIEW_W, VIEW_H, 1.0f);
            }

            // 하단 텍스트 가독성을 위한 은은한 그라데이션 스크림
            LinearGradientBrush botScrim(Point(0, VIEW_H - 270), Point(0, VIEW_H), Color(0, 8, 8, 12), Color(165, 8, 8, 12));
            g.FillRectangle(&botScrim, 0, VIEW_H - 270, VIEW_W, 270);

            // 캐릭터 포트레이트 (비활성 먼저, 활성 나중에 그려서 앞으로)
            std::wstring leftName = getSpeakerNameOfChar(g_game.curLeftChar);
            std::wstring rightName = getSpeakerNameOfChar(g_game.curRightChar);
            bool leftActive = (g_game.curActiveChar == g_game.curLeftChar) && !leftName.empty();
            bool rightActive = (g_game.curActiveChar == g_game.curRightChar) && !rightName.empty();

            if (!leftActive && g_game.curLeftChar != CHAR_NONE) {
                drawCharacterPortrait(g, g_game.curLeftChar, g_game.currentExpression, true, false);
            }
            if (!rightActive && g_game.curRightChar != CHAR_NONE) {
                drawCharacterPortrait(g, g_game.curRightChar, g_game.currentExpression, false, false);
            }
            if (leftActive && g_game.curLeftChar != CHAR_NONE) {
                drawCharacterPortrait(g, g_game.curLeftChar, g_game.currentExpression, true, true);
            }
            if (rightActive && g_game.curRightChar != CHAR_NONE) {
                drawCharacterPortrait(g, g_game.curRightChar, g_game.currentExpression, false, true);
            }

            // 탐문/조사 선택지일 때 배경을 살짝 어둡게 눌러 선택지 가독성 확보
            if (g_game.isDetectivePart()) {
                SolidBrush choiceScrim(Color(92, 8, 8, 14));
                g.FillRectangle(&choiceScrim, 0, 0, VIEW_W, 495);
            }

            renderTopHud(g);

            if (g_game.currentMode == MODE_AI_DEDUCTION) {
                renderDeductionUi(g);
            } else {
                if (g_game.isDetectivePart()) {
                    renderChoicePanel(g);
                }
                renderDialogueBox(g, 44, 508, VIEW_W - 88, 188, !g_game.isDetectivePart());
            }

            // 오버레이 모달들
            if (g_game.currentMode == MODE_SAVE_LOAD) renderSaveLoadModal(g);
            else if (g_game.currentMode == MODE_COURT_RECORD) renderCourtRecordModal(g);
            else if (g_game.currentMode == MODE_MANOR_NAV) renderManorNavModal(g);
            else if (g_game.currentMode == MODE_BACKLOG) renderBacklogModal(g);
        }

        renderToast(g);

        BitBlt(hdc, 0, 0, width, height, memDC, 0, 0, SRCCOPY);
        SelectObject(memDC, oldBmp);
        DeleteObject(memBmp);
        DeleteDC(memDC);
        EndPaint(hWnd, &ps);
        break;
    }
    case WM_DESTROY: {
        unloadAiModel(getAiModelName());
        g_audio.cleanup();
        PostQuitMessage(0);
        break;
    }
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}

// ============================================================================
// Entry Point
// ============================================================================
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    (void)hPrevInstance;
    (void)lpCmdLine;
    SetProcessDPIAware();

    GdiplusStartupInput gdiplusStartupInput;
    ULONG_PTR gdiplusToken;
    GdiplusStartup(&gdiplusToken, &gdiplusStartupInput, NULL);

    g_game.loadImages();

    const wchar_t CLASS_NAME[] = L"ArmchairDetectiveWindowClass";
    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(WNDCLASSEXW);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
    wc.lpszClassName = CLASS_NAME;
    RegisterClassExW(&wc);

    DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
    RECT wr = { 0, 0, VIEW_W, VIEW_H };
    AdjustWindowRect(&wr, style, FALSE);
    int winW = wr.right - wr.left;
    int winH = wr.bottom - wr.top;
    int posX = (GetSystemMetrics(SM_CXSCREEN) - winW) / 2;
    int posY = (GetSystemMetrics(SM_CYSCREEN) - winH) / 2;
    if (posX < 0) posX = 0;
    if (posY < 0) posY = 0;

    HWND hWnd = CreateWindowExW(
        0, CLASS_NAME,
        L"안락의자 탐정 루시엔 — Armchair Detective",
        style,
        posX, posY, winW, winH,
        NULL, NULL, hInstance, NULL
    );

    if (!hWnd) {
        GdiplusShutdown(gdiplusToken);
        return 0;
    }

    ShowWindow(hWnd, nCmdShow);
    UpdateWindow(hWnd);

    MSG msg = {};
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    GdiplusShutdown(gdiplusToken);
    return 0;
}
