#pragma once

#include "game_types.h"
#include <mmsystem.h>

#pragma comment(lib, "winmm.lib")

// ============================================================================
// Audio Manager (BGM & Sound Effects with Mute Support)
// ============================================================================
class AudioManager {
public:
    std::vector<char> blipFemale;
    std::vector<char> blipMale;
    std::vector<char> blipSystem;
    std::vector<char> sfxUnlock;
    std::vector<char> sfxShock;

    std::wstring currentBgm;
    std::wstring desiredBgm;
    bool isBgmPlaying = false;
    bool muted = false;

    std::vector<char> loadWavFile(const std::wstring& path) {
        std::wstring resolved = resolveProjectPath(path);
        std::ifstream file(resolved.c_str(), std::ios::binary | std::ios::ate);
        if (!file.is_open()) return {};
        std::streamsize size = file.tellg();
        if (size <= 0) return {};
        file.seekg(0, std::ios::beg);
        std::vector<char> buffer((size_t)size);
        file.read(buffer.data(), size);
        return buffer;
    }

    std::vector<char> loadFirstWav(std::initializer_list<const wchar_t*> candidates) {
        for (const wchar_t* p : candidates) {
            auto buf = loadWavFile(p);
            if (!buf.empty()) return buf;
        }
        return {};
    }

    void init() {
        blipFemale = loadFirstWav({ L"assets/sfx/blip_female.wav", L"sfx/blip_female.wav" });
        blipMale = loadFirstWav({ L"assets/sfx/blip_male.wav", L"sfx/blip_male.wav" });
        blipSystem = loadFirstWav({ L"assets/sfx/blip_system.wav", L"sfx/blip_system.wav" });
        sfxUnlock = loadFirstWav({ L"assets/sfx/evidence_unlock.wav", L"sfx/evidence_unlock.wav" });
        sfxShock = loadFirstWav({ L"assets/sfx/shock_sting.wav", L"sfx/shock_sting.wav" });
    }

    void cleanup() {
        stopBgm();
    }

    void toggleMute() {
        muted = !muted;
        if (muted) {
            stopBgm();
        } else if (!desiredBgm.empty()) {
            playBgm(desiredBgm);
        }
    }

    void playBgm(const std::wstring& path) {
        desiredBgm = path;
        if (muted) return;
        if (currentBgm == path && isBgmPlaying) return;
        stopBgm();

        std::wstring resolved = resolveProjectPath(path);
        DWORD dwAttrib = GetFileAttributesW(resolved.c_str());
        if (dwAttrib == INVALID_FILE_ATTRIBUTES || (dwAttrib & FILE_ATTRIBUTE_DIRECTORY)) {
            return;
        }

        std::wstring cmdOpen = L"open \"" + resolved + L"\" type mpegvideo alias bgm_track";
        MCIERROR err = mciSendStringW(cmdOpen.c_str(), NULL, 0, NULL);
        if (err == 0) {
            mciSendStringW(L"play bgm_track repeat", NULL, 0, NULL);
            currentBgm = path;
            isBgmPlaying = true;
        }
    }

    void stopBgm() {
        if (isBgmPlaying) {
            mciSendStringW(L"stop bgm_track", NULL, 0, NULL);
            mciSendStringW(L"close bgm_track", NULL, 0, NULL);
            isBgmPlaying = false;
            currentBgm = L"";
        }
    }

    void playTextBlip(const std::wstring& speaker) {
        if (muted) return;
        const std::vector<char>* buf = &blipSystem;
        if (speaker == L"루시엔" || speaker == L"빅토리아" || speaker == L"발레리아" ||
            speaker == L"Lucien" || speaker == L"Victoria" || speaker == L"Valeria" ||
            speaker == L"ルシエン" || speaker == L"ヴィクトリア" || speaker == L"ヴァレリア") {
            buf = &blipFemale;
        } else if (speaker == L"나" || speaker == L"윌리엄" || speaker == L"켈러 경감" || speaker == L"아서 각하" || speaker == L"아서 경" ||
                   speaker == L"Me" || speaker == L"William" || speaker == L"Inspector Keller" || speaker == L"Lord Arthur" ||
                   speaker == L"僕" || speaker == L"ウィリアム" || speaker == L"ケラー警部" || speaker == L"アーサー閣下") {
            buf = &blipMale;
        }
        if (buf && !buf->empty()) {
            PlaySoundW((LPCWSTR)buf->data(), NULL, SND_ASYNC | SND_MEMORY | SND_NODEFAULT);
        }
    }

    void playEvidenceUnlock() {
        if (muted) return;
        if (!sfxUnlock.empty()) {
            PlaySoundW((LPCWSTR)sfxUnlock.data(), NULL, SND_ASYNC | SND_MEMORY | SND_NODEFAULT);
        }
    }

    void playShockSting() {
        if (muted) return;
        if (!sfxShock.empty()) {
            PlaySoundW((LPCWSTR)sfxShock.data(), NULL, SND_ASYNC | SND_MEMORY | SND_NODEFAULT);
        }
    }

    void playObjection() {
        playShockSting();
    }
};

inline AudioManager g_audio;
