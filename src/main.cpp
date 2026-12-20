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
#include <cstdint>
#include <ctime>
#include <unordered_map>

#include "game_types.h"
#include "localization.h"
#include "audio_manager.h"
#include "ai_engine.h"
#include "storyline.h"

#pragma comment(lib, "gdiplus.lib")

#ifndef EM_SETCUEBANNER
#define EM_SETCUEBANNER 0x1501
#endif

using namespace Gdiplus;

static const int VIEW_W = 1280;
static const int VIEW_H = 720;

extern HWND g_hMainWindow;
extern HWND g_hwndDeductionEdit;

// ============================================================================
// UI Rect Helpers & Palette
// ============================================================================
struct UiRect {
    int x = 0, y = 0, w = 0, h = 0;
    bool contains(int px, int py) const {
        return px >= x && px <= x + w && py >= y && py <= y + h;
    }
};

namespace Theme {
    inline Color BrassLight()   { return Color(255, 232, 198, 118); }
    inline Color BrassMid()     { return Color(255, 198, 158, 72); }
    inline Color BrassDark()    { return Color(255, 134, 98, 42); }
    inline Color Parchment()    { return Color(255, 245, 238, 226); }
    inline Color Sepia()        { return Color(220, 192, 174, 146); }
    inline Color Muted()        { return Color(170, 152, 140, 128); }
    inline Color Emerald()      { return Color(255, 88, 196, 138); }
    inline Color Amber()        { return Color(255, 244, 196, 92); }
    inline Color Crimson()      { return Color(255, 208, 92, 98); }
    inline Color PanelTop()     { return Color(242, 26, 20, 28); }
    inline Color PanelBot()     { return Color(246, 13, 10, 16); }
}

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
    float bgFadeAlpha = 1.0f;

    // 부드러운 화자 강조 보간
    float leftFocus = 0.0f;
    float rightFocus = 0.0f;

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
    int deductionStep = 0;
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
    int noticeMaxTimer = 150;

    std::mutex dialogueMutex;

    // 배경 이미지 (1280x720 PARGB 사전 스케일링 캐시)
    std::unique_ptr<Gdiplus::Bitmap> imgBgStudy;
    std::unique_ptr<Gdiplus::Bitmap> imgBgOffice;
    std::unique_ptr<Gdiplus::Bitmap> imgBgMansionGate;
    std::unique_ptr<Gdiplus::Bitmap> imgBgCrimeScene;
    std::unique_ptr<Gdiplus::Bitmap> imgBgPortraitZoom;
    std::unique_ptr<Gdiplus::Bitmap> imgBgWindowZoom;

    // 저택 이동 미니 썸네일 (104x62 라운드 PARGB 캐시)
    std::unique_ptr<Gdiplus::Bitmap> thumbStudy;
    std::unique_ptr<Gdiplus::Bitmap> thumbOffice;
    std::unique_ptr<Gdiplus::Bitmap> thumbMansionGate;
    std::unique_ptr<Gdiplus::Bitmap> thumbCrimeScene;
    std::unique_ptr<Gdiplus::Bitmap> thumbWindowZoom;

    // 사전 렌더링 따뜻한 글로우 (PathGradientBrush 재계산 제거)
    std::unique_ptr<Gdiplus::Bitmap> imgWarmGlow;

    // 원본 캐릭터 스프라이트 (지연 PARGB 스케일 캐시의 소스)
    std::unique_ptr<Gdiplus::Image> imgLucienIdle;
    std::unique_ptr<Gdiplus::Image> imgLucienThinking;
    std::unique_ptr<Gdiplus::Image> imgLucienSmug;
    std::unique_ptr<Gdiplus::Image> imgLucienShocked;
    std::unique_ptr<Gdiplus::Image> imgLucienObjection;

    std::unique_ptr<Gdiplus::Image> imgWilliam;
    std::unique_ptr<Gdiplus::Image> imgKeller;
    std::unique_ptr<Gdiplus::Image> imgValeria;
    std::unique_ptr<Gdiplus::Image> imgProtagonist;
    std::unique_ptr<Gdiplus::Image> imgVictoria;

    // 1:1 고속 복사용 지연 스프라이트/초상화 캐시
    std::unordered_map<uint64_t, std::unique_ptr<Gdiplus::Bitmap>> spriteCache;
    std::unordered_map<std::wstring, std::unique_ptr<Gdiplus::Bitmap>> portraitCache;

    GameEngine() {
        initDatabase();
        initOpeningScript();
        refreshAllSaveSlots();
    }

    static std::unique_ptr<Gdiplus::Bitmap> makeCoverBitmap(Gdiplus::Image* src, int w, int h, int roundR = 0) {
        if (!src || w <= 0 || h <= 0) return nullptr;
        auto bmp = std::make_unique<Gdiplus::Bitmap>(w, h, PixelFormat32bppPARGB);
        Graphics g(bmp.get());
        g.SetInterpolationMode(InterpolationModeHighQualityBicubic);
        g.SetSmoothingMode(SmoothingModeAntiAlias);
        g.SetCompositingMode(CompositingModeSourceOver);
        g.Clear(Color(0, 0, 0, 0));

        if (roundR > 0) {
            GraphicsPath clip;
            int d = roundR * 2;
            clip.AddArc(0, 0, d, d, 180, 90);
            clip.AddArc(w - d, 0, d, d, 270, 90);
            clip.AddArc(w - d, h - d, d, d, 0, 90);
            clip.AddArc(0, h - d, d, d, 90, 90);
            clip.CloseFigure();
            g.SetClip(&clip, CombineModeReplace);
        }

        int iw = (int)src->GetWidth();
        int ih = (int)src->GetHeight();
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
        g.DrawImage(src, Rect(0, 0, w, h), sx, sy, sw, sh, UnitPixel);
        return bmp;
    }

    static std::unique_ptr<Gdiplus::Bitmap> makeGlowBitmap(int size) {
        auto bmp = std::make_unique<Gdiplus::Bitmap>(size, size, PixelFormat32bppPARGB);
        Graphics g(bmp.get());
        g.SetSmoothingMode(SmoothingModeAntiAlias);
        g.Clear(Color(0, 0, 0, 0));
        GraphicsPath path;
        path.AddEllipse(0, 0, size, size);
        PathGradientBrush pgb(&path);
        pgb.SetCenterColor(Color(80, 255, 204, 124));
        Color surround(0, 255, 204, 124);
        int cnt = 1;
        pgb.SetSurroundColors(&surround, &cnt);
        g.FillPath(&pgb, &path);
        return bmp;
    }

    static std::unique_ptr<Gdiplus::Bitmap> makeSpriteBitmap(Gdiplus::Image* src, int w, int h, bool flipX, bool dimmed) {
        if (!src || w <= 0 || h <= 0) return nullptr;
        auto bmp = std::make_unique<Gdiplus::Bitmap>(w, h, PixelFormat32bppPARGB);
        Graphics g(bmp.get());
        g.SetInterpolationMode(InterpolationModeHighQualityBicubic);
        g.SetCompositingMode(CompositingModeSourceOver);
        g.Clear(Color(0, 0, 0, 0));

        ImageAttributes attr;
        if (dimmed) {
            ColorMatrix cm = {
                0.50f, 0.0f,  0.0f,  0.0f, 0.0f,
                0.0f,  0.50f, 0.0f,  0.0f, 0.0f,
                0.0f,  0.0f,  0.54f, 0.0f, 0.0f,
                0.0f,  0.0f,  0.0f,  0.86f, 0.0f,
                0.0f,  0.0f,  0.0f,  0.0f, 1.0f
            };
            attr.SetColorMatrix(&cm, ColorMatrixFlagsDefault, ColorAdjustTypeBitmap);
        }

        int iw = (int)src->GetWidth();
        int ih = (int)src->GetHeight();
        if (flipX) {
            Point pts[3] = { Point(w, 0), Point(0, 0), Point(w, h) };
            g.DrawImage(src, pts, 3, 0, 0, iw, ih, UnitPixel, dimmed ? &attr : NULL);
        } else {
            g.DrawImage(src, Rect(0, 0, w, h), 0, 0, iw, ih, UnitPixel, dimmed ? &attr : NULL);
        }
        return bmp;
    }

    Gdiplus::Bitmap* getCachedSprite(CharacterId id, YakumoExpression expr, bool flipX, bool dimmed, int charH) {
        Image* src = getCharacterImage(id, expr);
        if (!src) return nullptr;
        uint64_t key = ((uint64_t)id << 40) | ((uint64_t)expr << 32) | ((uint64_t)charH << 8) |
                       (flipX ? 2ULL : 0ULL) | (dimmed ? 1ULL : 0ULL);
        auto it = spriteCache.find(key);
        if (it != spriteCache.end()) return it->second.get();

        int charW = (int)(charH * ((float)src->GetWidth() / (float)src->GetHeight()));
        auto bmp = makeSpriteBitmap(src, charW, charH, flipX, dimmed);
        Gdiplus::Bitmap* raw = bmp.get();
        spriteCache.emplace(key, std::move(bmp));
        return raw;
    }

    Gdiplus::Bitmap* getCachedPortrait(const std::wstring& id, int w, int h) {
        auto it = portraitCache.find(id);
        if (it != portraitCache.end()) return it->second.get();
        Image* src = getProfilePortrait(id);
        if (!src) return nullptr;
        auto bmp = makeSpriteBitmap(src, w, h, false, false);
        Gdiplus::Bitmap* raw = bmp.get();
        portraitCache.emplace(id, std::move(bmp));
        return raw;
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

        auto rawStudy    = loadFirstValid({ L"assets/backgrounds/bg_study.png", L"backgrounds/bg_study.png" });
        auto rawOffice   = loadFirstValid({ L"assets/backgrounds/bg_office.png", L"backgrounds/bg_office.png" });
        auto rawGate     = loadFirstValid({ L"assets/backgrounds/bg_mansion_gate.png", L"backgrounds/bg_mansion_gate.png" });
        auto rawCrime    = loadFirstValid({ L"assets/backgrounds/bg_crime_scene.png", L"backgrounds/bg_crime_scene.png" });
        auto rawPortrait = loadFirstValid({ L"assets/backgrounds/bg_portrait_zoom.png", L"backgrounds/bg_portrait_zoom.png" });
        auto rawWindow   = loadFirstValid({ L"assets/backgrounds/bg_window_zoom.png", L"backgrounds/bg_window_zoom.png" });

        // 1280x720 풀블리드 배경 사전 캐시 (매 프레임 리샘플링 제거)
        imgBgStudy        = makeCoverBitmap(rawStudy.get(), VIEW_W, VIEW_H);
        imgBgOffice       = makeCoverBitmap(rawOffice.get(), VIEW_W, VIEW_H);
        imgBgMansionGate  = makeCoverBitmap(rawGate.get(), VIEW_W, VIEW_H);
        imgBgCrimeScene   = makeCoverBitmap(rawCrime.get(), VIEW_W, VIEW_H);
        imgBgPortraitZoom = makeCoverBitmap(rawPortrait.get(), VIEW_W, VIEW_H);
        imgBgWindowZoom   = makeCoverBitmap(rawWindow.get(), VIEW_W, VIEW_H);

        // 104x62 저택 이동 썸네일 사전 캐시
        thumbStudy       = makeCoverBitmap(rawStudy.get(), 104, 62, 6);
        thumbOffice      = makeCoverBitmap(rawOffice.get(), 104, 62, 6);
        thumbMansionGate = makeCoverBitmap(rawGate.get(), 104, 62, 6);
        thumbCrimeScene  = makeCoverBitmap(rawCrime.get(), 104, 62, 6);
        thumbWindowZoom  = makeCoverBitmap(rawWindow.get(), 104, 62, 6);

        // 따뜻한 글로우 텍스처 1회 생성
        imgWarmGlow = makeGlowBitmap(460);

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

    void releaseGpuResources() {
        spriteCache.clear();
        portraitCache.clear();
        imgWarmGlow.reset();
        imgBgStudy.reset(); imgBgOffice.reset(); imgBgMansionGate.reset();
        imgBgCrimeScene.reset(); imgBgPortraitZoom.reset(); imgBgWindowZoom.reset();
        thumbStudy.reset(); thumbOffice.reset(); thumbMansionGate.reset();
        thumbCrimeScene.reset(); thumbWindowZoom.reset();
        imgLucienIdle.reset(); imgLucienThinking.reset(); imgLucienSmug.reset();
        imgLucienShocked.reset(); imgLucienObjection.reset();
        imgWilliam.reset(); imgKeller.reset(); imgValeria.reset();
        imgProtagonist.reset(); imgVictoria.reset();
    }

    void initDatabase() {
        initStoryDatabase(profiles, evidences, g_lang);
    }

    void initOpeningScript() {
        openingScript = getOpeningScript(g_lang);
        openingIndex = 0;
    }

    void setLanguage(GameLanguage newLang, HWND hWnd) {
        if (g_lang == newLang) return;
        g_lang = newLang;
        saveLanguageSetting(newLang);

        // 해금 상태 보존
        std::vector<std::wstring> unlProf, unlEv;
        for (const auto& p : profiles) if (p.unlocked) unlProf.push_back(p.id);
        for (const auto& e : evidences) if (e.unlocked) unlEv.push_back(e.id);
        initStoryDatabase(profiles, evidences, g_lang);
        for (auto& p : profiles) {
            for (const auto& id : unlProf) if (p.id == id) p.unlocked = true;
        }
        for (auto& e : evidences) {
            for (const auto& id : unlEv) if (e.id == id) e.unlocked = true;
        }

        openingScript = getOpeningScript(g_lang);

        // 현재 화면 대사를 새 언어로 즉시 갱신
        InterMode eff = getEffectiveMode();
        if (eff == MODE_OPENING_SCRIPT && openingIndex >= 0 && openingIndex < (int)openingScript.size()) {
            const auto& line = openingScript[openingIndex];
            currentSpeaker = line.speaker;
            setDialogue(line.text, false);
            finishTyping();
        } else if (eff == MODE_AI_DEDUCTION && deductionStep < 3) {
            currentSpeaker = L3(L"루시엔", L"Lucien", L"ルシエン");
            setDialogue(getDeductionTopicPromptText(deductionStep, g_lang), false);
            finishTyping();
        } else if (eff == MODE_RECEPTION_MENU) {
            currentSpeaker = L3(L"나레이션", L"Narration", L"ナレーション");
            setDialogue(L3(
                L"루시엔 씨는 제국 경찰에게서 받은 사건 파일을 유심히 읽고 있다.",
                L"Lucien is carefully reading through the case files handed over by the Imperial Police.",
                L"ルシエンは帝国警察から受け取った事件ファイルにじっと目を通している。"), false);
            finishTyping();
        } else if (eff == MODE_SERVANTS_MENU) {
            currentSpeaker = L3(L"발레리아", L"Valeria", L"ヴァレリア");
            setDialogue(L3(
                L"어찌 됐든 궁금한 사항이 있다면 다른 하인들한테 묻지 말고 저에게 질문해 주십시오.",
                L"In any case, if you have questions, ask me directly rather than the other servants.",
                L"いずれにせよ、お聞きになりたいことがあるなら他の使用人ではなく直接私にお尋ねください。"), false);
            finishTyping();
        } else if (eff == MODE_STUDY_MENU) {
            currentSpeaker = L3(L"나레이션", L"Narration", L"ナレーション");
            setDialogue(getStudyExamineDialogue(examineTarget, g_lang), false);
            finishTyping();
        }

        if (hWnd) {
            SetWindowTextW(hWnd, L3(
                L3(L"안락의자 탐정 루시엔 — Armchair Detective", L"Armchair Detective — Lucien's Casebook", L"安楽椅子探偵ルシエン — Armchair Detective"),
                L"Armchair Detective — Lucien's Casebook",
                L"安楽椅子探偵ルシエン — Armchair Detective"));
        }
        if (g_hwndDeductionEdit) {
            SendMessageW(g_hwndDeductionEdit, EM_SETCUEBANNER, TRUE, (LPARAM)L3(
                L"단서 간의 모순이나 이유를 문장으로 입력하고 Enter를 누르세요...",
                L"Type your deduction explaining the contradiction or reason, then press Enter...",
                L"手がかりの矛盾や理由を文章で入力し、Enterを押してください..."));
        }
        showNotice(L3(L"언어 변경", L"Language Changed", L"言語を変更しました"),
                   L3(L"한국어", L"English", L"日本語"), true, 65);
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
        leftFocus = 0.0f;
        rightFocus = 0.0f;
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

    bool isOverlayModal(InterMode m) const {
        return (m == MODE_SAVE_LOAD || m == MODE_COURT_RECORD || m == MODE_MANOR_NAV || m == MODE_BACKLOG);
    }

    InterMode getEffectiveMode() const {
        return isOverlayModal(currentMode) ? returnMode : currentMode;
    }

    bool isDetectivePart() const {
        InterMode m = currentMode;
        return (m == MODE_RECEPTION_MENU || m == MODE_STUDY_MENU || m == MODE_SERVANTS_MENU);
    }

    bool isEffectiveDetectivePart() const {
        InterMode m = getEffectiveMode();
        return (m == MODE_RECEPTION_MENU || m == MODE_STUDY_MENU || m == MODE_SERVANTS_MENU);
    }

    SceneBg resolveCurrentBgKey() const {
        InterMode m = getEffectiveMode();
        if (m == MODE_TITLE_SCREEN) return BG_OFFICE;
        if (m == MODE_DAY1_COMPLETE) return BG_MANSION_GATE;
        if (explicitBg != BG_AUTO) return explicitBg;
        if (m == MODE_OPENING_SCRIPT) {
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

    Gdiplus::Bitmap* getBgImageByKey(SceneBg key) const {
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

    void showNotice(const std::wstring& title, const std::wstring& name, bool isProfile = false, int timer = 78) {
        notice.active = true;
        notice.timer = timer;
        noticeMaxTimer = timer;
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
        InterMode m = getEffectiveMode();
        if (m == MODE_TITLE_SCREEN) return L3(L"타이틀 화면", L"Title Screen", L"タイトル画面");
        if (m == MODE_DAY1_COMPLETE) return L3(L"1일차 수사 종료", L"Day 1 Complete", L"1日目捜査終了");
        if (m == MODE_OPENING_SCRIPT) {
            if (openingIndex >= 54) return L3(L"서비톤 저택 응접실 · 오전", L"Drawing Room · Morning", L"サービトン邸 応接室・午前");
            if (openingIndex >= 15) return L3(L"서비톤 저택 서재 · 오전", L"Lord Arthur's Study · Morning", L"サービトン邸 書斎・午前");
            if (openingIndex >= 12) return L3(L"서비톤 저택 정문 · 오전", L"Surbiton Manor Gate · Morning", L"サービトン邸 正門・午前");
            return L3(L"실비우스 거리 탐정사무소", L"Silvius Street Agency", L"シルヴィウス通り 探偵事務所");
        }
        if (m == MODE_AI_DEDUCTION) return L3(L"응접실 · 오후 5시 추리", L"Drawing Room · 5:00 PM Deduction", L"応接室・午後5時 推理");
        if (currentLocation == LOC_RECEPTION) return L3(L"서비톤 저택 응접실 · 오후 1시", L"Drawing Room · 1:00 PM", L"サービトン邸 応接室・午後1時");
        if (currentLocation == LOC_STUDY) return L3(L"서비톤 저택 서재 · 오후 1시", L"Study · 1:00 PM", L"サービトン邸 書斎・午後1時");
        if (currentLocation == LOC_GARDEN) return L3(L"서비톤 저택 정원 · 오후 1시", L"Garden · 1:00 PM", L"サービトン邸 庭園・午後1時");
        if (currentLocation == LOC_SERVANTS) return L3(L"하인들의 침소 · 오후 1시", L"Servants' Quarters · 1:00 PM", L"使用人部屋・午後1時");
        return L3(L"서비톤 백작 저택 · 오후 1시", L"Surbiton Manor · 1:00 PM", L"サービトン伯爵邸・午後1時");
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
        InterMode base = getEffectiveMode();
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

        showNotice(L3(L"저장 완료", L"Saved", L"保存完了"),
                   std::wstring(L3(L"슬롯 ", L"Slot ", L"スロット ")) + std::to_wstring(slotNum) + L3(L"에 진행 상황을 저장했습니다.", L" saved successfully.", L"に進行状況を保存しました。"), false);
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
        showNotice(L3(L"불러오기 완료", L"Loaded", L"読込完了"),
                   std::wstring(L3(L"슬롯 ", L"Slot ", L"スロット ")) + std::to_wstring(slotNum) + L3(L"의 기록을 불러왔습니다.", L" loaded successfully.", L"の記録を読み込みました。"), false);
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
        if (locIndex == 0) {
            currentLocation = LOC_RECEPTION;
            currentMode = MODE_RECEPTION_MENU;
            curLeftChar = CHAR_LUCIEN;
            curRightChar = CHAR_PROTAGONIST;
            curActiveChar = CHAR_NONE;
            currentSpeaker = L3(L"나레이션", L"Narration", L"ナレーション");
            currentExpression = EXPR_IDLE;
            setDialogue(L3(
                L"루시엔 씨는 제국 경찰에게서 받은 사건 파일을 유심히 읽고 있다.",
                L"Lucien is carefully reading through the case files handed over by the Imperial Police.",
                L"ルシエンは帝国警察から受け取った事件ファイルにじっと目を通している。"), false);
        } else if (locIndex == 1) {
            currentLocation = LOC_STUDY;
            currentMode = MODE_STUDY_MENU;
            examineTarget = -1;
            curLeftChar = CHAR_NONE;
            curRightChar = CHAR_NONE;
            curActiveChar = CHAR_NONE;
            currentSpeaker = L3(L"나레이션", L"Narration", L"ナレーション");
            currentExpression = EXPR_IDLE;
            setDialogue(getStudyExamineDialogue(-1, g_lang), false);
        } else if (locIndex == 2) {
            currentLocation = LOC_GARDEN;
            if (!visitedGarden) {
                visitedGarden = true;
                unlockedVictoriaTopic = true;
                startSequence(getGardenSequence(g_lang), [this]() {
                    explicitBg = BG_AUTO;
                    currentLocation = LOC_RECEPTION;
                    currentMode = MODE_RECEPTION_MENU;
                    curLeftChar = CHAR_LUCIEN;
                    curRightChar = CHAR_PROTAGONIST;
                    curActiveChar = CHAR_NONE;
                    currentSpeaker = L3(L"나레이션", L"Narration", L"ナレーション");
                    currentExpression = EXPR_IDLE;
                    setDialogue(L3(
                        L"응접실 '빅토리아 양에 대해서' 질문이 해금되었습니다.",
                        L"Unlocked Drawing Room topic: 'About Lady Victoria'.",
                        L"応接室「ヴィクトリア嬢について」の質問が解放されました。"), false);
                    showNotice(L3(L"새 질문 해금", L"Topic Unlocked", L"質問解放"),
                               L3(L"응접실 · 빅토리아 양에 대해서", L"Drawing Room · Lady Victoria", L"応接室・ヴィクトリア嬢について"), true);
                    notifyBgCheck();
                });
            } else {
                curLeftChar = CHAR_PROTAGONIST;
                curRightChar = CHAR_VICTORIA;
                curActiveChar = CHAR_NONE;
                currentSpeaker = L3(L"나레이션", L"Narration", L"ナレーション");
                currentExpression = EXPR_IDLE;
                currentMode = MODE_ACTIVE_SEQUENCE;
                activeSequence = {
                    { L3(L"나레이션", L"Narration", L"ナレーション"), getGardenRevisitText(g_lang), EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VICTORIA, CHAR_NONE, L"", L"", false, BG_WINDOW_ZOOM }
                };
                sequenceIndex = 0;
                sequenceOnComplete = [this]() {
                    explicitBg = BG_AUTO;
                    currentLocation = LOC_RECEPTION;
                    currentMode = MODE_RECEPTION_MENU;
                    curLeftChar = CHAR_LUCIEN;
                    curRightChar = CHAR_PROTAGONIST;
                    curActiveChar = CHAR_NONE;
                    currentSpeaker = L3(L"나레이션", L"Narration", L"ナレーション");
                    setDialogue(L3(
                        L"루시엔 씨는 제국 경찰에게서 받은 사건 파일을 유심히 읽고 있다.",
                        L"Lucien is carefully reading through the case files handed over by the Imperial Police.",
                        L"ルシエンは帝国警察から受け取った事件ファイルにじっと目を通している。"), false);
                    notifyBgCheck();
                };
                applySequenceLine(0);
            }
        } else if (locIndex == 3) {
            currentLocation = LOC_SERVANTS;
            if (!visitedServants) {
                visitedServants = true;
                startSequence(getServantsGreetingSequence(g_lang), [this]() {
                    explicitBg = BG_AUTO;
                    currentMode = MODE_SERVANTS_MENU;
                    curLeftChar = CHAR_PROTAGONIST;
                    curRightChar = CHAR_VALERIA;
                    curActiveChar = CHAR_VALERIA;
                    currentSpeaker = L3(L"발레리아", L"Valeria", L"ヴァレリア");
                    setDialogue(L3(
                        L"어찌 됐든 궁금한 사항이 있다면 다른 하인들한테 묻지 말고 저에게 질문해 주십시오.",
                        L"In any case, if you have questions, ask me directly rather than the other servants.",
                        L"いずれにせよ、お聞きになりたいことがあるなら他の使用人ではなく直接私にお尋ねください。"), false);
                    notifyBgCheck();
                });
            } else {
                currentMode = MODE_SERVANTS_MENU;
                curLeftChar = CHAR_PROTAGONIST;
                curRightChar = CHAR_VALERIA;
                curActiveChar = CHAR_VALERIA;
                currentSpeaker = L3(L"발레리아", L"Valeria", L"ヴァレリア");
                currentExpression = EXPR_IDLE;
                setDialogue(L3(
                    L"어찌 됐든 궁금한 사항이 있다면 다른 하인들한테 묻지 말고 저에게 질문해 주십시오.",
                    L"In any case, if you have questions, ask me directly rather than the other servants.",
                    L"いずれにせよ、お聞きになりたいことがあるなら他の使用人ではなく直接私にお尋ねください。"), false);
            }
        } else if (locIndex == 4) {
            if (!discussedChamberlain) {
                closeModal();
                showNotice(L3(L"잠긴 항목", L"Locked", L"未解放"),
                           L3(L"하인들의 침소와 응접실 체임벌린 대화를 먼저 진행하세요.", L"Talk to Valeria and discuss Chamberlain first.", L"使用人部屋と応接室のチェンバレン会話を先に進めてください。"), false);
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
                    showNotice(L3(L"인물 등록", L"Profile Added", L"人物登録"), prof.name, true);
                    g_audio.playEvidenceUnlock();
                    break;
                }
            }
        }
        if (!line.unlockEvidenceId.empty()) {
            for (auto& ev : evidences) {
                if (ev.id == line.unlockEvidenceId && !ev.unlocked) {
                    ev.unlocked = true;
                    showNotice(L3(L"수사 수첩 갱신", L"Casebook Updated", L"手帳更新"), ev.title, false);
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

            if (line.playBeep) {
                if (line.expression == EXPR_SHOCKED || line.expression == EXPR_OBJECTION) g_audio.playShockSting();
                else g_audio.playEvidenceUnlock();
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
            currentSpeaker = L3(L"나레이션", L"Narration", L"ナレーション");
            currentExpression = EXPR_IDLE;
            setDialogue(L3(
                L"루시엔 씨는 제국 경찰에게서 받은 사건 파일을 유심히 읽고 있다.",
                L"Lucien is carefully reading through the case files handed over by the Imperial Police.",
                L"ルシエンは帝国警察から受け取った事件ファイルにじっと目を通している。"), false);
            notifyBgCheck();
        }
    }

    void triggerReceptionTopic(int index) {
        if (index == 2 && !unlockedVictoriaTopic) {
            currentSpeaker = L3(L"루시엔", L"Lucien", L"ルシエン");
            curActiveChar = CHAR_LUCIEN;
            currentExpression = EXPR_THINKING;
            setDialogue(L3(
                L"정원에서 빅토리아 양을 먼저 만나보고 오게.",
                L"Go meet Lady Victoria in the garden first.",
                L"まずは庭園でヴィクトリア嬢に会ってきてくれ。"), false);
            showNotice(L3(L"잠긴 질문", L"Locked Topic", L"未解放の質問"),
                       L3(L"정원을 먼저 방문하세요.", L"Visit the garden first.", L"先に庭園を訪れてください。"), false);
            return;
        }
        if (index == 4 && !unlockedChamberlainTopic) {
            currentSpeaker = L3(L"루시엔", L"Lucien", L"ルシエン");
            curActiveChar = CHAR_LUCIEN;
            currentExpression = EXPR_THINKING;
            setDialogue(L3(
                L"하인들의 침소에서 발레리아 여사와 이야기를 나누고 오게.",
                L"Speak with Madam Valeria in the servants' quarters first.",
                L"使用人部屋でヴァレリア女史と話をしてきてくれ。"), false);
            showNotice(L3(L"잠긴 질문", L"Locked Topic", L"未解放の質問"),
                       L3(L"하인들의 침소 '아서 각하에 대해서'를 확인하세요.", L"Ask Valeria 'About Lord Arthur' first.", L"使用人部屋「アーサー閣下について」を先に確認してください。"), false);
            return;
        }

        topicDoneReception[index] = true;
        bool lost = false;
        std::vector<ScriptLine> seq = getReceptionTopicSequence(index, lost, g_lang);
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
                currentSpeaker = L3(L"나레이션", L"Narration", L"ナレーション");
                currentExpression = EXPR_THINKING;
                setDialogue(L3(
                    L"오후 5시 추리 세션이 해금되었습니다. 남은 단서를 더 조사하거나 [6] 오후 5시 AI 추리 시작을 선택하세요.",
                    L"The 5:00 PM deduction is now unlocked. Gather more clues or pick [6] Start 5:00 PM Deduction.",
                    L"午後5時の推理が解放されました。残りの手がかりを調べるか、[6] 午後5時の推理開始を選んでください。"), false);
                showNotice(L3(L"추리 해금", L"Deduction Unlocked", L"推理解放"),
                           L3(L"언제든 오후 5시 추리를 시작할 수 있습니다.", L"You can start the 5:00 PM deduction anytime.", L"いつでも午後5時の推理を始められます。"), false);
            } else {
                currentLocation = LOC_RECEPTION;
                currentMode = MODE_RECEPTION_MENU;
                curLeftChar = CHAR_LUCIEN;
                curRightChar = CHAR_PROTAGONIST;
                curActiveChar = CHAR_NONE;
                currentSpeaker = L3(L"나레이션", L"Narration", L"ナレーション");
                currentExpression = EXPR_IDLE;
                setDialogue(L3(
                    L"루시엔 씨는 제국 경찰에게서 받은 사건 파일을 유심히 읽고 있다.",
                    L"Lucien is carefully reading through the case files handed over by the Imperial Police.",
                    L"ルシエンは帝国警察から受け取った事件ファイルにじっと目を通している。"), false);
            }
            notifyBgCheck();
        });
    }

    void triggerServantsTopic(int index) {
        topicDoneServants[index] = true;
        bool unlockChamberlain = false;
        std::vector<ScriptLine> seq = getServantsTopicSequence(index, unlockChamberlain, g_lang);
        if (unlockChamberlain && !unlockedChamberlainTopic) {
            unlockedChamberlainTopic = true;
        }
        startSequence(seq, [this, unlockChamberlain]() {
            explicitBg = BG_AUTO;
            currentLocation = LOC_SERVANTS;
            currentMode = MODE_SERVANTS_MENU;
            curLeftChar = CHAR_PROTAGONIST;
            curRightChar = CHAR_VALERIA;
            curActiveChar = CHAR_VALERIA;
            currentSpeaker = L3(L"발레리아", L"Valeria", L"ヴァレリア");
            currentExpression = EXPR_IDLE;
            setDialogue(L3(
                L"어찌 됐든 궁금한 사항이 있다면 다른 하인들한테 묻지 말고 저에게 질문해 주십시오.",
                L"In any case, if you have questions, ask me directly rather than the other servants.",
                L"いずれにせよ、お聞きになりたいことがあるなら他の使用人ではなく直接私にお尋ねください。"), false);
            if (unlockChamberlain) {
                showNotice(L3(L"새 질문 해금", L"Topic Unlocked", L"質問解放"),
                           L3(L"응접실 · 앤드루 체임벌린에 대해서", L"Drawing Room · Andrew Chamberlain", L"応接室・チェンバレンについて"), true);
            }
            notifyBgCheck();
        });
    }

    void triggerStudyExamine(int index) {
        examineTarget = index;
        studyExamined[index] = true;
        currentSpeaker = L3(L"나레이션", L"Narration", L"ナレーション");
        curActiveChar = CHAR_NONE;
        currentExpression = EXPR_IDLE;
        setDialogue(getStudyExamineDialogue(index, g_lang), true);
        notifyBgCheck();
    }

    void startAfternoonDeduction() {
        warmupAiModel();
        currentLocation = LOC_RECEPTION;
        explicitBg = BG_STUDY;
        startSequence(getAfternoonDeductionIntroSequence(g_lang), [this]() {
            enterDeductionStep(deductionStep);
        });
        notifyBgCheck();
    }

    void enterDeductionStep(int step) {
        deductionStep = step;
        if (step >= 3) {
            startSequence(getDay1EpilogueSequence(g_lang), [this]() {
                currentMode = MODE_DAY1_COMPLETE;
                explicitBg = BG_MANSION_GATE;
                notifyBgCheck();
            });
            return;
        }

        auto leadIn = getDeductionTopicLeadInSequence(step, g_lang);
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
        currentSpeaker = L3(L"루시엔", L"Lucien", L"ルシエン");
        curLeftChar = CHAR_LUCIEN;
        curRightChar = CHAR_PROTAGONIST;
        curActiveChar = CHAR_LUCIEN;
        currentExpression = EXPR_THINKING;
        setDialogue(getDeductionTopicPromptText(deductionStep, g_lang), true);
        updateDeductionEditVisibility();
        notifyBgCheck();
    }

    void triggerDeductionHint() {
        if (deductionStep >= 3) return;
        deductionHintGiven[deductionStep] = true;
        currentSpeaker = L3(L"루시엔", L"Lucien", L"ルシエン");
        curActiveChar = CHAR_LUCIEN;
        currentExpression = EXPR_THINKING;
        setDialogue(getDeductionHintText(deductionStep, g_lang), true);
    }

    void onDeductionPassed(const std::wstring& aiFeedback) {
        deductionCleared[deductionStep] = true;
        g_audio.playObjection();
        int nextStep = deductionStep + 1;
        startSequence(getDeductionPassSequence(deductionStep, aiFeedback, g_lang), [this, nextStep]() {
            enterDeductionStep(nextStep);
        });
    }

    void onDeductionFailed(const std::wstring& aiFeedback) {
        currentSpeaker = L3(L"루시엔", L"Lucien", L"ルシエン");
        curActiveChar = CHAR_LUCIEN;
        currentExpression = EXPR_THINKING;
        setDialogue(getDeductionFailDialogue(deductionStep, aiFeedback, g_lang), true);
    }

    void startAsyncDeductionEvaluation(HWND hWnd, const std::wstring& userInput) {
        if (isDeductionEvaluating) return;
        isDeductionEvaluating = true;
        deductionThinkTick = 0;
        currentSpeaker = L3(L"루시엔", L"Lucien", L"ルシエン");
        curActiveChar = CHAR_LUCIEN;
        currentExpression = EXPR_THINKING;
        {
            std::lock_guard<std::mutex> lock(dialogueMutex);
            fullDialogueText = L3(
                L"음... 자네의 가설을 꼼꼼히 따져보겠네. 잠시만 기다리게.",
                L"Hmm... let me examine your theory carefully. Give me a moment.",
                L"ふむ……君の仮説をじっくり検討させてもらおう。少し待っていてくれ。");
            displayedDialogueText = fullDialogueText;
            isTyping = false;
        }
        if (g_hwndDeductionEdit) ShowWindow(g_hwndDeductionEdit, SW_HIDE);
        InvalidateRect(hWnd, NULL, FALSE);
        evaluateDeductionAsync(hWnd, deductionStep, userInput, g_lang);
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

HWND g_hMainWindow = NULL;
HWND g_hwndDeductionEdit = NULL;
static WNDPROC g_oldEditProc = NULL;

// ============================================================================
// Dark Windows Title Bar Helper
// ============================================================================
static void enableDarkTitleBar(HWND hWnd) {
    HMODULE hDwm = LoadLibraryW(L"dwmapi.dll");
    if (!hDwm) return;
    typedef HRESULT (WINAPI *DwmSetAttrFn)(HWND, DWORD, LPCVOID, DWORD);
    auto fn = (DwmSetAttrFn)GetProcAddress(hDwm, "DwmSetWindowAttribute");
    if (fn) {
        BOOL dark = TRUE;
        if (FAILED(fn(hWnd, 20, &dark, sizeof(dark)))) {
            fn(hWnd, 19, &dark, sizeof(dark));
        }
    }
    FreeLibrary(hDwm);
}

// ============================================================================
// Graphics Primitives
// ============================================================================
void addRoundRect(GraphicsPath& path, int x, int y, int w, int h, int r) {
    int d = r * 2;
    if (d > w) d = w;
    if (d > h) d = h;
    if (d <= 0) {
        path.AddRectangle(Rect(x, y, w, h));
        return;
    }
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

void fillRoundRectGrad(Graphics& g, int x, int y, int w, int h, int r, Color topC, Color botC) {
    GraphicsPath path;
    addRoundRect(path, x, y, w, h, r);
    LinearGradientBrush lb(Point(x, y), Point(x, y + h), topC, botC);
    g.FillPath(&lb, &path);
}

void drawRoundRectBorder(Graphics& g, int x, int y, int w, int h, int r, Color stroke, float width = 1.0f) {
    GraphicsPath path;
    addRoundRect(path, x, y, w, h, r);
    Pen p(stroke, width);
    g.DrawPath(&p, &path);
}

void drawRoundRectBrassBorder(Graphics& g, int x, int y, int w, int h, int r, Color topC, Color botC, float width = 1.4f) {
    GraphicsPath path;
    addRoundRect(path, x, y, w, h, r);
    LinearGradientBrush lb(Point(x, y), Point(x, y + h), topC, botC);
    Pen p(&lb, width);
    g.DrawPath(&p, &path);
}

void drawDiamond(Graphics& g, int cx, int cy, int r, Color c) {
    Point pts[4] = { Point(cx, cy - r), Point(cx + r, cy), Point(cx, cy + r), Point(cx - r, cy) };
    SolidBrush b(c);
    g.FillPolygon(&b, pts, 4);
}

void drawOrnamentalRule(Graphics& g, int x1, int x2, int y, Color lineC, Color diamondC) {
    Pen p(lineC, 1.0f);
    int mid = (x1 + x2) / 2;
    g.DrawLine(&p, x1, y, mid - 8, y);
    g.DrawLine(&p, mid + 8, y, x2, y);
    drawDiamond(g, mid, y, 4, diamondC);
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

void drawRadialGlow(Graphics& g, int cx, int cy, int rx, int ry, Color centerClr) {
    GraphicsPath path;
    path.AddEllipse(cx - rx, cy - ry, rx * 2, ry * 2);
    PathGradientBrush pgb(&path);
    pgb.SetCenterColor(centerClr);
    Color surround(0, centerClr.GetR(), centerClr.GetG(), centerClr.GetB());
    int cnt = 1;
    pgb.SetSurroundColors(&surround, &cnt);
    g.FillPath(&pgb, &path);
}

void drawTextCentered(Graphics& g, const std::wstring& s, const Gdiplus::Font& f, const RectF& r, Color c) {
    StringFormat sf;
    sf.SetAlignment(StringAlignmentCenter);
    sf.SetLineAlignment(StringAlignmentCenter);
    SolidBrush b(c);
    g.DrawString(s.c_str(), -1, &f, r, &sf, &b);
}

void drawTextLeft(Graphics& g, const std::wstring& s, const Gdiplus::Font& f, const RectF& r, Color c) {
    StringFormat sf;
    sf.SetAlignment(StringAlignmentNear);
    sf.SetLineAlignment(StringAlignmentCenter);
    sf.SetTrimming(StringTrimmingEllipsisCharacter);
    SolidBrush b(c);
    g.DrawString(s.c_str(), -1, &f, r, &sf, &b);
}

void drawTextPt(Graphics& g, const std::wstring& s, const Gdiplus::Font& f, float x, float y, Color c) {
    SolidBrush b(c);
    g.DrawString(s.c_str(), -1, &f, PointF(x, y), &b);
}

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

void drawImageCoverRounded(Graphics& g, Image* img, int x, int y, int w, int h, int r) {
    GraphicsState st = g.Save();
    GraphicsPath clip;
    addRoundRect(clip, x, y, w, h, r);
    g.SetClip(&clip, CombineModeIntersect);
    drawImageCover(g, img, x, y, w, h, 1.0f);
    g.Restore(st);
}

void drawSpriteFocused(Graphics& g, Image* img, int x, int y, int w, int h, bool flipX, float focus) {
    if (!img) return;
    int iw = (int)img->GetWidth();
    int ih = (int)img->GetHeight();

    float bright = 0.50f + 0.50f * focus;
    float alpha = 0.86f + 0.14f * focus;
    ImageAttributes attr;
    ColorMatrix cm = {
        bright, 0.0f,   0.0f,   0.0f,  0.0f,
        0.0f,   bright, 0.0f,   0.0f,  0.0f,
        0.0f,   0.0f,   bright * (0.98f + 0.02f * focus), 0.0f, 0.0f,
        0.0f,   0.0f,   0.0f,   alpha, 0.0f,
        0.0f,   0.0f,   0.0f,   0.0f,  1.0f
    };
    attr.SetColorMatrix(&cm, ColorMatrixFlagsDefault, ColorAdjustTypeBitmap);

    if (flipX) {
        Point destPts[3] = { Point(x + w, y), Point(x, y), Point(x + w, y + h) };
        g.DrawImage(img, destPts, 3, 0, 0, iw, ih, UnitPixel, &attr);
    } else {
        Rect dest(x, y, w, h);
        g.DrawImage(img, dest, 0, 0, iw, ih, UnitPixel, &attr);
    }
}

void drawVictorianSurface(Graphics& g, int x, int y, int w, int h, int r, Color topC, Color botC, bool showFlourish) {
    // Soft ambient shadow
    fillRoundRect(g, x + 2, y + 6, w, h, r, Color(95, 0, 0, 0));
    // Vertical velvet gradient
    fillRoundRectGrad(g, x, y, w, h, r, topC, botC);
    // Subtle top specular highlight
    Pen spec(Color(55, 255, 232, 168), 1.0f);
    g.DrawLine(&spec, x + r, y + 1, x + w - r, y + 1);
    // Outer brass gradient border
    drawRoundRectBrassBorder(g, x, y, w, h, r, Color(235, 224, 186, 102), Color(190, 134, 98, 44), 1.5f);
    // Delicate inner hairline
    drawRoundRectBorder(g, x + 5, y + 5, w - 10, h - 10, std::max(2, r - 3), Color(62, 222, 188, 98), 1.0f);
    if (showFlourish) {
        Color fc(185, 232, 198, 110);
        drawCornerFlourish(g, x + 10, y + 10, 12, 0, fc);
        drawCornerFlourish(g, x + w - 10, y + 10, 12, 1, fc);
        drawCornerFlourish(g, x + 10, y + h - 10, 12, 2, fc);
        drawCornerFlourish(g, x + w - 10, y + h - 10, 12, 3, fc);
    }
}

void drawButton(Graphics& g, const UiRect& r, const wchar_t* label, bool hovered, bool primary, bool disabled, Gdiplus::Font& font) {
    int dx = (hovered && !disabled) ? 0 : 0;
    Color topC, botC, bdrT, bdrB, txtC;
    if (disabled) {
        topC = Color(150, 26, 22, 28);
        botC = Color(150, 18, 16, 22);
        bdrT = Color(85, 112, 104, 98);
        bdrB = Color(75, 86, 80, 76);
        txtC = Color(140, 160, 152, 144);
    } else if (primary) {
        topC = hovered ? Color(248, 118, 84, 38) : Color(240, 84, 58, 28);
        botC = hovered ? Color(248, 78, 52, 24)  : Color(240, 52, 35, 18);
        bdrT = hovered ? Color(255, 250, 224, 145) : Color(240, 228, 188, 98);
        bdrB = Color(220, 152, 112, 46);
        txtC = Color(255, 255, 246, 220);
    } else {
        topC = hovered ? Color(238, 58, 46, 56) : Color(215, 32, 26, 36);
        botC = hovered ? Color(238, 38, 30, 40) : Color(215, 20, 16, 24);
        bdrT = hovered ? Color(245, 232, 198, 110) : Color(145, 186, 152, 78);
        bdrB = Color(115, 120, 94, 48);
        txtC = hovered ? Color(255, 255, 250, 238) : Color(235, 232, 222, 206);
    }
    fillRoundRectGrad(g, r.x + dx, r.y, r.w, r.h, 7, topC, botC);
    if (hovered && !disabled) {
        Pen glow(Color(75, 255, 226, 140), 1.0f);
        g.DrawLine(&glow, r.x + 8, r.y + 1, r.x + r.w - 8, r.y + 1);
    }
    drawRoundRectBrassBorder(g, r.x + dx, r.y, r.w, r.h, 7, bdrT, bdrB, hovered && !disabled ? 1.5f : 1.0f);
    drawTextCentered(g, label, font, RectF((REAL)(r.x + dx), (REAL)r.y, (REAL)r.w, (REAL)r.h), txtC);
}

void drawCloseButton(Graphics& g, const UiRect& r, bool hovered, Gdiplus::Font& font) {
    Color topC = hovered ? Color(248, 148, 50, 58) : Color(220, 88, 32, 38);
    Color botC = hovered ? Color(248, 102, 34, 42) : Color(220, 58, 22, 26);
    Color bdrT = hovered ? Color(255, 242, 148, 152) : Color(190, 196, 98, 104);
    fillRoundRectGrad(g, r.x, r.y, r.w, r.h, 7, topC, botC);
    drawRoundRectBrassBorder(g, r.x, r.y, r.w, r.h, 7, bdrT, Color(150, 128, 54, 58), hovered ? 1.4f : 1.0f);
    drawTextCentered(g, L3(L"닫기  Esc", L"Close  Esc", L"閉じる  Esc"), font, RectF((REAL)r.x, (REAL)r.y, (REAL)r.w, (REAL)r.h), Color(255, 250, 236, 234));
}

Color getSpeakerAccent(const std::wstring& speaker) {
    if (speaker == L"루시엔" || speaker == L"Lucien" || speaker == L"ルシエン") return Color(255, 222, 182, 78);
    if (speaker == L"나" || speaker == L"Me" || speaker == L"僕") return Color(255, 96, 148, 212);
    if (speaker == L"켈러 경감" || speaker == L"Inspector Keller" || speaker == L"ケラー警部") return Color(255, 214, 128, 66);
    if (speaker == L"발레리아" || speaker == L"Valeria" || speaker == L"ヴァレリア") return Color(255, 178, 108, 192);
    if (speaker == L"빅토리아" || speaker == L"Victoria" || speaker == L"ヴィクトリア") return Color(255, 224, 118, 148);
    if (speaker == L"윌리엄" || speaker == L"William" || speaker == L"ウィリアム") return Color(255, 82, 178, 140);
    if (isSystemSpeaker(speaker)) return Color(255, 214, 96, 86);
    return Color(255, 168, 160, 148);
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

void drawCharacterPortrait(Graphics& g, CharacterId id, YakumoExpression expr, bool onLeft, float focus, bool tightForChoices) {
    if (id == CHAR_NONE) return;

    int charH = tightForChoices ? 500 : 540;
    bool flipX = (id == CHAR_LUCIEN) ? !onLeft : onLeft;

    Bitmap* bright = g_game.getCachedSprite(id, expr, flipX, false, charH);
    if (!bright) return;

    int charW = (int)bright->GetWidth();
    int lift = (int)(-10.0f * focus);
    int margin = tightForChoices ? 24 : 58;
    int x = onLeft ? margin : (VIEW_W - margin - charW);
    int y = VIEW_H - charH + 30 + lift;

    if (focus > 0.35f && g_game.imgWarmGlow) {
        g.DrawImage(g_game.imgWarmGlow.get(), x + charW / 2 - 230, y + charH / 3 - 230);
    }

    if (focus >= 0.98f) {
        g.DrawImage(bright, x, y);
    } else if (focus <= 0.02f) {
        Bitmap* dim = g_game.getCachedSprite(id, expr, flipX, true, charH);
        g.DrawImage(dim ? dim : bright, x, y);
    } else {
        Bitmap* dim = g_game.getCachedSprite(id, expr, flipX, true, charH);
        if (dim) g.DrawImage(dim, x, y);
        ImageAttributes attr;
        ColorMatrix cm = {
            1, 0, 0, 0, 0,
            0, 1, 0, 0, 0,
            0, 0, 1, 0, 0,
            0, 0, 0, focus, 0,
            0, 0, 0, 0, 1
        };
        attr.SetColorMatrix(&cm, ColorMatrixFlagsDefault, ColorAdjustTypeBitmap);
        g.DrawImage(bright, Rect(x, y, charW, charH), 0, 0, charW, charH, UnitPixel, &attr);
    }
}

// ============================================================================
// Dynamic Layout Calculations
// ============================================================================
struct TopHudButtons {
    UiRect bar, move, backlog, record, save, mute, lang;
};

TopHudButtons getTopHudButtons() {
    TopHudButtons b;
    int h = 32, y = 9;
    int curX = VIEW_W - 22;
    b.lang    = { curX - 48,  y, 48,  h }; curX = b.lang.x - 2;
    b.mute    = { curX - 82,  y, 82,  h }; curX = b.mute.x - 2;
    b.save    = { curX - 76,  y, 76,  h }; curX = b.save.x - 2;
    b.record  = { curX - 102, y, 102, h }; curX = b.record.x - 2;
    b.backlog = { curX - 72,  y, 72,  h }; curX = b.backlog.x - 2;
    b.move    = { curX - 106, y, 106, h };
    int leftEdge = g_game.isDetectivePart() ? b.move.x : b.backlog.x;
    b.bar = { leftEdge - 6, y - 2, (b.lang.x + b.lang.w + 6) - (leftEdge - 6), h + 4 };
    return b;
}

UiRect getTitleLangRect(int idx) {
    int w = 86, h = 32, gap = 4;
    int totalW = w * 3 + gap * 2;
    int startX = VIEW_W - 28 - totalW;
    return { startX + idx * (w + gap), 24, w, h };
}

struct ChoiceEntry {
    std::wstring key;
    std::wstring label;
    std::wstring badge;
    std::wstring hint;
    Color badgeColor;
    bool done = false;
    bool locked = false;
    bool highlight = false;
    bool isNav = false;
    int actionId = 0;
};

std::vector<ChoiceEntry> buildCurrentChoices() {
    std::vector<ChoiceEntry> list;
    const wchar_t* lblDone = L3(L"✓ 완료", L"✓ Done", L"✓ 完了");
    const wchar_t* lblChk  = L3(L"✓ 확인", L"✓ Done", L"✓ 確認");
    const wchar_t* lblLock = L3(L"잠김", L"Locked", L"未解放");
    const wchar_t* lblNav  = L3(L"다른 장소로 이동", L"Move to Another Location", L"別の場所へ移動");

    if (g_game.currentMode == MODE_RECEPTION_MENU) {
        list.push_back({ L"1", L3(L"서류의 내용은 어떤가요?", L"What's in the case files?", L"書類の内容はどうですか？"), g_game.topicDoneReception[0] ? lblDone : L"", L"", Theme::Emerald(), g_game.topicDoneReception[0], false, false, false, 0 });
        list.push_back({ L"2", L3(L"켈러 경감과 아는 사이신가요?", L"Do you know Inspector Keller?", L"ケラー警部とお知り合いですか？"), g_game.topicDoneReception[1] ? lblDone : L"", L"", Theme::Emerald(), g_game.topicDoneReception[1], false, false, false, 1 });
        list.push_back({ L"3", L3(L"빅토리아 양에 대해서", L"About Lady Victoria", L"ヴィクトリア嬢について"),
            !g_game.unlockedVictoriaTopic ? lblLock : (g_game.topicDoneReception[2] ? lblDone : L"NEW"),
            !g_game.unlockedVictoriaTopic ? L3(L"정원 방문 필요", L"Visit the Garden first", L"先に庭園を訪問") : L"",
            !g_game.unlockedVictoriaTopic ? Theme::Muted() : (g_game.topicDoneReception[2] ? Theme::Emerald() : Theme::Amber()),
            g_game.topicDoneReception[2], !g_game.unlockedVictoriaTopic, false, false, 2 });
        list.push_back({ L"4", L3(L"베네딕트 씨에 대해서", L"About Mr. Benedict", L"ベネディクト氏について"), g_game.topicDoneReception[3] ? lblDone : L"", L"", Theme::Emerald(), g_game.topicDoneReception[3], false, false, false, 3 });
        list.push_back({ L"5", L3(L"앤드루 체임벌린에 대해서", L"About Andrew Chamberlain", L"アンドリュー・チェンバレンについて"),
            !g_game.unlockedChamberlainTopic ? lblLock : (g_game.topicDoneReception[4] ? lblDone : L"NEW"),
            !g_game.unlockedChamberlainTopic ? L3(L"하인 침소 탐문 필요", L"Ask Valeria in Quarters first", L"先に使用人部屋で聴取") : L"",
            !g_game.unlockedChamberlainTopic ? Theme::Muted() : (g_game.topicDoneReception[4] ? Theme::Emerald() : Theme::Amber()),
            g_game.topicDoneReception[4], !g_game.unlockedChamberlainTopic, false, false, 4 });
        if (g_game.discussedChamberlain && g_game.deductionStep < 3) {
            list.push_back({ L"6", L3(L"오후 5시 AI 추리 시작", L"Start 5:00 PM Deduction", L"午後5時のAI推理を始める"), L3(L"추리", L"Go", L"推理"), L"", Theme::BrassLight(), false, false, true, false, 10 });
        }
        list.push_back({ L"M", lblNav, L"", L"", Theme::BrassMid(), false, false, false, true, 99 });
    } else if (g_game.currentMode == MODE_SERVANTS_MENU) {
        list.push_back({ L"1", L3(L"오늘 사건에 대해서", L"About today's incident", L"今日の事件について"), g_game.topicDoneServants[0] ? lblDone : L"", L"", Theme::Emerald(), g_game.topicDoneServants[0], false, false, false, 0 });
        list.push_back({ L"2", L3(L"경찰을 믿지 않는 이유", L"Why distrust the police?", L"警察を信用しない理由"), g_game.topicDoneServants[1] ? lblDone : L"", L"", Theme::Emerald(), g_game.topicDoneServants[1], false, false, false, 1 });
        list.push_back({ L"3", L3(L"사건 신고의 경위", L"How the crime was reported", L"事件通報の経緯"), g_game.topicDoneServants[2] ? lblDone : L"", L"", Theme::Emerald(), g_game.topicDoneServants[2], false, false, false, 2 });
        list.push_back({ L"4", L3(L"아서 각하에 대해서", L"About Lord Arthur", L"アーサー閣下について"), g_game.topicDoneServants[3] ? lblDone : L"", L"", Theme::Emerald(), g_game.topicDoneServants[3], false, false, false, 3 });
        list.push_back({ L"M", lblNav, L"", L"", Theme::BrassMid(), false, false, false, true, 99 });
    } else if (g_game.currentMode == MODE_STUDY_MENU) {
        list.push_back({ L"1", L3(L"아서 각하의 초상화 조사", L"Examine Lord Arthur's portrait", L"アーサー閣下の肖像画を調べる"), g_game.studyExamined[0] ? lblChk : L"", L"", Theme::Emerald(), g_game.studyExamined[0], false, false, false, 0 });
        list.push_back({ L"2", L3(L"마스킹 테이프 조사", L"Examine the masking tape", L"マスキングテープを調べる"), g_game.studyExamined[1] ? lblChk : L"", L"", Theme::Emerald(), g_game.studyExamined[1], false, false, false, 1 });
        list.push_back({ L"3", L3(L"서재 출입문 조사", L"Examine the study door", L"書斎の扉を調べる"), g_game.studyExamined[2] ? lblChk : L"", L"", Theme::Emerald(), g_game.studyExamined[2], false, false, false, 2 });
        list.push_back({ L"4", L3(L"대형 창문 조사", L"Examine the large window", L"大きな窓を調べる"), g_game.studyExamined[3] ? lblChk : L"", L"", Theme::Emerald(), g_game.studyExamined[3], false, false, false, 3 });
        list.push_back({ L"M", lblNav, L"", L"", Theme::BrassMid(), false, false, false, true, 99 });
    }
    return list;
}

UiRect getChoiceRect(int idx, int total) {
    int cw = 432;
    int ch = 44;
    int gap = 7;
    int headerH = 38;
    int navExtra = (idx == total - 1) ? 10 : 0;
    int panelH = headerH + 14 + total * ch + (total - 1) * gap + 10 + 16;
    int panelTop = 76 + (414 - panelH) / 2;
    if (panelTop < 64) panelTop = 64;
    int cx = (VIEW_W - cw) / 2;
    return { cx, panelTop + headerH + 12 + idx * (ch + gap) + navExtra, cw, ch };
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
    if (g_game.currentMode == MODE_RECEPTION_MENU) g_game.triggerReceptionTopic(actionId);
    else if (g_game.currentMode == MODE_SERVANTS_MENU) g_game.triggerServantsTopic(actionId);
    else if (g_game.currentMode == MODE_STUDY_MENU) g_game.triggerStudyExamine(actionId);
}

void triggerSubmitDeduction(HWND hWnd) {
    if (!g_hwndDeductionEdit || g_game.isDeductionEvaluating) return;
    wchar_t buf[1024] = { 0 };
    GetWindowTextW(g_hwndDeductionEdit, buf, 1023);
    std::wstring inputStr(buf);
    while (!inputStr.empty() && (inputStr.front() == L' ' || inputStr.front() == L'\t' || inputStr.front() == L'\r' || inputStr.front() == L'\n')) inputStr.erase(0, 1);
    while (!inputStr.empty() && (inputStr.back() == L' ' || inputStr.back() == L'\t' || inputStr.back() == L'\r' || inputStr.back() == L'\n')) inputStr.pop_back();

    if (inputStr.empty()) {
        g_game.showNotice(L3(L"추리 미입력", L"Empty Input", L"未入力"), L3(L"입력란에 추리 내용을 작성한 뒤 제출하세요.", L"Type your deduction before submitting.", L"推理の内容を入力してから提出してください。"), false, 70);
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
    if (msg == WM_CHAR && wParam == VK_RETURN) return 0;
    return CallWindowProc(g_oldEditProc, hWnd, msg, wParam, lParam);
}

// ============================================================================
// Screen Renderers
// ============================================================================
void renderTitleScreen(Graphics& g) {
    // 배경 + 사전 캐시된 1280x720 비트맵 1:1 고속 복사
    if (g_game.imgBgOffice) g.DrawImage(g_game.imgBgOffice.get(), 0, 0);

    // 좌측 텍스트 영역을 선명하게 띄우는 다단계 비네트
    LinearGradientBrush leftGrad(Point(0, 0), Point(760, 0), Color(246, 10, 8, 13), Color(40, 10, 8, 13));
    g.FillRectangle(&leftGrad, 0, 0, 760, VIEW_H);
    LinearGradientBrush botGrad(Point(0, VIEW_H - 180), Point(0, VIEW_H), Color(0, 8, 7, 11), Color(210, 8, 7, 11));
    g.FillRectangle(&botGrad, 0, VIEW_H - 180, VIEW_W, 180);
    LinearGradientBrush topGrad(Point(0, 0), Point(0, 90), Color(120, 8, 7, 11), Color(0, 8, 7, 11));
    g.FillRectangle(&topGrad, 0, 0, VIEW_W, 90);

    // 루시엔 뒤 따뜻한 램프 글로우 + 캐시된 스프라이트 (찻잔이 안쪽을 향함)
    Bitmap* lucien = g_game.getCachedSprite(CHAR_LUCIEN, EXPR_SMUG, false, false, 640);
    if (lucien) {
        int cw = (int)lucien->GetWidth();
        int ch = (int)lucien->GetHeight();
        int lx = VIEW_W - cw - 62;
        int ly = VIEW_H - ch + 28;
        if (g_game.imgWarmGlow) g.DrawImage(g_game.imgWarmGlow.get(), lx + cw / 2 - 230, ly + 220 - 230);
        g.DrawImage(lucien, lx, ly);
    }

    // 타이틀 로고 락업
    Gdiplus::Font fEyebrow(L"Georgia", 12, FontStyleBold, UnitPixel);
    Gdiplus::Font fTitleEn(L"Georgia", 50, FontStyleBold, UnitPixel);
    Gdiplus::Font fTitleKr(getSerifFontName(), 28, FontStyleBold, UnitPixel);
    Gdiplus::Font fEp(getSansFontName(), 14, FontStyleBold, UnitPixel);
    Gdiplus::Font fBtn(getSansFontName(), 15, FontStyleBold, UnitPixel);
    Gdiplus::Font fKey(L"Georgia", 12, FontStyleBold, UnitPixel);
    Gdiplus::Font fCopy(L"Georgia", 11, FontStyleRegular, UnitPixel);

    drawTextPt(g, L"VICTORIAN  DETECTIVE  MYSTERY", fEyebrow, 88, 112, Color(230, 212, 178, 102));

    // 영문 타이틀 그림자 + 그라데이션 금박
    drawTextPt(g, L"ARMCHAIR DETECTIVE", fTitleEn, 90, 144, Color(210, 0, 0, 0));
    {
        LinearGradientBrush goldBrush(Point(88, 140), Point(88, 196), Color(255, 252, 228, 152), Color(255, 192, 146, 62));
        g.DrawString(L"ARMCHAIR DETECTIVE", -1, &fTitleEn, PointF(88, 141), &goldBrush);
    }

    // 한글 타이틀
    drawTextPt(g, L3(L"안락의자 탐정 루시엔", L"Lucien's Casebook", L"安楽椅子探偵ルシエン"), fTitleKr, 90, 208, Theme::Parchment());

    drawOrnamentalRule(g, 88, 496, 258, Color(165, 206, 170, 82), Theme::BrassLight());

    // 에피소드 배지
    fillRoundRect(g, 88, 274, 344, 32, 6, Color(180, 28, 20, 24));
    drawRoundRectBorder(g, 88, 274, 344, 32, 6, Color(130, 206, 170, 82), 1.0f);
    drawTextCentered(g, L3(L"제1화  ·  서비톤 백작 저택 밀실 살인사건", L"Ep. 1 · Murder at Surbiton Manor", L"第1話・サービトン伯爵邸 密室殺人事件"), fEp, RectF(88, 274, 344, 32), Color(240, 232, 204, 134));

    // 메뉴 버튼 4개 (좌측 액센트 바 + 우측 단축키)
    bool hasSave = g_game.hasAnySave();
    const wchar_t* labels[4] = {
        L3(L"처음부터 시작", L"New Game", L"はじめから"),
        hasSave ? L3(L"이어하기 (불러오기)", L"Continue (Load)", L"つづきから") : L3(L"이어하기 (기록 없음)", L"Continue (No Save)", L"つづきから (なし)"),
        L3(L"수사 수첩 보기", L"Casebook", L"捜査手帳"),
        L3(L"게임 종료", L"Quit", L"終了")
    };
    const wchar_t* keys[4] = { L"1", L"2", L"3", L"4" };

    for (int i = 0; i < 4; ++i) {
        bool hov = (g_hoverId == 200 + i);
        bool dim = (i == 1 && !hasSave);
        int nudge = (hov && !dim) ? 5 : 0;
        UiRect r = { 88 + nudge, 354 + i * 62, 344, 48 };
        bool primary = (i == 0);

        Color topC = primary ? (hov ? Color(248, 120, 86, 40) : Color(235, 82, 56, 28))
                             : (hov && !dim ? Color(238, 52, 42, 54) : Color(200, 22, 18, 26));
        Color botC = primary ? (hov ? Color(248, 76, 50, 24) : Color(235, 50, 34, 18))
                             : (hov && !dim ? Color(238, 34, 28, 38) : Color(200, 14, 12, 18));
        Color bdr = dim ? Color(70, 108, 100, 96) : (primary || hov ? Color(240, 234, 196, 108) : Color(125, 178, 148, 78));

        fillRoundRectGrad(g, r.x, r.y, r.w, r.h, 7, topC, botC);
        drawRoundRectBorder(g, r.x, r.y, r.w, r.h, 7, bdr, (hov && !dim) ? 1.4f : 1.0f);

        // 좌측 액센트 바
        int barH = (hov && !dim) ? (r.h - 14) : 18;
        int barY = r.y + (r.h - barH) / 2;
        Color barC = dim ? Color(70, 120, 110, 100) : (i == 3 ? Color(220, 198, 92, 98) : Theme::BrassLight());
        fillRoundRect(g, r.x + 12, barY, 3, barH, 2, barC);

        Color txtC = dim ? Color(135, 156, 148, 140) : (primary ? Color(255, 255, 246, 220) : Theme::Parchment());
        drawTextLeft(g, labels[i], fBtn, RectF((REAL)(r.x + 28), (REAL)r.y, (REAL)(r.w - 72), (REAL)r.h), txtC);
        drawTextCentered(g, keys[i], fKey, RectF((REAL)(r.x + r.w - 40), (REAL)r.y, 28, (REAL)r.h), dim ? Color(90, 130, 122, 116) : Color(175, 208, 178, 116));
    }

    // 우상단 언어 선택기 (한국어 | English | 日本語)
    {
        Gdiplus::Font fLang(L"Segoe UI", 12, FontStyleBold, UnitPixel);
        const wchar_t* langLabels[3] = { L"한국어", L"English", L"日本語" };
        for (int li = 0; li < 3; ++li) {
            UiRect lr = getTitleLangRect(li);
            bool active = ((int)g_lang == li);
            bool hov = (g_hoverId == 220 + li);
            fillRoundRectGrad(g, lr.x, lr.y, lr.w, lr.h, 6,
                active ? Color(245, 92, 62, 30) : (hov ? Color(220, 52, 42, 54) : Color(185, 20, 17, 24)),
                active ? Color(245, 58, 38, 20) : Color(185, 14, 12, 18));
            drawRoundRectBorder(g, lr.x, lr.y, lr.w, lr.h, 6,
                active ? Theme::BrassLight() : (hov ? Color(220, 224, 188, 102) : Color(110, 172, 142, 74)),
                active ? 1.4f : 1.0f);
            Gdiplus::Font fL(li == 0 ? L"맑은 고딕" : (li == 2 ? L"Yu Gothic UI" : L"Segoe UI"), 12, FontStyleBold, UnitPixel);
            drawTextCentered(g, langLabels[li], fL, RectF((REAL)lr.x, (REAL)lr.y, (REAL)lr.w, (REAL)lr.h),
                active ? Color(255, 255, 246, 220) : Color(215, 212, 202, 186));
        }
    }

    drawTextPt(g, L"2129 Lonidia  ·  Lucien Detective Agency", fCopy, 88, 668, Color(165, 178, 162, 140));
}

void renderTopHud(Graphics& g) {
    // 얇고 세련된 상단 바 + 미세 브라스 헤어라인
    LinearGradientBrush topGrad(Point(0, 0), Point(0, 52), Color(225, 12, 10, 15), Color(130, 12, 10, 15));
    g.FillRectangle(&topGrad, 0, 0, VIEW_W, 50);
    Pen hair(Color(70, 212, 176, 86), 1.0f);
    g.DrawLine(&hair, 0, 50, VIEW_W, 50);

    // 좌측 장소 배지 (작은 등불 도트)
    Gdiplus::Font fLoc(getSansFontName(), 13, FontStyleBold, UnitPixel);
    std::wstring locText = g_game.getLocationDisplayName();
    RectF measured;
    g.MeasureString(locText.c_str(), -1, &fLoc, PointF(0, 0), &measured);
    int pillW = (int)measured.Width + 46;
    fillRoundRect(g, 22, 9, pillW, 32, 6, Color(200, 22, 18, 26));
    drawRoundRectBorder(g, 22, 9, pillW, 32, 6, Color(130, 204, 168, 76), 1.0f);
    SolidBrush dot(Theme::Amber());
    g.FillEllipse(&dot, 34, 21, 8, 8);
    drawTextLeft(g, locText, fLoc, RectF(48, 9, (REAL)(pillW - 30), 32), Theme::BrassLight());

    // 탐정 파트 단서 6-pip 트래커
    if (g_game.isEffectiveDetectivePart()) {
        int collected = g_game.countCollectedClues();
        int px = 22 + pillW + 10;
        int pw = (g_lang == LANG_EN) ? 158 : 148;
        fillRoundRect(g, px, 9, pw, 32, 6, Color(190, 18, 22, 22));
        drawRoundRectBorder(g, px, 9, pw, 32, 6, Color(115, 92, 186, 134), 1.0f);
        Gdiplus::Font fSm(getSansFontName(), 12, FontStyleBold, UnitPixel);
        drawTextPt(g, L3(L"단서", L"Clues", L"手掛"), fSm, (REAL)(px + 12), 16.0f, Color(235, 162, 226, 184));
        for (int i = 0; i < 6; ++i) {
            SolidBrush pb(i < collected ? Theme::Emerald() : Color(80, 120, 136, 126));
            g.FillEllipse(&pb, px + ((g_lang == LANG_EN) ? 54 : 46) + i * 11, 21, 7, 7);
        }
        drawTextPt(g, std::to_wstring(collected) + L"/6", fSm, (REAL)(px + ((g_lang == LANG_EN) ? 124 : 116)), 16.0f, Color(235, 192, 234, 208));
    }

    // 우측 통합 툴바
    TopHudButtons b = getTopHudButtons();
    fillRoundRect(g, b.bar.x, b.bar.y, b.bar.w, b.bar.h, 7, Color(195, 20, 17, 25));
    drawRoundRectBorder(g, b.bar.x, b.bar.y, b.bar.w, b.bar.h, 7, Color(105, 198, 162, 78), 1.0f);

    auto drawGhost = [&](const UiRect& r, const wchar_t* label, bool hov, bool highlight, bool mutedAlert) {
        if (hov) {
            fillRoundRect(g, r.x, r.y, r.w, r.h, 5, Color(220, 68, 52, 34));
        } else if (highlight) {
            fillRoundRect(g, r.x, r.y, r.w, r.h, 5, Color(145, 58, 42, 24));
        }
        Color tc = mutedAlert ? Color(240, 232, 138, 142) : (hov ? Color(255, 255, 246, 224) : (highlight ? Theme::BrassLight() : Color(230, 226, 216, 200)));
        Gdiplus::Font fBtn(getSansFontName(), 12, FontStyleBold, UnitPixel);
        drawTextCentered(g, label, fBtn, RectF((REAL)r.x, (REAL)r.y, (REAL)r.w, (REAL)r.h), tc);
    };

    if (g_game.isDetectivePart()) {
        drawGhost(b.move, L3(L"저택 이동 M", L"Move M", L"移動 M"), g_hoverId == 100, true, false);
        Pen sep(Color(55, 200, 170, 90), 1.0f);
        g.DrawLine(&sep, b.move.x + b.move.w + 1, b.bar.y + 8, b.move.x + b.move.w + 1, b.bar.y + b.bar.h - 8);
    }
    drawGhost(b.backlog, L3(L"기록 L", L"Log L", L"履歴 L"), g_hoverId == 101, false, false);
    drawGhost(b.record,  L3(L"수첩 C", L"Casebook C", L"手帳 C"), g_hoverId == 102, false, false);
    drawGhost(b.save,    L3(L"저장 S", L"Save S", L"保存 S"), g_hoverId == 103, false, false);
    drawGhost(b.mute,    g_audio.muted ? L3(L"음향 OFF", L"SFX OFF", L"音声 OFF") : L3(L"음향 ON", L"SFX ON", L"音声 ON"), g_hoverId == 104, false, g_audio.muted);
    Pen sepL(Color(55, 200, 170, 90), 1.0f);
    g.DrawLine(&sepL, b.lang.x - 1, b.bar.y + 8, b.lang.x - 1, b.bar.y + b.bar.h - 8);
    drawGhost(b.lang, getLangCode(g_lang), g_hoverId == 105, true, false);
}

static std::wstring stripDuplicateSpeakerPrefix(const std::wstring& speaker, const std::wstring& text) {
    if (speaker.empty()) return text;
    std::wstring p1 = speaker + L" : ";
    if (text.rfind(p1, 0) == 0) return text.substr(p1.length());
    std::wstring p2 = speaker + L": ";
    if (text.rfind(p2, 0) == 0) return text.substr(p2.length());
    std::wstring p3 = speaker + L" :";
    if (text.rfind(p3, 0) == 0) return text.substr(p3.length());
    return text;
}

void renderDialogueBox(Graphics& g, int boxX, int boxY, int boxW, int boxH, bool showFooterHint) {
    drawVictorianSurface(g, boxX, boxY, boxW, boxH, 10, Color(238, 24, 19, 27), Color(246, 12, 10, 15), true);

    bool isNarration = isNarrationSpeaker(g_game.currentSpeaker);
    std::wstring displayText;
    bool typing = false;
    {
        std::lock_guard<std::mutex> lock(g_game.dialogueMutex);
        displayText = g_game.displayedDialogueText;
        typing = g_game.isTyping;
    }
    displayText = stripDuplicateSpeakerPrefix(g_game.currentSpeaker, displayText);

    // 화자 명패 (바탕 세리프 + 캐릭터 액센트 바)
    if (!isNarration) {
        Gdiplus::Font fSpeaker(getSerifFontName(), 16, FontStyleBold, UnitPixel);
        RectF sm;
        g.MeasureString(g_game.currentSpeaker.c_str(), -1, &fSpeaker, PointF(0, 0), &sm);
        int tagW = (int)sm.Width + 46;
        if (tagW < 118) tagW = 118;
        int tagX = boxX + 26;
        int tagY = boxY - 22;
        int tagH = 36;

        Color accent = getSpeakerAccent(g_game.currentSpeaker);
        fillRoundRect(g, tagX + 2, tagY + 4, tagW, tagH, 7, Color(120, 0, 0, 0));
        fillRoundRectGrad(g, tagX, tagY, tagW, tagH, 7, Color(252, 34, 26, 36), Color(252, 18, 14, 20));
        drawRoundRectBorder(g, tagX, tagY, tagW, tagH, 7, accent, 1.6f);
        fillRoundRect(g, tagX + 9, tagY + 8, 4, tagH - 16, 2, accent);
        drawTextCentered(g, g_game.currentSpeaker, fSpeaker, RectF((REAL)(tagX + 8), (REAL)tagY, (REAL)(tagW - 8), (REAL)tagH), Theme::Parchment());
    }

    int textTop = isNarration ? (boxY + 26) : (boxY + 30);
    int textH = boxH - 54;
    Gdiplus::Font fBody(getSansFontName(), 20, isNarration ? FontStyleItalic : FontStyleRegular, UnitPixel);
    RectF rShadow((REAL)(boxX + 35), (REAL)(textTop + 1), (REAL)(boxW - 70), (REAL)textH);
    RectF rText((REAL)(boxX + 34), (REAL)textTop, (REAL)(boxW - 70), (REAL)textH);

    StringFormat sfBody;
    sfBody.SetLineAlignment(StringAlignmentNear);
    sfBody.SetTrimming(StringTrimmingWord);

    {
        SolidBrush sb(Color(155, 0, 0, 0));
        g.DrawString(displayText.c_str(), -1, &fBody, rShadow, &sfBody, &sb);
    }
    {
        Color tc = isNarration ? Color(242, 224, 212, 192) : Theme::Parchment();
        SolidBrush tb(tc);
        g.DrawString(displayText.c_str(), -1, &fBody, rText, &sfBody, &tb);
    }

    if (showFooterHint && !typing) {
        Gdiplus::Font fHint(getSansFontName(), 11, FontStyleRegular, UnitPixel);
        drawTextPt(g, L3(L"Space / 클릭", L"Space / Click", L"Space / クリック"), fHint, (REAL)(boxX + boxW - ((g_lang == LANG_JA) ? 142 : 124)), (REAL)(boxY + boxH - 27), Color(165, 206, 186, 136));
        float bob = sinf((float)g_game.animTick * 0.14f) * 3.0f;
        int ax = boxX + boxW - 32;
        int ay = boxY + boxH - 22 + (int)bob;
        Point pts[3] = { Point(ax - 7, ay - 3), Point(ax + 7, ay - 3), Point(ax, ay + 6) };
        SolidBrush ab(Theme::BrassLight());
        g.FillPolygon(&ab, pts, 3);
    }
}

void renderChoicePanel(Graphics& g) {
    auto choices = buildCurrentChoices();
    if (choices.empty()) return;

    int total = (int)choices.size();
    UiRect first = getChoiceRect(0, total);
    UiRect last = getChoiceRect(total - 1, total);
    int panelX = first.x - 16;
    int panelY = first.y - 46;
    int panelW = first.w + 32;
    int panelH = (last.y + last.h + 16) - panelY;

    drawVictorianSurface(g, panelX, panelY, panelW, panelH, 11, Color(218, 22, 18, 26), Color(228, 12, 10, 16), false);

    // 헤더
    const wchar_t* headerTxt = L3(L"루시엔에게 질문하기", L"Question Lucien", L"ルシエンに質問する");
    if (g_game.currentMode == MODE_SERVANTS_MENU) headerTxt = L3(L"발레리아에게 질문하기", L"Question Valeria", L"ヴァレリアに質問する");
    else if (g_game.currentMode == MODE_STUDY_MENU) headerTxt = L3(L"서재 현장 조사", L"Examine the Study", L"書斎を調べる");

    Gdiplus::Font fHdr(getSerifFontName(), 15, FontStyleBold, UnitPixel);
    drawTextCentered(g, headerTxt, fHdr, RectF((REAL)panelX, (REAL)(panelY + 6), (REAL)panelW, 30), Theme::BrassLight());
    drawOrnamentalRule(g, panelX + 24, panelX + panelW - 24, panelY + 38, Color(90, 206, 170, 82), Theme::BrassMid());

    Gdiplus::Font fKey(L"Georgia", 12, FontStyleBold, UnitPixel);
    Gdiplus::Font fLabel(getSansFontName(), 14, FontStyleBold, UnitPixel);
    Gdiplus::Font fBadge(getSansFontName(), 10, FontStyleBold, UnitPixel);
    Gdiplus::Font fSub(getSansFontName(), 10, FontStyleRegular, UnitPixel);

    for (int i = 0; i < total; ++i) {
        const auto& c = choices[i];
        UiRect r = getChoiceRect(i, total);
        bool hov = (g_hoverId == 200 + i);
        int nudge = (hov && !c.locked) ? 4 : 0;

        if (c.isNav) {
            Pen sep(Color(65, 206, 170, 82), 1.0f);
            g.DrawLine(&sep, r.x + 8, r.y - 6, r.x + r.w - 8, r.y - 6);
        }

        Color topC = c.highlight ? (hov ? Color(248, 118, 84, 38) : Color(238, 82, 56, 26))
                   : c.isNav     ? (hov ? Color(235, 58, 44, 32)  : Color(195, 34, 26, 24))
                   : c.locked    ? Color(165, 20, 18, 24)
                   : hov         ? Color(240, 56, 44, 52)
                                 : Color(205, 28, 24, 33);
        Color botC = c.highlight ? Color(238, 52, 34, 18) : (c.locked ? Color(165, 16, 14, 20) : Color(205, 18, 15, 22));
        Color bdr  = c.highlight ? Theme::BrassLight() : (hov && !c.locked ? Color(245, 232, 198, 110) : (c.locked ? Color(70, 108, 102, 98) : Color(125, 182, 150, 74)));

        fillRoundRectGrad(g, r.x + nudge, r.y, r.w, r.h, 7, topC, botC);
        drawRoundRectBorder(g, r.x + nudge, r.y, r.w, r.h, 7, bdr, (hov && !c.locked) || c.highlight ? 1.4f : 1.0f);

        // 키 배지
        fillRoundRect(g, r.x + nudge + 10, r.y + 9, 28, r.h - 18, 5, c.locked ? Color(120, 36, 32, 40) : Color(200, 54, 40, 26));
        drawRoundRectBorder(g, r.x + nudge + 10, r.y + 9, 28, r.h - 18, 5, c.locked ? Color(70, 105, 100, 96) : Color(165, 212, 175, 76), 1.0f);
        drawTextCentered(g, c.key, fKey, RectF((REAL)(r.x + nudge + 10), (REAL)(r.y + 9), 28, (REAL)(r.h - 18)),
            c.locked ? Color(130, 155, 148, 140) : Theme::BrassLight());

        // 라벨 + 잠금 안내
        Color txtC = c.locked ? Color(155, 162, 154, 148) : (c.done ? Color(210, 206, 198, 186) : (hov ? Color(255, 255, 250, 238) : Theme::Parchment()));
        if (!c.hint.empty()) {
            drawTextLeft(g, c.label, fLabel, RectF((REAL)(r.x + nudge + 48), (REAL)(r.y + 3), (REAL)(r.w - 130), 22), txtC);
            drawTextPt(g, c.hint, fSub, (REAL)(r.x + nudge + 49), (REAL)(r.y + 24), Color(175, 196, 172, 128));
        } else {
            drawTextLeft(g, c.label, fLabel, RectF((REAL)(r.x + nudge + 48), (REAL)r.y, (REAL)(r.w - 130), (REAL)r.h), txtC);
        }

        if (!c.badge.empty()) {
            int bw = 58, bh = 22;
            int bx = r.x + nudge + r.w - bw - 12;
            int by = r.y + (r.h - bh) / 2;
            fillRoundRect(g, bx, by, bw, bh, 5, Color(165, 14, 13, 18));
            drawRoundRectBorder(g, bx, by, bw, bh, 5, c.badgeColor, 1.0f);
            drawTextCentered(g, c.badge, fBadge, RectF((REAL)bx, (REAL)by, (REAL)bw, (REAL)bh), c.badgeColor);
        }
    }
}

void renderDeductionUi(Graphics& g) {
    // 1. 풀와이드 3단계 사건 보드 스테퍼 (y=58, h=42)
    int sx = 44, sy = 58, sw = VIEW_W - 88, sh = 42;
    fillRoundRectGrad(g, sx, sy, sw, sh, 8, Color(230, 24, 19, 28), Color(236, 14, 12, 18));
    drawRoundRectBorder(g, sx, sy, sw, sh, 8, Color(155, 204, 168, 78), 1.1f);

    const wchar_t* stepNames[3] = { L3(L"범행 현장의 모습", L"Crime Scene", L"犯行現場の矛盾"), L3(L"빅토리아의 서재 방문", L"Victoria's Visit", L"ヴィクトリアの訪問"), L3(L"도난당한 손도끼", L"Stolen Hatchet", L"盗まれた手斧") };
    Gdiplus::Font fNum(L"Georgia", 12, FontStyleBold, UnitPixel);
    Gdiplus::Font fStep(getSansFontName(), 13, FontStyleBold, UnitPixel);
    Gdiplus::Font fEng(getSansFontName(), 11, FontStyleBold, UnitPixel);

    int nodeX[3] = { sx + 26, sx + 340, sx + 668 };
    int lineEnd[2] = { nodeX[0] + 158, nodeX[1] + 188 };
    for (int i = 0; i < 2; ++i) {
        Pen conn(g_game.deductionCleared[i] ? Theme::Emerald() : Color(95, 160, 140, 96), 2.0f);
        g.DrawLine(&conn, lineEnd[i], sy + sh / 2, nodeX[i + 1] - 12, sy + sh / 2);
    }

    for (int i = 0; i < 3; ++i) {
        bool done = g_game.deductionCleared[i];
        bool cur = (g_game.deductionStep == i);
        Color dotBg = done ? Color(240, 48, 126, 84) : (cur ? Color(245, 108, 76, 32) : Color(190, 38, 34, 44));
        Color dotBdr = done ? Theme::Emerald() : (cur ? Theme::BrassLight() : Color(120, 130, 122, 114));
        Color txtC = done ? Theme::Emerald() : (cur ? Theme::BrassLight() : Theme::Muted());

        SolidBrush db(dotBg);
        Pen dp(dotBdr, 1.5f);
        g.FillEllipse(&db, nodeX[i], sy + 9, 24, 24);
        g.DrawEllipse(&dp, nodeX[i], sy + 9, 24, 24);
        drawTextCentered(g, done ? L"✓" : std::to_wstring(i + 1), fNum, RectF((REAL)nodeX[i], (REAL)(sy + 9), 24, 24), txtC);
        drawTextLeft(g, stepNames[i], fStep, RectF((REAL)(nodeX[i] + 32), (REAL)sy, 175, (REAL)sh), txtC);
    }

    // 엔진 상태 배지 (우측 정렬)
    bool aiOn = isOllamaAvailable();
    std::wstring engLabel = aiOn ? L3(L"Ollama AI 연결됨", L"Ollama AI Ready", L"Ollama AI 接続済") : L3(L"내장 논리 엔진", L"Logic Engine", L"内蔵論理エンジン");
    Color engClr = aiOn ? Theme::Emerald() : Theme::Amber();
    int ex = sx + sw - 156;
    fillRoundRect(g, ex, sy + 8, 142, 26, 5, Color(195, 18, 22, 24));
    drawRoundRectBorder(g, ex, sy + 8, 142, 26, 5, engClr, 1.0f);
    SolidBrush ed(engClr);
    g.FillEllipse(&ed, ex + 10, sy + 17, 7, 7);
    drawTextLeft(g, engLabel, fEng, RectF((REAL)(ex + 22), (REAL)(sy + 8), 114, 26), engClr);

    // 2. 대화창
    renderDialogueBox(g, 44, 424, VIEW_W - 88, 166, false);

    // 3. 하단 추리 입력 콘솔
    int bx = 44, by = 602, bw = VIEW_W - 88, bh = 94;
    drawVictorianSurface(g, bx, by, bw, bh, 9, Color(242, 22, 18, 26), Color(248, 12, 10, 16), false);

    if (g_game.isDeductionEvaluating) {
        int dots = (g_game.deductionThinkTick / 16) % 4;
        std::wstring msg = std::wstring(L3(L"루시엔이 추리를 검토하고 있습니다", L"Lucien is reviewing your deduction", L"ルシエンが推理を検討しています")) + std::wstring(dots, L'.');
        Gdiplus::Font fEval(getSansFontName(), 16, FontStyleBold, UnitPixel);
        drawTextCentered(g, msg, fEval, RectF((REAL)bx, (REAL)(by + 12), (REAL)bw, 44), Theme::BrassLight());

        // 부드러운 움직이는 프로그레스 바
        int pBarX = bx + 280, pBarY = by + 64, pBarW = bw - 560, pBarH = 5;
        fillRoundRect(g, pBarX, pBarY, pBarW, pBarH, 3, Color(120, 60, 50, 44));
        int segW = 140;
        float t = (float)(g_game.deductionThinkTick % 90) / 90.0f;
        int segX = pBarX + (int)((pBarW - segW) * (0.5f - 0.5f * cosf(t * 6.28318f)));
        fillRoundRect(g, segX, pBarY, segW, pBarH, 3, Theme::BrassLight());
    } else {
        Gdiplus::Font fLbl(getSansFontName(), 11, FontStyleBold, UnitPixel);
        drawTextPt(g, L3(L"추리 가설 입력", L"Your Deduction", L"推理の入力"), fLbl, (REAL)(bx + 18), (REAL)(by + 10), Theme::BrassLight());
        drawTextPt(g, L3(L"단서 간의 모순이나 이유를 문장으로 작성 후 Enter로 제출하세요.", L"Explain the contradiction or reason in a full sentence, then press Enter.", L"手がかりの矛盾や理由を文章で入力し、Enterで提出してください。"), fLbl, (REAL)(bx + 116), (REAL)(by + 10), Theme::Muted());

        // Edit 컨트롤을 감싸는 입력 필드 박스 (Edit: 66, 636, 816, 30)
        fillRoundRect(g, 58, 632, 832, 46, 6, Color(255, 20, 22, 32));
        drawRoundRectBorder(g, 58, 632, 832, 46, 6, Color(205, 198, 162, 78), 1.3f);

        Gdiplus::Font fBtn(getSansFontName(), 14, FontStyleBold, UnitPixel);
        drawButton(g, { 904, 632, 152, 46 }, L3(L"추리 제출", L"Submit", L"提出"), g_hoverId == 200, true, false, fBtn);
        drawButton(g, { 1064, 632, 82, 46 }, L3(L"힌트", L"Hint", L"ヒント"), g_hoverId == 201, false, false, fBtn);
        drawButton(g, { 1154, 632, 66, 46 }, L3(L"수첩", L"Notes", L"手帳"), g_hoverId == 202, false, false, fBtn);
    }
}

void renderSaveLoadModal(Graphics& g) {
    SolidBrush dim(Color(198, 6, 5, 10));
    g.FillRectangle(&dim, 0, 0, VIEW_W, VIEW_H);

    int mw = 920, mh = 564;
    int mx = (VIEW_W - mw) / 2, my = (VIEW_H - mh) / 2;
    drawVictorianSurface(g, mx, my, mw, mh, 12, Theme::PanelTop(), Theme::PanelBot(), true);

    Gdiplus::Font fTab(getSansFontName(), 13, FontStyleBold, UnitPixel);
    bool isSave = g_game.isSaveModeInModal;
    drawButton(g, { mx + 26, my + 22, 146, 36 }, L3(L"저장하기", L"Save", L"保存"), g_hoverId == 200, isSave, false, fTab);
    drawButton(g, { mx + 180, my + 22, 146, 36 }, L3(L"불러오기", L"Load", L"読込"), g_hoverId == 201, !isSave, false, fTab);
    drawButton(g, { mx + 334, my + 22, 134, 36 }, L3(L"타이틀 화면", L"Title Screen", L"タイトル画面"), g_hoverId == 202, false, false, fTab);
    drawCloseButton(g, { mx + mw - 128, my + 22, 102, 36 }, g_hoverId == 203, fTab);

    Pen sep(Color(75, 206, 170, 82), 1.0f);
    g.DrawLine(&sep, mx + 26, my + 68, mx + mw - 26, my + 68);

    Gdiplus::Font fNum(L"Georgia", 14, FontStyleBold, UnitPixel);
    Gdiplus::Font fLoc(getSansFontName(), 15, FontStyleBold, UnitPixel);
    Gdiplus::Font fMeta(getSansFontName(), 12, FontStyleRegular, UnitPixel);

    for (int i = 0; i < 3; ++i) {
        const auto& s = g_game.saveSlots[i];
        int sx = mx + 26, sy = my + 84 + i * 142, sw = mw - 52, sh = 126;
        bool hov = (g_hoverId == 210 + i);
        bool enabled = isSave || s.exists;

        fillRoundRectGrad(g, sx, sy, sw, sh, 9,
            hov && enabled ? Color(240, 48, 38, 46) : Color(220, 28, 23, 32),
            hov && enabled ? Color(240, 30, 24, 30) : Color(220, 18, 15, 22));
        drawRoundRectBorder(g, sx, sy, sw, sh, 9,
            s.exists ? (hov && enabled ? Theme::BrassLight() : Color(175, 198, 162, 74)) : Color(90, 118, 110, 104),
            hov && enabled ? 1.5f : 1.0f);

        fillRoundRect(g, sx + 18, sy + 18, 90, 28, 6, s.exists ? Color(225, 76, 52, 28) : Color(150, 38, 34, 42));
        drawRoundRectBorder(g, sx + 18, sy + 18, 90, 28, 6, s.exists ? Theme::BrassMid() : Color(80, 110, 104, 98), 1.0f);
        drawTextCentered(g, L"SLOT " + std::to_wstring(i + 1), fNum, RectF((REAL)(sx + 18), (REAL)(sy + 18), 90, 28), s.exists ? Theme::BrassLight() : Theme::Muted());

        if (s.exists) {
            drawTextPt(g, s.timestamp, fMeta, (REAL)(sx + 122), (REAL)(sy + 23), Theme::Sepia());
            drawTextPt(g, s.locationName, fLoc, (REAL)(sx + 20), (REAL)(sy + 56), Theme::BrassLight());
            std::wstring prev = s.previewText;
            if (prev.size() > 54) prev = prev.substr(0, 51) + L"...";
            drawTextLeft(g, prev, fMeta, RectF((REAL)(sx + 20), (REAL)(sy + 86), (REAL)(sw - 200), 22), Color(230, 222, 214, 200));
        } else {
            drawTextPt(g, L3(L"비어 있는 슬롯", L"Empty Slot", L"空きスロット"), fLoc, (REAL)(sx + 122), (REAL)(sy + 21), Theme::Muted());
            drawTextPt(g, L3(L"현재 진행 상황을 이곳에 저장할 수 있습니다.", L"You can save your current progress here.", L"現在の進行状況をここに保存できます。"), fMeta, (REAL)(sx + 20), (REAL)(sy + 68), Color(145, 150, 140, 132));
        }

        drawButton(g, { sx + sw - 154, sy + 41, 132, 44 }, isSave ? L3(L"저장", L"Save", L"保存") : L3(L"불러오기", L"Load", L"読込"), hov && enabled, isSave && enabled, !enabled, fTab);
    }

    Gdiplus::Font fFoot(getSansFontName(), 12, FontStyleRegular, UnitPixel);
    drawTextCentered(g, L3(L"숫자키 1~3으로 즉시 저장/불러오기  ·  Esc로 닫기", L"Keys 1–3 to Save/Load  ·  Esc to Close", L"数字キー1〜3で保存・読込  ·  Escで閉じる"), fFoot, RectF((REAL)mx, (REAL)(my + mh - 42), (REAL)mw, 28), Theme::Sepia());
}

void renderCourtRecordModal(Graphics& g) {
    SolidBrush dim(Color(198, 6, 5, 10));
    g.FillRectangle(&dim, 0, 0, VIEW_W, VIEW_H);

    int mw = 960, mh = 584;
    int mx = (VIEW_W - mw) / 2, my = (VIEW_H - mh) / 2;
    drawVictorianSurface(g, mx, my, mw, mh, 12, Theme::PanelTop(), Theme::PanelBot(), true);

    Gdiplus::Font fTab(getSansFontName(), 13, FontStyleBold, UnitPixel);
    bool isProf = (g_game.currentRecordTab == TAB_PROFILES);
    std::wstring tProf = std::wstring(L3(L"인물 (", L"Profiles (", L"人物 (")) + std::to_wstring(g_game.countUnlockedProfiles()) + L"/" + std::to_wstring((int)g_game.profiles.size()) + L")";
    std::wstring tEv   = std::wstring(L3(L"단서·메모 (", L"Clues (", L"手掛・メモ (")) + std::to_wstring(g_game.countUnlockedEvidences()) + L"/" + std::to_wstring((int)g_game.evidences.size()) + L")";

    drawButton(g, { mx + 26, my + 22, 166, 36 }, tProf.c_str(), g_hoverId == 200, isProf, false, fTab);
    drawButton(g, { mx + 200, my + 22, 186, 36 }, tEv.c_str(), g_hoverId == 201, !isProf, false, fTab);
    drawCloseButton(g, { mx + mw - 128, my + 22, 102, 36 }, g_hoverId == 202, fTab);

    Pen sep(Color(75, 206, 170, 82), 1.0f);
    g.DrawLine(&sep, mx + 26, my + 68, mx + mw - 26, my + 68);

    int listX = mx + 26, listY = my + 82, listW = 388, listH = mh - 134;
    fillRoundRect(g, listX, listY, listW, listH, 8, Color(205, 11, 10, 15));
    drawRoundRectBorder(g, listX, listY, listW, listH, 8, Color(125, 182, 148, 72), 1.0f);

    int itemCount = isProf ? (int)g_game.profiles.size() : (int)g_game.evidences.size();
    int rowH = 48, visibleRows = (listH - 16) / rowH;
    int maxScroll = (itemCount > visibleRows) ? (itemCount - visibleRows) : 0;
    if (g_game.recordScrollOffset > maxScroll) g_game.recordScrollOffset = maxScroll;
    if (g_game.recordScrollOffset < 0) g_game.recordScrollOffset = 0;

    Gdiplus::Font fItem(getSansFontName(), 13, FontStyleBold, UnitPixel);
    Gdiplus::Font fSub(getSansFontName(), 11, FontStyleRegular, UnitPixel);

    for (int v = 0; v < visibleRows; ++v) {
        int idx = v + g_game.recordScrollOffset;
        if (idx >= itemCount) break;
        int ry = listY + 8 + v * rowH;
        bool sel = (idx == g_game.selectedRecordIndex);
        bool hov = (g_hoverId == 300 + v);
        bool unl = isProf ? g_game.profiles[idx].unlocked : g_game.evidences[idx].unlocked;

        fillRoundRectGrad(g, listX + 8, ry, listW - 24, rowH - 6, 6,
            sel ? Color(240, 82, 56, 28) : (hov ? Color(215, 42, 34, 44) : (unl ? Color(180, 26, 22, 32) : Color(120, 18, 16, 22))),
            sel ? Color(240, 52, 34, 18) : (unl ? Color(180, 18, 16, 24) : Color(120, 14, 12, 18)));
        drawRoundRectBorder(g, listX + 8, ry, listW - 24, rowH - 6, 6,
            sel ? Theme::BrassLight() : (unl ? Color(100, 162, 136, 72) : Color(55, 82, 76, 74)), sel ? 1.4f : 1.0f);

        if (sel) fillRoundRect(g, listX + 12, ry + 8, 3, rowH - 22, 2, Theme::BrassLight());

        if (unl) {
            std::wstring title = isProf ? g_game.profiles[idx].name : g_game.evidences[idx].title;
            std::wstring sub = isProf ? g_game.profiles[idx].role : g_game.evidences[idx].tag;
            drawTextLeft(g, title, fItem, RectF((REAL)(listX + 22), (REAL)(ry + 4), (REAL)(listW - 46), 18), sel ? Color(255, 255, 246, 220) : Theme::Parchment());
            drawTextLeft(g, sub, fSub, RectF((REAL)(listX + 22), (REAL)(ry + 22), (REAL)(listW - 46), 16), Theme::Sepia());
        } else {
            drawTextLeft(g, L3(L"???  (미확인)", L"???  (Locked)", L"???  (未確認)"), fItem, RectF((REAL)(listX + 22), (REAL)ry, (REAL)(listW - 46), (REAL)(rowH - 6)), Theme::Muted());
        }
    }

    if (maxScroll > 0) {
        int sbX = listX + listW - 10, sbY = listY + 10, sbH = listH - 20;
        fillRoundRect(g, sbX, sbY, 4, sbH, 2, Color(85, 82, 72, 66));
        int thumbH = std::max(32, sbH * visibleRows / itemCount);
        int thumbY = sbY + (sbH - thumbH) * g_game.recordScrollOffset / maxScroll;
        fillRoundRect(g, sbX, thumbY, 4, thumbH, 2, Theme::BrassMid());
    }

    // 우측 상세 패널
    int dx = mx + 432, dy = my + 82, dw = mw - 458, dh = mh - 134;
    fillRoundRectGrad(g, dx, dy, dw, dh, 8, Color(230, 20, 16, 24), Color(235, 12, 10, 16));
    drawRoundRectBorder(g, dx, dy, dw, dh, 8, Color(165, 202, 166, 74), 1.2f);

    if (g_game.selectedRecordIndex >= 0 && g_game.selectedRecordIndex < itemCount) {
        bool unl = isProf ? g_game.profiles[g_game.selectedRecordIndex].unlocked : g_game.evidences[g_game.selectedRecordIndex].unlocked;
        if (unl) {
            std::wstring title = isProf ? g_game.profiles[g_game.selectedRecordIndex].name : g_game.evidences[g_game.selectedRecordIndex].title;
            std::wstring sub = isProf ? g_game.profiles[g_game.selectedRecordIndex].role : g_game.evidences[g_game.selectedRecordIndex].tag;
            std::wstring desc = isProf ? g_game.profiles[g_game.selectedRecordIndex].desc : g_game.evidences[g_game.selectedRecordIndex].desc;

            int textX = dx + 28;
            int sepY = dy + 124;
            if (isProf) {
                Bitmap* port = g_game.getCachedPortrait(g_game.profiles[g_game.selectedRecordIndex].id, 128, 174);
                if (port) {
                    int pw = 136, ph = 182;
                    fillRoundRectGrad(g, dx + 24, dy + 24, pw, ph, 8, Color(230, 44, 34, 42), Color(230, 20, 16, 24));
                    drawRoundRectBorder(g, dx + 24, dy + 24, pw, ph, 8, Theme::BrassMid(), 1.2f);
                    g.DrawImage(port, dx + 28, dy + 28);
                    textX = dx + 178;
                    sepY = dy + 224;
                }
            }

            Gdiplus::Font fTitle(getSerifFontName(), 22, FontStyleBold, UnitPixel);
            Gdiplus::Font fTag(getSansFontName(), 13, FontStyleBold, UnitPixel);
            Gdiplus::Font fDesc(getSansFontName(), 16, FontStyleRegular, UnitPixel);

            {
                SolidBrush tb(Theme::BrassLight());
                g.DrawString(title.c_str(), -1, &fTitle, RectF((REAL)textX, (REAL)(dy + 34), (REAL)(dx + dw - textX - 24), 60), NULL, &tb);
            }
            drawTextPt(g, sub, fTag, (REAL)textX, (REAL)(dy + 90), Theme::Sepia());
            drawOrnamentalRule(g, dx + 26, dx + dw - 26, sepY, Color(90, 206, 170, 82), Theme::BrassMid());
            {
                SolidBrush db(Theme::Parchment());
                g.DrawString(desc.c_str(), -1, &fDesc, RectF((REAL)(dx + 28), (REAL)(sepY + 22), (REAL)(dw - 56), (REAL)(dh - (sepY - dy) - 38)), NULL, &db);
            }
        } else {
            Gdiplus::Font fLock(getSansFontName(), 15, FontStyleBold, UnitPixel);
            drawTextCentered(g, L3(L"아직 확보되지 않은 항목입니다.\n저택을 조사하여 단서를 수집하세요.", L"Not yet discovered.\nInvestigate the manor to collect clues.", L"まだ入手していない項目です。\n屋敷を調べて手がかりを集めてください。"), fLock, RectF((REAL)dx, (REAL)dy, (REAL)dw, (REAL)dh), Theme::Muted());
        }
    }

    Gdiplus::Font fFoot(getSansFontName(), 12, FontStyleRegular, UnitPixel);
    drawTextCentered(g, L3(L"↑/↓ 또는 마우스 휠로 스크롤  ·  1/2 탭 전환  ·  Esc로 닫기", L"↑/↓ or Wheel to Scroll  ·  1/2 Switch Tab  ·  Esc to Close", L"↑/↓・ホイールでスクロール  ·  1/2 タブ切替  ·  Escで閉じる"), fFoot, RectF((REAL)mx, (REAL)(my + mh - 40), (REAL)mw, 28), Theme::Sepia());
}

void renderManorNavModal(Graphics& g) {
    SolidBrush dim(Color(202, 6, 5, 10));
    g.FillRectangle(&dim, 0, 0, VIEW_W, VIEW_H);

    int mw = 940, mh = 594;
    int mx = (VIEW_W - mw) / 2, my = (VIEW_H - mh) / 2;
    drawVictorianSurface(g, mx, my, mw, mh, 12, Theme::PanelTop(), Theme::PanelBot(), true);

    Gdiplus::Font fTitle(getSerifFontName(), 22, FontStyleBold, UnitPixel);
    Gdiplus::Font fSub(getSansFontName(), 12, FontStyleRegular, UnitPixel);
    Gdiplus::Font fTab(getSansFontName(), 13, FontStyleBold, UnitPixel);
    drawTextPt(g, L3(L"서비톤 백작 저택 이동", L"Surbiton Manor Map", L"サービトン伯爵邸 移動"), fTitle, (REAL)(mx + 28), (REAL)(my + 18), Theme::BrassLight());
    drawTextPt(g, L3(L"이동할 장소를 선택하세요  ·  숫자키 1~5 또는 클릭", L"Choose a destination  ·  Keys 1–5 or Click", L"移動先を選んでください  ·  数字キー1〜5またはクリック"), fSub, (REAL)(mx + 30), (REAL)(my + 48), Theme::Sepia());
    drawCloseButton(g, { mx + mw - 128, my + 22, 102, 36 }, g_hoverId == 205, fTab);

    Pen sep(Color(75, 206, 170, 82), 1.0f);
    g.DrawLine(&sep, mx + 26, my + 72, mx + mw - 26, my + 72);

    struct LocCard {
        const wchar_t* key;
        const wchar_t* name;
        const wchar_t* desc;
        std::wstring status;
        Color statusColor;
        Image* thumb;
        bool isCurrent;
        bool locked;
    };

    bool recAll = g_game.topicDoneReception[0] && g_game.topicDoneReception[1] && g_game.topicDoneReception[2] && g_game.topicDoneReception[3] && g_game.topicDoneReception[4];
    bool srvAll = g_game.topicDoneServants[0] && g_game.topicDoneServants[1] && g_game.topicDoneServants[2] && g_game.topicDoneServants[3];
    bool stdAll = g_game.studyExamined[0] && g_game.studyExamined[1] && g_game.studyExamined[2] && g_game.studyExamined[3];

    const wchar_t* stCur = L3(L"현재 위치", L"Here", L"現在地");
    const wchar_t* stDone = L3(L"✓ 탐문 완료", L"✓ Done", L"✓ 聴取済");
    const wchar_t* stAvail = L3(L"조사 가능", L"Available", L"調査可能");
    LocCard cards[5] = {
        { L"1", L3(L"응접실", L"Drawing Room", L"応接室"), L3(L"루시엔이 사건 파일과 용의자들의 관계를 검토 중인 곳", L"Where Lucien reviews the case files and suspects", L"ルシエンが事件ファイルと容疑者を確認している部屋"),
            (g_game.currentLocation == LOC_RECEPTION) ? stCur : (recAll ? stDone : stAvail),
            (g_game.currentLocation == LOC_RECEPTION) ? Theme::BrassLight() : (recAll ? Theme::Emerald() : Color(255, 168, 206, 240)),
            g_game.thumbStudy.get(), g_game.currentLocation == LOC_RECEPTION, false },
        { L"2", L3(L"아서 각하의 서재", L"Lord Arthur's Study", L"アーサー閣下の書斎"), L3(L"초상화, 마스킹 테이프, 출입문, 창문 등 현장 단서 조사", L"Examine portrait, tape outline, door, and window", L"肖像画・テープ・扉・窓など現場の手がかりを調査"),
            (g_game.currentLocation == LOC_STUDY) ? stCur : (stdAll ? L3(L"✓ 조사 완료", L"✓ Done", L"✓ 調査済") : stAvail),
            (g_game.currentLocation == LOC_STUDY) ? Theme::BrassLight() : (stdAll ? Theme::Emerald() : Color(255, 168, 206, 240)),
            g_game.thumbCrimeScene.get(), g_game.currentLocation == LOC_STUDY, false },
        { L"3", L3(L"정원", L"Garden", L"庭園"), L3(L"조각상 뒤에서 울고 있는 빅토리아 양을 만날 수 있는 곳", L"Find Lady Victoria weeping behind the garden statue", L"石像の陰で泣いているヴィクトリア嬢がいる場所"),
            g_game.visitedGarden ? L3(L"✓ 방문 완료", L"✓ Visited", L"✓ 訪問済") : L"NEW",
            g_game.visitedGarden ? Theme::Emerald() : Theme::Amber(),
            g_game.thumbWindowZoom.get(), false, false },
        { L"4", L3(L"하인들의 침소", L"Servants' Quarters", L"使用人部屋"), L3(L"하녀장 발레리아에게 사건 당시 상황과 증언을 듣는 곳", L"Question Head Maid Valeria about the night of the murder", L"メイド長ヴァレリアから当時の状況と証言を聞く場所"),
            (g_game.currentLocation == LOC_SERVANTS) ? stCur : (srvAll ? stDone : (g_game.visitedServants ? stAvail : L"NEW")),
            (g_game.currentLocation == LOC_SERVANTS) ? Theme::BrassLight() : (srvAll ? Theme::Emerald() : Theme::Amber()),
            g_game.thumbMansionGate.get(), g_game.currentLocation == LOC_SERVANTS, false },
        { L"5", L3(L"오후 5시 AI 추리 세션", L"5:00 PM AI Deduction", L"午後5時 AI推理セッション"), L3(L"수집한 단서를 바탕으로 루시엔과 3가지 핵심 모순을 추리", L"Work through 3 core contradictions with Lucien", L"集めた手がかりをもとにルシエンと3つの矛盾を推理"),
            g_game.discussedChamberlain ? L3(L"추리 가능", L"Ready", L"推理可能") : L3(L"잠김", L"Locked", L"未解放"),
            g_game.discussedChamberlain ? Theme::BrassLight() : Theme::Muted(),
            g_game.thumbOffice.get(), false, !g_game.discussedChamberlain }
    };

    Gdiplus::Font fKey(L"Georgia", 13, FontStyleBold, UnitPixel);
    Gdiplus::Font fName(getSansFontName(), 16, FontStyleBold, UnitPixel);
    Gdiplus::Font fDesc(getSansFontName(), 13, FontStyleRegular, UnitPixel);
    Gdiplus::Font fBadge(getSansFontName(), 11, FontStyleBold, UnitPixel);

    for (int i = 0; i < 5; ++i) {
        int cx = mx + 26, cy = my + 86 + i * 96, cw = mw - 52, ch = 84;
        bool hov = (g_hoverId == 200 + i);
        Color topC = cards[i].isCurrent ? Color(240, 62, 46, 28) : (hov && !cards[i].locked ? Color(238, 48, 38, 46) : (cards[i].locked ? Color(170, 22, 18, 26) : Color(215, 28, 23, 32)));
        Color botC = cards[i].isCurrent ? Color(240, 40, 28, 18) : (cards[i].locked ? Color(170, 16, 14, 20) : Color(215, 18, 15, 22));
        Color bdr  = cards[i].isCurrent ? Theme::BrassLight() : (hov && !cards[i].locked ? Color(245, 234, 198, 110) : (cards[i].locked ? Color(75, 108, 102, 98) : Color(135, 182, 148, 72)));

        fillRoundRectGrad(g, cx, cy, cw, ch, 9, topC, botC);
        drawRoundRectBorder(g, cx, cy, cw, ch, 9, bdr, (cards[i].isCurrent || hov) ? 1.5f : 1.0f);

        // 사전 캐시된 104x62 라운드 썸네일 (1:1 고속 복사)
        int tx = cx + 12, ty = cy + 11, tw = 104, th = 62;
        if (cards[i].thumb) {
            g.DrawImage(cards[i].thumb, tx, ty);
            if (cards[i].locked) fillRoundRect(g, tx, ty, tw, th, 6, Color(150, 10, 10, 14));
        } else {
            fillRoundRect(g, tx, ty, tw, th, 6, Color(200, 22, 18, 26));
        }
        drawRoundRectBorder(g, tx, ty, tw, th, 6, cards[i].locked ? Color(80, 110, 102, 96) : Color(175, 212, 175, 82), 1.0f);

        // 썸네일 좌상단 단축키 뱃지
        fillRoundRect(g, tx + 5, ty + 5, 24, 22, 4, Color(220, 18, 15, 22));
        drawRoundRectBorder(g, tx + 5, ty + 5, 24, 22, 4, cards[i].locked ? Color(90, 115, 110, 102) : Theme::BrassMid(), 1.0f);
        drawTextCentered(g, cards[i].key, fKey, RectF((REAL)(tx + 5), (REAL)(ty + 5), 24, 22), cards[i].locked ? Theme::Muted() : Theme::BrassLight());

        // 장소명 + 배지 (겹침 방지 MeasureString)
        RectF nm;
        g.MeasureString(cards[i].name, -1, &fName, PointF(0, 0), &nm);
        drawTextPt(g, cards[i].name, fName, (REAL)(cx + 132), (REAL)(cy + 16), cards[i].locked ? Theme::Muted() : Theme::Parchment());

        int bx = cx + 132 + (int)nm.Width + 14;
        int bw = 92, bh = 22;
        fillRoundRect(g, bx, cy + 18, bw, bh, 5, Color(175, 16, 14, 20));
        drawRoundRectBorder(g, bx, cy + 18, bw, bh, 5, cards[i].statusColor, 1.0f);
        drawTextCentered(g, cards[i].status, fBadge, RectF((REAL)bx, (REAL)(cy + 18), (REAL)bw, (REAL)bh), cards[i].statusColor);

        drawTextPt(g, cards[i].desc, fDesc, (REAL)(cx + 132), (REAL)(cy + 48), cards[i].locked ? Color(138, 142, 136, 130) : Theme::Sepia());

        std::wstring actTxt = cards[i].isCurrent ? L3(L"머무름", L"Stay", L"滞在") : (cards[i].locked ? L3(L"조사 필요", L"Locked", L"要調査") : L3(L"이동 →", L"Go →", L"移動 →"));
        drawButton(g, { cx + cw - 134, cy + 21, 114, 42 }, actTxt.c_str(), hov && !cards[i].locked,
            (i == 4 && !cards[i].locked), cards[i].locked || cards[i].isCurrent, fTab);
    }
}

void renderBacklogModal(Graphics& g) {
    SolidBrush dim(Color(202, 6, 5, 10));
    g.FillRectangle(&dim, 0, 0, VIEW_W, VIEW_H);

    int mw = 920, mh = 584;
    int mx = (VIEW_W - mw) / 2, my = (VIEW_H - mh) / 2;
    drawVictorianSurface(g, mx, my, mw, mh, 12, Theme::PanelTop(), Theme::PanelBot(), true);

    Gdiplus::Font fTitle(getSerifFontName(), 20, FontStyleBold, UnitPixel);
    Gdiplus::Font fTab(getSansFontName(), 13, FontStyleBold, UnitPixel);
    drawTextPt(g, L3(L"대화 기록", L"Dialogue Log", L"会話履歴"), fTitle, (REAL)(mx + 28), (REAL)(my + 24), Theme::BrassLight());
    drawCloseButton(g, { mx + mw - 128, my + 22, 102, 36 }, g_hoverId == 200, fTab);

    Pen sep(Color(75, 206, 170, 82), 1.0f);
    g.DrawLine(&sep, mx + 26, my + 68, mx + mw - 26, my + 68);

    int lx = mx + 26, ly = my + 82, lw = mw - 52, lh = mh - 132;
    fillRoundRect(g, lx, ly, lw, lh, 8, Color(205, 11, 10, 15));
    drawRoundRectBorder(g, lx, ly, lw, lh, 8, Color(125, 182, 148, 72), 1.0f);

    Gdiplus::Font fSp(getSerifFontName(), 14, FontStyleBold, UnitPixel);
    Gdiplus::Font fTx(getSansFontName(), 14, FontStyleRegular, UnitPixel);

    int total = (int)g_game.dialogueHistory.size();
    if (total == 0) {
        drawTextCentered(g, L3(L"아직 대화 기록이 없습니다.", L"No dialogue history yet.", L"まだ会話履歴はありません。"), fTx, RectF((REAL)lx, (REAL)ly, (REAL)lw, (REAL)lh), Theme::Muted());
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
        fillRoundRect(g, lx + 16, ry + 2, 3, rowH - 18, 2, accent);
        drawTextPt(g, entry.first, fSp, (REAL)(lx + 28), (REAL)(ry + 2), accent);
        {
            SolidBrush tb(Theme::Parchment());
            g.DrawString(entry.second.c_str(), -1, &fTx, RectF((REAL)(lx + 144), (REAL)ry, (REAL)(lw - 178), (REAL)(rowH - 12)), NULL, &tb);
        }
        Pen pSep(Color(42, 206, 174, 96), 1.0f);
        g.DrawLine(&pSep, lx + 20, ry + rowH - 8, lx + lw - 24, ry + rowH - 8);
    }

    if (maxScroll > 0) {
        int sbX = lx + lw - 10, sbY = ly + 10, sbH = lh - 20;
        fillRoundRect(g, sbX, sbY, 4, sbH, 2, Color(85, 82, 72, 66));
        int thumbH = std::max(32, sbH * visible / total);
        int thumbY = sbY + (sbH - thumbH) * (maxScroll - g_game.backlogScrollOffset) / maxScroll;
        fillRoundRect(g, sbX, thumbY, 4, thumbH, 2, Theme::BrassMid());
    }

    Gdiplus::Font fFoot(getSansFontName(), 12, FontStyleRegular, UnitPixel);
    drawTextCentered(g, L3(L"마우스 휠 또는 ↑/↓로 스크롤  ·  L / Esc로 닫기", L"Wheel or ↑/↓ to Scroll  ·  L / Esc to Close", L"ホイール・↑/↓でスクロール  ·  L / Escで閉じる"), fFoot, RectF((REAL)mx, (REAL)(my + mh - 40), (REAL)mw, 28), Theme::Sepia());
}

void renderDay1CompleteScreen(Graphics& g) {
    if (g_game.imgBgMansionGate) g.DrawImage(g_game.imgBgMansionGate.get(), 0, 0);
    SolidBrush dim(Color(192, 8, 8, 12));
    g.FillRectangle(&dim, 0, 0, VIEW_W, VIEW_H);

    int cw = 640, ch = 368;
    int cx = (VIEW_W - cw) / 2, cy = (VIEW_H - ch) / 2;
    drawVictorianSurface(g, cx, cy, cw, ch, 12, Theme::PanelTop(), Theme::PanelBot(), true);

    Gdiplus::Font fSub(L"Georgia", 13, FontStyleBold, UnitPixel);
    Gdiplus::Font fTitle(getSerifFontName(), 30, FontStyleBold, UnitPixel);
    Gdiplus::Font fStat(getSansFontName(), 16, FontStyleRegular, UnitPixel);
    Gdiplus::Font fBtn(getSansFontName(), 14, FontStyleBold, UnitPixel);

    drawTextCentered(g, L"DAY 1 COMPLETE", fSub, RectF((REAL)cx, (REAL)(cy + 36), (REAL)cw, 24), Theme::BrassMid());
    drawTextCentered(g, L3(L"1일차 수사 종료", L"End of Day 1", L"1日目捜査終了"), fTitle, RectF((REAL)cx, (REAL)(cy + 68), (REAL)cw, 44), Theme::Parchment());

    std::wstring stats = std::wstring(L3(L"등록 인물  ", L"Profiles  ", L"登録人物  ")) + std::to_wstring(g_game.countUnlockedProfiles()) + L" / " + std::to_wstring((int)g_game.profiles.size()) +
                         L3(L"     ·     확보 단서  ", L"     ·     Clues  ", L"     ·     手掛  ") + std::to_wstring(g_game.countUnlockedEvidences()) + L" / " + std::to_wstring((int)g_game.evidences.size());
    drawTextCentered(g, stats, fStat, RectF((REAL)cx, (REAL)(cy + 132), (REAL)cw, 32), Theme::BrassLight());
    drawOrnamentalRule(g, cx + 80, cx + cw - 80, cy + 186, Color(115, 206, 170, 82), Theme::BrassLight());

    const wchar_t* labels[4] = { L3(L"타이틀 화면", L"Title Screen", L"タイトルへ"), L3(L"수사 수첩 보기", L"Casebook", L"捜査手帳"), L3(L"클리어 기록 저장", L"Save Clear Data", L"クリア保存"), L3(L"게임 종료", L"Quit", L"終了") };
    for (int i = 0; i < 4; ++i) {
        int bx = cx + 56 + (i % 2) * 272;
        int by = cy + 214 + (i / 2) * 60;
        drawButton(g, { bx, by, 256, 46 }, labels[i], g_hoverId == 200 + i, i == 0, false, fBtn);
    }
}

void renderToast(Graphics& g) {
    if (!g_game.notice.active) return;

    // 우상단 토스트: 모든 모달·스테퍼·캐릭터와 겹치지 않도록 깔끔하게 배치
    int tw = 340, th = 54;
    int tx = VIEW_W - tw - 24;
    int ty = 112;
    if (g_game.currentMode == MODE_SAVE_LOAD || g_game.currentMode == MODE_COURT_RECORD ||
        g_game.currentMode == MODE_MANOR_NAV || g_game.currentMode == MODE_BACKLOG) {
        return; // 모달 열림 중에는 뒷배경 토스트를 잠시 숨겨 깔끔하게 유지
    } else if (g_game.getEffectiveMode() == MODE_AI_DEDUCTION) {
        tx = (VIEW_W - tw) / 2;
        ty = 112;
    } else {
        ty = 62;
    }

    float alphaF = 1.0f;
    if (g_game.notice.timer < 14) alphaF = (float)g_game.notice.timer / 14.0f;
    float slideIn = 1.0f;
    int elapsed = g_game.noticeMaxTimer - g_game.notice.timer;
    if (elapsed < 6) slideIn = (float)elapsed / 6.0f;
    tx += (int)((1.0f - slideIn) * 26.0f);
    alphaF *= slideIn;

    BYTE a = (BYTE)(242 * alphaF);
    BYTE ab = (BYTE)(225 * alphaF);
    Color accent = g_game.notice.isProfile ? Color(a, 112, 208, 162) : Color(a, 232, 196, 102);

    fillRoundRect(g, tx + 2, ty + 4, tw, th, 8, Color((BYTE)(110 * alphaF), 0, 0, 0));
    fillRoundRectGrad(g, tx, ty, tw, th, 8, Color(a, 28, 22, 32), Color(a, 16, 13, 20));
    drawRoundRectBorder(g, tx, ty, tw, th, 8, Color(ab, 208, 174, 86), 1.2f);
    fillRoundRect(g, tx + 8, ty + 10, 4, th - 20, 2, accent);

    Gdiplus::Font fT(getSansFontName(), 11, FontStyleBold, UnitPixel);
    Gdiplus::Font fN(getSansFontName(), 13, FontStyleBold, UnitPixel);
    drawTextLeft(g, g_game.notice.title, fT, RectF((REAL)(tx + 22), (REAL)(ty + 8), (REAL)(tw - 34), 16), accent);
    drawTextLeft(g, g_game.notice.name, fN, RectF((REAL)(tx + 22), (REAL)(ty + 26), (REAL)(tw - 34), 20), Color(a, 246, 240, 228));
}

// ============================================================================
// Persistent 32-bit DIBSection Backbuffer (할당·해제 0회 + 고속 BitBlt)
// ============================================================================
struct BackBuffer {
    HDC memDC = NULL;
    HBITMAP dib = NULL;
    HBITMAP oldBmp = NULL;
    void* bits = nullptr;
    std::unique_ptr<Bitmap> gdiBmp;
    int w = 0, h = 0;

    bool ensure(HDC refDC, int width, int height) {
        if (memDC && dib && gdiBmp && w == width && h == height) return true;
        release();
        BITMAPINFO bmi = {};
        bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bmi.bmiHeader.biWidth = width;
        bmi.bmiHeader.biHeight = -height;
        bmi.bmiHeader.biPlanes = 1;
        bmi.bmiHeader.biBitCount = 32;
        bmi.bmiHeader.biCompression = BI_RGB;

        memDC = CreateCompatibleDC(refDC);
        if (!memDC) return false;
        dib = CreateDIBSection(refDC, &bmi, DIB_RGB_COLORS, &bits, NULL, 0);
        if (!dib || !bits) { release(); return false; }
        oldBmp = (HBITMAP)SelectObject(memDC, dib);
        gdiBmp = std::make_unique<Bitmap>(width, height, width * 4, PixelFormat32bppPARGB, (BYTE*)bits);
        w = width;
        h = height;
        return true;
    }

    void release() {
        gdiBmp.reset();
        if (memDC) {
            if (oldBmp) SelectObject(memDC, oldBmp);
            if (dib) DeleteObject(dib);
            DeleteDC(memDC);
        }
        memDC = NULL;
        dib = NULL;
        oldBmp = NULL;
        bits = nullptr;
        w = 0;
        h = 0;
    }
};

static BackBuffer g_backBuf;

// ============================================================================
// Window Procedure
// ============================================================================
LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
    case WM_ERASEBKGND:
        return 1;
    case WM_CREATE: {
        g_hMainWindow = hWnd;
        enableDarkTitleBar(hWnd);
        g_audio.init();
        g_audio.playBgm(L"assets/music/Before_the_City_Wakes.mp3");
        SetTimer(hWnd, 1, 33, NULL); // ~30 FPS (유휴 시 0~2.5 Hz)

        g_hwndDeductionEdit = CreateWindowExW(
            0, L"EDIT", L"",
            WS_CHILD | ES_LEFT | ES_AUTOHSCROLL,
            68, 640, 812, 30,
            hWnd, (HMENU)1001,
            ((LPCREATESTRUCT)lParam)->hInstance, NULL
        );

        HFONT hEditFont = CreateFontW(
            20, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE,
            getSansFontName()
        );
        SendMessage(g_hwndDeductionEdit, WM_SETFONT, (WPARAM)hEditFont, TRUE);
        SendMessageW(g_hwndDeductionEdit, EM_SETCUEBANNER, TRUE,
            (LPARAM)L3(L"단서 간의 모순이나 이유를 문장으로 입력하고 Enter를 누르세요...", L"Type your deduction explaining the contradiction or reason, then press Enter...", L"手がかりの矛盾や理由を文章で入力し、Enterを押してください..."));
        g_oldEditProc = (WNDPROC)SetWindowLongPtr(g_hwndDeductionEdit, GWLP_WNDPROC, (LONG_PTR)DeductionEditSubclassProc);
        ShowWindow(g_hwndDeductionEdit, SW_HIDE);

        probeOllamaAsync();
        break;
    }
    case WM_CTLCOLOREDIT: {
        if ((HWND)lParam == g_hwndDeductionEdit) {
            HDC hdcEdit = (HDC)wParam;
            SetTextColor(hdcEdit, RGB(246, 240, 228));
            SetBkColor(hdcEdit, RGB(20, 22, 32));
            static HBRUSH hBrush = CreateSolidBrush(RGB(20, 22, 32));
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

        // 부드러운 화자 포커스 보간 (~30 FPS 기준 빠른 응답)
        float targetL = (g_game.curLeftChar != CHAR_NONE && g_game.curActiveChar == g_game.curLeftChar) ? 1.0f : 0.0f;
        float targetR = (g_game.curRightChar != CHAR_NONE && g_game.curActiveChar == g_game.curRightChar) ? 1.0f : 0.0f;
        if (fabsf(g_game.leftFocus - targetL) > 0.04f) {
            g_game.leftFocus += (targetL - g_game.leftFocus) * 0.36f;
            redraw = true;
        } else if (g_game.leftFocus != targetL) {
            g_game.leftFocus = targetL;
            redraw = true;
        }
        if (fabsf(g_game.rightFocus - targetR) > 0.04f) {
            g_game.rightFocus += (targetR - g_game.rightFocus) * 0.36f;
            redraw = true;
        } else if (g_game.rightFocus != targetR) {
            g_game.rightFocus = targetR;
            redraw = true;
        }

        if (g_game.bgFadeAlpha < 1.0f) {
            g_game.bgFadeAlpha += 0.16f;
            if (g_game.bgFadeAlpha > 1.0f) g_game.bgFadeAlpha = 1.0f;
            redraw = true;
        }
        if (g_game.isTyping) {
            g_game.updateTyping();
            redraw = true;
        } else if (g_game.currentMode == MODE_OPENING_SCRIPT || g_game.currentMode == MODE_ACTIVE_SEQUENCE) {
            // 유휴 시 전체 60fps 리드로우 방지: ▼ 깜빡임만 ~2.5Hz로 가볍게 갱신
            if (g_game.animTick % 12 == 0) redraw = true;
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
        if ((wParam == 'V' || wParam == 'v') && g_game.currentMode != MODE_AI_DEDUCTION) {
            g_audio.toggleMute();
            InvalidateRect(hWnd, NULL, FALSE);
            return 0;
        }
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
            } else if (wParam == '2' || wParam == 'C' || wParam == 'c') g_game.openCourtRecord();
            else if (wParam == '3' || wParam == 'S' || wParam == 's') g_game.openSaveLoadModal(true);
            else if (wParam == '4') PostQuitMessage(0);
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
            } else if (wParam == VK_ESCAPE || wParam == VK_BACK) g_game.closeModal();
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
            } else if (wParam == VK_ESCAPE || wParam == VK_BACK) g_game.closeModal();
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
            for (int li = 0; li < 3; ++li) {
                if (getTitleLangRect(li).contains(x, y)) { g_hoverId = 220 + li; break; }
            }
            if (g_hoverId == -1) {
                for (int i = 0; i < 4; ++i) {
                    if (UiRect{ 88, 354 + i * 62, 344, 48 }.contains(x, y)) { g_hoverId = 200 + i; break; }
                }
            }
        } else if (g_game.currentMode == MODE_DAY1_COMPLETE) {
            int cw = 640, ch = 368, cx = (VIEW_W - cw) / 2, cy = (VIEW_H - ch) / 2;
            for (int i = 0; i < 4; ++i) {
                if (UiRect{ cx + 56 + (i % 2) * 272, cy + 214 + (i / 2) * 60, 256, 46 }.contains(x, y)) { g_hoverId = 200 + i; break; }
            }
        } else if (g_game.currentMode == MODE_SAVE_LOAD) {
            int mw = 920, mh = 564, mx = (VIEW_W - mw) / 2, my = (VIEW_H - mh) / 2;
            if (UiRect{ mx + 26, my + 22, 146, 36 }.contains(x, y)) g_hoverId = 200;
            else if (UiRect{ mx + 180, my + 22, 146, 36 }.contains(x, y)) g_hoverId = 201;
            else if (UiRect{ mx + 334, my + 22, 134, 36 }.contains(x, y)) g_hoverId = 202;
            else if (UiRect{ mx + mw - 128, my + 22, 102, 36 }.contains(x, y)) g_hoverId = 203;
            else {
                for (int i = 0; i < 3; ++i) {
                    if (UiRect{ mx + 26, my + 84 + i * 142, mw - 52, 126 }.contains(x, y)) { g_hoverId = 210 + i; break; }
                }
            }
        } else if (g_game.currentMode == MODE_COURT_RECORD) {
            int mw = 960, mh = 584, mx = (VIEW_W - mw) / 2, my = (VIEW_H - mh) / 2;
            if (UiRect{ mx + 26, my + 22, 166, 36 }.contains(x, y)) g_hoverId = 200;
            else if (UiRect{ mx + 200, my + 22, 186, 36 }.contains(x, y)) g_hoverId = 201;
            else if (UiRect{ mx + mw - 128, my + 22, 102, 36 }.contains(x, y)) g_hoverId = 202;
            else {
                int listX = mx + 26, listY = my + 82, listW = 388, listH = mh - 134;
                int visibleRows = (listH - 16) / 48;
                for (int v = 0; v < visibleRows; ++v) {
                    if (UiRect{ listX + 8, listY + 8 + v * 48, listW - 24, 42 }.contains(x, y)) { g_hoverId = 300 + v; break; }
                }
            }
        } else if (g_game.currentMode == MODE_MANOR_NAV) {
            int mw = 940, mh = 594, mx = (VIEW_W - mw) / 2, my = (VIEW_H - mh) / 2;
            if (UiRect{ mx + mw - 128, my + 22, 102, 36 }.contains(x, y)) g_hoverId = 205;
            else {
                for (int i = 0; i < 5; ++i) {
                    if (UiRect{ mx + 26, my + 86 + i * 96, mw - 52, 84 }.contains(x, y)) { g_hoverId = 200 + i; break; }
                }
            }
        } else if (g_game.currentMode == MODE_BACKLOG) {
            int mw = 920, mh = 584, mx = (VIEW_W - mw) / 2, my = (VIEW_H - mh) / 2;
            if (UiRect{ mx + mw - 128, my + 22, 102, 36 }.contains(x, y)) g_hoverId = 200;
        } else {
            TopHudButtons b = getTopHudButtons();
            if (g_game.isDetectivePart() && b.move.contains(x, y)) g_hoverId = 100;
            else if (b.backlog.contains(x, y)) g_hoverId = 101;
            else if (b.record.contains(x, y)) g_hoverId = 102;
            else if (b.save.contains(x, y)) g_hoverId = 103;
            else if (b.mute.contains(x, y)) g_hoverId = 104;
            else if (b.lang.contains(x, y)) g_hoverId = 105;
            else if (g_game.currentMode == MODE_AI_DEDUCTION && !g_game.isDeductionEvaluating) {
                if (UiRect{ 904, 632, 152, 46 }.contains(x, y)) g_hoverId = 200;
                else if (UiRect{ 1064, 632, 82, 46 }.contains(x, y)) g_hoverId = 201;
                else if (UiRect{ 1154, 632, 66, 46 }.contains(x, y)) g_hoverId = 202;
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
            for (int li = 0; li < 3; ++li) {
                if (getTitleLangRect(li).contains(x, y)) {
                    g_game.setLanguage((GameLanguage)li, hWnd);
                    InvalidateRect(hWnd, NULL, FALSE);
                    return 0;
                }
            }
            for (int i = 0; i < 4; ++i) {
                if (UiRect{ 88, 354 + i * 62, 344, 48 }.contains(x, y)) {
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
            int cw = 640, ch = 368, cx = (VIEW_W - cw) / 2, cy = (VIEW_H - ch) / 2;
            for (int i = 0; i < 4; ++i) {
                if (UiRect{ cx + 56 + (i % 2) * 272, cy + 214 + (i / 2) * 60, 256, 46 }.contains(x, y)) {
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
            int mw = 920, mh = 564, mx = (VIEW_W - mw) / 2, my = (VIEW_H - mh) / 2;
            if (UiRect{ mx + 26, my + 22, 146, 36 }.contains(x, y)) g_game.isSaveModeInModal = true;
            else if (UiRect{ mx + 180, my + 22, 146, 36 }.contains(x, y)) g_game.isSaveModeInModal = false;
            else if (UiRect{ mx + 334, my + 22, 134, 36 }.contains(x, y)) {
                g_game.currentMode = MODE_TITLE_SCREEN;
                g_audio.playBgm(L"assets/music/Before_the_City_Wakes.mp3");
                g_game.notifyBgCheck();
            } else if (UiRect{ mx + mw - 128, my + 22, 102, 36 }.contains(x, y) || !UiRect{ mx, my, mw, mh }.contains(x, y)) {
                g_game.closeModal();
            } else {
                for (int i = 0; i < 3; ++i) {
                    if (UiRect{ mx + 26, my + 84 + i * 142, mw - 52, 126 }.contains(x, y)) {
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
            int mw = 960, mh = 584, mx = (VIEW_W - mw) / 2, my = (VIEW_H - mh) / 2;
            if (UiRect{ mx + 26, my + 22, 166, 36 }.contains(x, y)) {
                g_game.currentRecordTab = TAB_PROFILES; g_game.selectedRecordIndex = 0; g_game.recordScrollOffset = 0;
            } else if (UiRect{ mx + 200, my + 22, 186, 36 }.contains(x, y)) {
                g_game.currentRecordTab = TAB_EVIDENCE; g_game.selectedRecordIndex = 0; g_game.recordScrollOffset = 0;
            } else if (UiRect{ mx + mw - 128, my + 22, 102, 36 }.contains(x, y) || !UiRect{ mx, my, mw, mh }.contains(x, y)) {
                g_game.closeModal();
            } else {
                int listX = mx + 26, listY = my + 82, listW = 388, listH = mh - 134;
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
            int mw = 940, mh = 594, mx = (VIEW_W - mw) / 2, my = (VIEW_H - mh) / 2;
            if (UiRect{ mx + mw - 128, my + 22, 102, 36 }.contains(x, y) || !UiRect{ mx, my, mw, mh }.contains(x, y)) {
                g_game.closeModal();
            } else {
                for (int i = 0; i < 5; ++i) {
                    if (UiRect{ mx + 26, my + 86 + i * 96, mw - 52, 84 }.contains(x, y)) {
                        g_game.moveToLocation(i);
                        break;
                    }
                }
            }
            InvalidateRect(hWnd, NULL, FALSE);
            return 0;
        }
        if (g_game.currentMode == MODE_BACKLOG) {
            int mw = 920, mh = 584, mx = (VIEW_W - mw) / 2, my = (VIEW_H - mh) / 2;
            if (UiRect{ mx + mw - 128, my + 22, 102, 36 }.contains(x, y) || !UiRect{ mx, my, mw, mh }.contains(x, y)) {
                g_game.closeModal();
            }
            InvalidateRect(hWnd, NULL, FALSE);
            return 0;
        }

        TopHudButtons b = getTopHudButtons();
        if (g_game.isDetectivePart() && b.move.contains(x, y)) { g_game.openMoveModal(); InvalidateRect(hWnd, NULL, FALSE); return 0; }
        if (b.backlog.contains(x, y)) { g_game.openBacklog(); InvalidateRect(hWnd, NULL, FALSE); return 0; }
        if (b.record.contains(x, y))  { g_game.openCourtRecord(); InvalidateRect(hWnd, NULL, FALSE); return 0; }
        if (b.save.contains(x, y))    { g_game.openSaveLoadModal(true); InvalidateRect(hWnd, NULL, FALSE); return 0; }
        if (b.mute.contains(x, y))    { g_audio.toggleMute(); InvalidateRect(hWnd, NULL, FALSE); return 0; }
        if (b.lang.contains(x, y))    { g_game.setLanguage((GameLanguage)(((int)g_lang + 1) % 3), hWnd); InvalidateRect(hWnd, NULL, FALSE); return 0; }

        if (g_game.currentMode == MODE_AI_DEDUCTION) {
            if (!g_game.isDeductionEvaluating) {
                if (UiRect{ 904, 632, 152, 46 }.contains(x, y)) triggerSubmitDeduction(hWnd);
                else if (UiRect{ 1064, 632, 82, 46 }.contains(x, y)) g_game.triggerDeductionHint();
                else if (UiRect{ 1154, 632, 66, 46 }.contains(x, y)) g_game.openCourtRecord();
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

        if (g_game.isTyping) g_game.finishTyping();
        else if (g_game.currentMode == MODE_OPENING_SCRIPT) g_game.advanceOpening();
        else if (g_game.currentMode == MODE_ACTIVE_SEQUENCE) g_game.advanceSequence();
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
        if (width <= 0 || height <= 0) {
            EndPaint(hWnd, &ps);
            break;
        }

        // 영구 32-bit DIBSection PARGB 백버퍼 (매 프레임 메모리 할당 0회 + 고속 BitBlt)
        if (!g_backBuf.ensure(hdc, width, height)) {
            EndPaint(hWnd, &ps);
            break;
        }

        {
            Graphics g(g_backBuf.gdiBmp.get());
            g.SetSmoothingMode(SmoothingModeAntiAlias);
            g.SetInterpolationMode(InterpolationModeNearestNeighbor); // 1:1 사전 캐시 비트맵 고속 복사
            g.SetTextRenderingHint(TextRenderingHintAntiAliasGridFit);
            g.SetCompositingMode(CompositingModeSourceOver);
            g.SetCompositingQuality(CompositingQualityHighSpeed);
            g.Clear(Color(255, 14, 12, 16));

            InterMode effMode = g_game.getEffectiveMode();
            if (effMode == MODE_TITLE_SCREEN && g_game.currentMode == MODE_TITLE_SCREEN) {
                renderTitleScreen(g);
            } else if (effMode == MODE_DAY1_COMPLETE && g_game.currentMode == MODE_DAY1_COMPLETE) {
                renderDay1CompleteScreen(g);
            } else {
                // 배경 + 부드러운 크로스페이드 (1280x720 1:1 고속 복사)
                g_game.notifyBgCheck();
                Bitmap* curBg = g_game.getBgImageByKey(g_game.lastDrawnBgKey);
                if (g_game.bgFadeAlpha < 1.0f) {
                    Bitmap* prevBg = g_game.getBgImageByKey(g_game.fadeFromBgKey);
                    if (prevBg) g.DrawImage(prevBg, 0, 0);
                    if (curBg) {
                        ImageAttributes attr;
                        ColorMatrix cm = {
                            1, 0, 0, 0, 0,
                            0, 1, 0, 0, 0,
                            0, 0, 1, 0, 0,
                            0, 0, 0, g_game.bgFadeAlpha, 0,
                            0, 0, 0, 0, 1
                        };
                        attr.SetColorMatrix(&cm, ColorMatrixFlagsDefault, ColorAdjustTypeBitmap);
                        g.DrawImage(curBg, Rect(0, 0, VIEW_W, VIEW_H), 0, 0, VIEW_W, VIEW_H, UnitPixel, &attr);
                    }
                } else {
                    if (curBg) g.DrawImage(curBg, 0, 0);
                }

                // 하단 가독성 그라데이션 스크림
                LinearGradientBrush botScrim(Point(0, VIEW_H - 290), Point(0, VIEW_H), Color(0, 8, 8, 12), Color(185, 8, 8, 12));
                g.FillRectangle(&botScrim, 0, VIEW_H - 290, VIEW_W, 290);

                // 캐릭터 포트레이트를 대화창 위쪽까지만 클립 (하단 여백 침범 방지)
                int diagTop = (effMode == MODE_AI_DEDUCTION) ? 424 : 506;
                bool tightChoices = g_game.isEffectiveDetectivePart();
                {
                    GraphicsState clipSt = g.Save();
                    g.SetClip(Rect(0, 0, VIEW_W, diagTop + 14), CombineModeReplace);

                    bool leftFirst = (g_game.rightFocus >= g_game.leftFocus);
                    if (leftFirst) {
                        drawCharacterPortrait(g, g_game.curLeftChar, g_game.currentExpression, true, g_game.leftFocus, tightChoices);
                        drawCharacterPortrait(g, g_game.curRightChar, g_game.currentExpression, false, g_game.rightFocus, tightChoices);
                    } else {
                        drawCharacterPortrait(g, g_game.curRightChar, g_game.currentExpression, false, g_game.rightFocus, tightChoices);
                        drawCharacterPortrait(g, g_game.curLeftChar, g_game.currentExpression, true, g_game.leftFocus, tightChoices);
                    }
                    g.Restore(clipSt);
                }

                if (tightChoices) {
                    SolidBrush choiceScrim(Color(76, 8, 8, 14));
                    g.FillRectangle(&choiceScrim, 0, 0, VIEW_W, diagTop + 6);
                }

                renderTopHud(g);

                if (effMode == MODE_AI_DEDUCTION) {
                    renderDeductionUi(g);
                } else {
                    if (g_game.isDetectivePart()) {
                        renderChoicePanel(g);
                    }
                    renderDialogueBox(g, 44, 506, VIEW_W - 88, 190, !g_game.isDetectivePart());
                }

                // 오버레이 모달들
                if (g_game.currentMode == MODE_SAVE_LOAD) renderSaveLoadModal(g);
                else if (g_game.currentMode == MODE_COURT_RECORD) renderCourtRecordModal(g);
                else if (g_game.currentMode == MODE_MANOR_NAV) renderManorNavModal(g);
                else if (g_game.currentMode == MODE_BACKLOG) renderBacklogModal(g);
            }

            renderToast(g);
        }

        BitBlt(hdc, 0, 0, width, height, g_backBuf.memDC, 0, 0, SRCCOPY);
        EndPaint(hWnd, &ps);
        break;
    }
    case WM_DESTROY: {
        g_backBuf.release();
        g_game.releaseGpuResources();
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

    g_lang = loadSavedLanguage();
    g_game.initDatabase();
    g_game.initOpeningScript();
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
        L3(L"안락의자 탐정 루시엔 — Armchair Detective", L"Armchair Detective — Lucien's Casebook", L"安楽椅子探偵ルシエン — Armchair Detective"),
        style,
        posX, posY, winW, winH,
        NULL, NULL, hInstance, NULL
    );

    if (!hWnd) {
        // GDI+ Font 캐시는 render 함수마다 생성하지 않고, 현재 코드는 g_game 리소스를 GdiplusShutdown 전에 해제
    g_backBuf.release();
    g_game.releaseGpuResources();
    GdiplusShutdown(gdiplusToken);
        return 0;
    }

    enableDarkTitleBar(hWnd);
    ShowWindow(hWnd, nCmdShow);
    UpdateWindow(hWnd);

    MSG msg = {};
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    // GDI+ Font 캐시는 render 함수마다 생성하지 않고, 현재 코드는 g_game 리소스를 GdiplusShutdown 전에 해제
    g_backBuf.release();
    g_game.releaseGpuResources();
    GdiplusShutdown(gdiplusToken);
    return 0;
}
