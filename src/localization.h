#pragma once

#include "game_types.h"

// ============================================================================
// Localization Helpers (Korean / English / Japanese)
// ============================================================================
inline GameLanguage g_lang = LANG_KO;

inline const wchar_t* L3(const wchar_t* ko, const wchar_t* en, const wchar_t* ja) {
    if (g_lang == LANG_EN) return en;
    if (g_lang == LANG_JA) return ja;
    return ko;
}

inline const wchar_t* getLangCode(GameLanguage lang) {
    if (lang == LANG_EN) return L"EN";
    if (lang == LANG_JA) return L"JA";
    return L"KO";
}

inline const wchar_t* getSerifFontName() {
    if (g_lang == LANG_EN) return L"Georgia";
    if (g_lang == LANG_JA) return L"Yu Mincho";
    return L"바탕";
}

inline const wchar_t* getSansFontName() {
    if (g_lang == LANG_EN) return L"Segoe UI";
    if (g_lang == LANG_JA) return L"Yu Gothic UI";
    return L"맑은 고딕";
}

inline GameLanguage loadSavedLanguage() {
    wchar_t buf[32] = L"KO";
    std::wstring cfg = resolveProjectPath(L"config.ini");
    GetPrivateProfileStringW(L"GAME_SETTINGS", L"LANGUAGE", L"KO", buf, 32, cfg.c_str());
    if (_wcsicmp(buf, L"EN") == 0) return LANG_EN;
    if (_wcsicmp(buf, L"JA") == 0 || _wcsicmp(buf, L"JP") == 0) return LANG_JA;
    return LANG_KO;
}

inline void saveLanguageSetting(GameLanguage lang) {
    std::wstring cfg = getExeDir() + L"config.ini";
    WritePrivateProfileStringW(L"GAME_SETTINGS", L"LANGUAGE", getLangCode(lang), cfg.c_str());
}

inline bool isNarrationSpeaker(const std::wstring& s) {
    return s.empty() || s == L"나레이션" || s == L"Narration" || s == L"ナレーション";
}

inline bool isSystemSpeaker(const std::wstring& s) {
    return s == L"신문 기사" || s == L"메모 추가" ||
           s == L"Newspaper" || s == L"Memo Added" ||
           s == L"新聞記事" || s == L"メモ追加";
}
