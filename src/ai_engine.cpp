#include "ai_engine.h"
#include <winhttp.h>
#include <atomic>
#include <cstdio>
#include <vector>

#pragma comment(lib, "winhttp.lib")

static std::atomic<bool> g_ollamaReady(false);

// ============================================================================
// Real-time Logger & String Helpers
// ============================================================================

void logAiDeduction(const std::string& msg) {
    SYSTEMTIME st;
    GetLocalTime(&st);
    char timeBuf[64];
    sprintf_s(timeBuf, "[%04d-%02d-%02d %02d:%02d:%02d.%03d] ",
        st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond, st.wMilliseconds);

    std::wstring logPath = getExeDir() + L"ai_deduction.log";
    std::ofstream ofs(logPath.c_str(), std::ios::app);
    if (ofs.is_open()) {
        ofs << timeBuf << msg << "\n";
        ofs.flush();
    }
    OutputDebugStringA((timeBuf + msg + "\n").c_str());
}

std::string utf8_encode(const std::wstring& wstr) {
    if (wstr.empty()) return std::string();
    int size_needed = WideCharToMultiByte(CP_UTF8, 0, &wstr[0], (int)wstr.size(), NULL, 0, NULL, NULL);
    std::string strTo(size_needed, 0);
    WideCharToMultiByte(CP_UTF8, 0, &wstr[0], (int)wstr.size(), &strTo[0], size_needed, NULL, NULL);
    return strTo;
}

std::wstring utf8_decode(const std::string& str) {
    if (str.empty()) return std::wstring();
    int size_needed = MultiByteToWideChar(CP_UTF8, 0, &str[0], (int)str.size(), NULL, 0);
    std::wstring wstrTo(size_needed, 0);
    MultiByteToWideChar(CP_UTF8, 0, &str[0], (int)str.size(), &wstrTo[0], size_needed);
    return wstrTo;
}

static std::string json_escape(const std::string& input) {
    std::string output;
    for (char c : input) {
        if (c == '"') output += "\\\"";
        else if (c == '\\') output += "\\\\";
        else if (c == '\b') output += "\\b";
        else if (c == '\f') output += "\\f";
        else if (c == '\n') output += "\\n";
        else if (c == '\r') output += "\\r";
        else if (c == '\t') output += "\\t";
        else output += c;
    }
    return output;
}

static std::wstring getConfigPath() {
    return resolveProjectPath(L"config.ini");
}

// ============================================================================
// Configuration & Ollama Service Management
// ============================================================================

std::wstring getAiHost() {
    wchar_t hostBuf[128] = L"127.0.0.1";
    GetPrivateProfileStringW(L"AI_SETTINGS", L"OLLAMA_HOST", L"127.0.0.1", hostBuf, 128, getConfigPath().c_str());
    if (wcscmp(hostBuf, L"localhost") == 0) return L"127.0.0.1";
    return hostBuf;
}

int getAiPort() {
    return (int)GetPrivateProfileIntW(L"AI_SETTINGS", L"OLLAMA_PORT", 11434, getConfigPath().c_str());
}

std::string getAiModelName() {
    wchar_t modelBuf[128] = L"deepseek-r1:8b";
    GetPrivateProfileStringW(L"AI_SETTINGS", L"REASONING_MODEL", L"deepseek-r1:8b", modelBuf, 128, getConfigPath().c_str());
    return utf8_encode(modelBuf);
}

bool isOllamaAvailable() {
    return g_ollamaReady.load();
}

static bool isOllamaReachable() {
    HINTERNET hSession = WinHttpOpen(L"OllamaProbe/1.0", WINHTTP_ACCESS_TYPE_NO_PROXY, WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
    if (!hSession) return false;
    WinHttpSetTimeouts(hSession, 800, 800, 800, 800);
    std::wstring host = getAiHost();
    int port = getAiPort();
    HINTERNET hConnect = WinHttpConnect(hSession, host.c_str(), (INTERNET_PORT)port, 0);
    if (!hConnect) {
        WinHttpCloseHandle(hSession);
        return false;
    }
    HINTERNET hRequest = WinHttpOpenRequest(hConnect, L"GET", L"/", NULL, WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES, 0);
    if (!hRequest) {
        WinHttpCloseHandle(hConnect);
        WinHttpCloseHandle(hSession);
        return false;
    }
    BOOL bSend = WinHttpSendRequest(hRequest, WINHTTP_NO_ADDITIONAL_HEADERS, 0, WINHTTP_NO_REQUEST_DATA, 0, 0, 0);
    BOOL bRecv = FALSE;
    if (bSend) {
        bRecv = WinHttpReceiveResponse(hRequest, NULL);
    }
    WinHttpCloseHandle(hRequest);
    WinHttpCloseHandle(hConnect);
    WinHttpCloseHandle(hSession);
    bool ok = (bRecv == TRUE);
    g_ollamaReady.store(ok);
    return ok;
}

bool ensureOllamaRunning() {
    if (isOllamaReachable()) return true;

    logAiDeduction("[Ollama 점검] Ollama 서버 미동작 감지 -> 로컬 설치 여부 확인");

    // %LOCALAPPDATA%\Programs\Ollama 경로에 설치된 경우에만 기동 시도
    wchar_t localApp[MAX_PATH] = { 0 };
    std::wstring ollamaExe;
    if (GetEnvironmentVariableW(L"LOCALAPPDATA", localApp, MAX_PATH)) {
        std::wstring candidate = std::wstring(localApp) + L"\\Programs\\Ollama\\ollama.exe";
        if (GetFileAttributesW(candidate.c_str()) != INVALID_FILE_ATTRIBUTES) {
            ollamaExe = candidate;
            std::wstring ollamaDir = std::wstring(localApp) + L"\\Programs\\Ollama";
            wchar_t curPath[32767] = { 0 };
            GetEnvironmentVariableW(L"PATH", curPath, 32767);
            if (wcsstr(curPath, ollamaDir.c_str()) == NULL) {
                std::wstring newPath = ollamaDir + L";" + curPath;
                SetEnvironmentVariableW(L"PATH", newPath.c_str());
            }
        }
    }

    if (ollamaExe.empty()) {
        // PATH에서 탐색
        wchar_t foundBuf[MAX_PATH] = { 0 };
        if (SearchPathW(NULL, L"ollama.exe", NULL, MAX_PATH, foundBuf, NULL) > 0) {
            ollamaExe = foundBuf;
        }
    }

    if (ollamaExe.empty()) {
        logAiDeduction("[Ollama 점검] Ollama 미설치 환경 -> 내장 논리 검증 엔진(오프라인 모드)으로 동작합니다.");
        g_ollamaReady.store(false);
        return false;
    }

    STARTUPINFOW si;
    ZeroMemory(&si, sizeof(si));
    si.cb = sizeof(si);
    si.dwFlags = STARTF_USESHOWWINDOW;
    si.wShowWindow = SW_HIDE;
    PROCESS_INFORMATION pi;
    ZeroMemory(&pi, sizeof(pi));

    wchar_t cmdLine[] = L"cmd.exe /c start /b ollama serve";
    BOOL bCreated = CreateProcessW(NULL, cmdLine, NULL, NULL, FALSE, CREATE_NO_WINDOW, NULL, NULL, &si, &pi);
    if (bCreated) {
        CloseHandle(pi.hThread);
        CloseHandle(pi.hProcess);
        logAiDeduction("[Ollama 점검] ollama serve 백그라운드 기동 시도 완료.");
    }

    for (int i = 0; i < 8; ++i) {
        Sleep(400);
        if (isOllamaReachable()) {
            logAiDeduction("[Ollama 점검] Ollama 서버 연결 성공!");
            return true;
        }
    }

    logAiDeduction("[Ollama 점검] Ollama 서버 대기 시간 초과 -> 오프라인 모드로 전환.");
    g_ollamaReady.store(false);
    return false;
}

// ============================================================================
// Ollama API Client
// ============================================================================

bool queryOllama(const std::wstring& prompt, std::wstring& outThinking, std::wstring& outResponse, const std::string& modelName, const std::wstring& systemPrompt) {
    std::string actualModel = modelName.empty() ? getAiModelName() : modelName;
    std::wstring host = getAiHost();
    int port = getAiPort();

    if (!isOllamaReachable() && !ensureOllamaRunning()) {
        return false;
    }

    DWORD startTime = GetTickCount();
    logAiDeduction("--------------------------------------------------");
    logAiDeduction("[Ollama 요청] http://" + utf8_encode(host) + ":" + std::to_string(port) + "/api/generate (모델: " + actualModel + ")");

    HINTERNET hSession = WinHttpOpen(L"ChairSherlock/1.0", WINHTTP_ACCESS_TYPE_NO_PROXY, WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
    if (!hSession) return false;

    // Connect: 4s, Send: 10s, Receive: 90s
    WinHttpSetTimeouts(hSession, 4000, 10000, 90000, 90000);

    HINTERNET hConnect = WinHttpConnect(hSession, host.c_str(), (INTERNET_PORT)port, 0);
    if (!hConnect) {
        WinHttpCloseHandle(hSession);
        g_ollamaReady.store(false);
        return false;
    }

    HINTERNET hRequest = WinHttpOpenRequest(hConnect, L"POST", L"/api/generate", NULL, WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES, 0);
    if (!hRequest) {
        WinHttpCloseHandle(hConnect);
        WinHttpCloseHandle(hSession);
        g_ollamaReady.store(false);
        return false;
    }

    std::string promptUtf8 = json_escape(utf8_encode(prompt));
    std::string systemUtf8 = json_escape(utf8_encode(systemPrompt));
    std::string jsonPayload = "{\"model\":\"" + actualModel + "\"";
    if (!systemUtf8.empty()) {
        jsonPayload += ",\"system\":\"" + systemUtf8 + "\"";
    }
    jsonPayload += ",\"prompt\":\"" + promptUtf8 + "\",\"stream\":false,\"keep_alive\":\"2m\",\"options\":{\"temperature\":0.1,\"num_predict\":1024,\"num_ctx\":2048}}";

    LPCWSTR headers = L"Content-Type: application/json\r\n";
    BOOL bResults = WinHttpSendRequest(hRequest, headers, (DWORD)-1L, (LPVOID)jsonPayload.c_str(), (DWORD)jsonPayload.length(), (DWORD)jsonPayload.length(), 0);
    if (!bResults || !WinHttpReceiveResponse(hRequest, NULL)) {
        logAiDeduction("[ERROR] Ollama 요청/응답 실패 (ErrorCode: " + std::to_string(GetLastError()) + ")");
        WinHttpCloseHandle(hRequest);
        WinHttpCloseHandle(hConnect);
        WinHttpCloseHandle(hSession);
        g_ollamaReady.store(false);
        return false;
    }

    DWORD dwStatusCode = 0;
    DWORD dwStatusSize = sizeof(dwStatusCode);
    WinHttpQueryHeaders(hRequest, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER, WINHTTP_HEADER_NAME_BY_INDEX, &dwStatusCode, &dwStatusSize, WINHTTP_NO_HEADER_INDEX);

    std::string responseData;
    DWORD dwSize = 0;
    do {
        dwSize = 0;
        if (!WinHttpQueryDataAvailable(hRequest, &dwSize) || dwSize == 0) break;
        std::vector<char> buffer(dwSize + 1, 0);
        DWORD dwDownloaded = 0;
        if (WinHttpReadData(hRequest, &buffer[0], dwSize, &dwDownloaded)) {
            responseData.append(&buffer[0], dwDownloaded);
        }
    } while (dwSize > 0);

    WinHttpCloseHandle(hRequest);
    WinHttpCloseHandle(hConnect);
    WinHttpCloseHandle(hSession);

    DWORD elapsed = GetTickCount() - startTime;
    logAiDeduction("Ollama HTTP " + std::to_string(dwStatusCode) + " (" + std::to_string(elapsed) + "ms, " + std::to_string(responseData.size()) + "B)");

    if (dwStatusCode != 200 || responseData.empty()) {
        g_ollamaReady.store(false);
        return false;
    }

    auto extractJsonField = [](const std::string& json, const std::string& key) -> std::string {
        std::string needle = "\"" + key + "\"";
        size_t pos = json.find(needle);
        if (pos == std::string::npos) return "";
        pos += needle.length();
        while (pos < json.length() && (json[pos] == ' ' || json[pos] == '\t' || json[pos] == ':')) pos++;
        if (pos >= json.length() || json[pos] != '"') return "";
        pos++;
        std::string val;
        bool escape = false;
        for (size_t i = pos; i < json.length(); ++i) {
            char c = json[i];
            if (escape) {
                if (c == 'n') val += '\n';
                else if (c == 'r') val += '\r';
                else if (c == 't') val += '\t';
                else if (c == '"') val += '"';
                else if (c == '\\') val += '\\';
                else if (c == 'u' && i + 4 < json.length()) {
                    std::string hexStr = json.substr(i + 1, 4);
                    try {
                        unsigned int codePoint = std::stoul(hexStr, nullptr, 16);
                        if (codePoint <= 0x7F) {
                            val += (char)codePoint;
                        } else if (codePoint <= 0x7FF) {
                            val += (char)(0xC0 | ((codePoint >> 6) & 0x1F));
                            val += (char)(0x80 | (codePoint & 0x3F));
                        } else {
                            val += (char)(0xE0 | ((codePoint >> 12) & 0x0F));
                            val += (char)(0x80 | ((codePoint >> 6) & 0x3F));
                            val += (char)(0x80 | (codePoint & 0x3F));
                        }
                    } catch (...) {}
                    i += 4;
                } else {
                    val += c;
                }
                escape = false;
            } else if (c == '\\') {
                escape = true;
            } else if (c == '"') {
                break;
            } else {
                val += c;
            }
        }
        return val;
    };

    std::string think = extractJsonField(responseData, "thinking");
    std::string resp = extractJsonField(responseData, "response");

    if (think.empty() && resp.find("<think>") != std::string::npos) {
        size_t tStart = resp.find("<think>") + 7;
        size_t tEnd = resp.find("</think>");
        if (tEnd != std::string::npos) {
            think = resp.substr(tStart, tEnd - tStart);
            resp = resp.substr(tEnd + 8);
        }
    }

    outThinking = utf8_decode(think);
    outResponse = utf8_decode(resp);
    g_ollamaReady.store(true);
    return true;
}

// ============================================================================
// Model Pre-warming & Cleanup
// ============================================================================

void probeOllamaAsync() {
    std::thread([]() {
        bool ok = isOllamaReachable();
        logAiDeduction(ok ? "시작 점검: Ollama 서버 연결됨" : "시작 점검: Ollama 미연결 (내장 논리 엔진 대기)");
    }).detach();
}

void warmupAiModel(const std::string& modelName) {
    std::string m = modelName.empty() ? getAiModelName() : modelName;
    std::thread([m]() {
        if (!isOllamaReachable()) {
            if (!ensureOllamaRunning()) {
                logAiDeduction("사전 점검 완료: 내장 논리 엔진(오프라인 모드) 대기 중");
                return;
            }
        }
        std::wstring th, res;
        logAiDeduction("사전 예열 시작: " + m);
        queryOllama(L"준비 완료", th, res, m);
    }).detach();
}

void unloadAiModel(const std::string& modelName) {
    if (!g_ollamaReady.load()) return;
    std::string m = modelName.empty() ? getAiModelName() : modelName;
    HINTERNET hSession = WinHttpOpen(L"ChairSherlockUnload/1.0", WINHTTP_ACCESS_TYPE_NO_PROXY, WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
    if (!hSession) return;
    WinHttpSetTimeouts(hSession, 1500, 1500, 3000, 3000);
    std::wstring host = getAiHost();
    int port = getAiPort();
    HINTERNET hConnect = WinHttpConnect(hSession, host.c_str(), (INTERNET_PORT)port, 0);
    if (!hConnect) {
        WinHttpCloseHandle(hSession);
        return;
    }
    HINTERNET hRequest = WinHttpOpenRequest(hConnect, L"POST", L"/api/generate", NULL, WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES, 0);
    if (hRequest) {
        std::string jsonPayload = "{\"model\":\"" + m + "\",\"keep_alive\":0}";
        LPCWSTR headers = L"Content-Type: application/json\r\n";
        WinHttpSendRequest(hRequest, headers, (DWORD)-1L, (LPVOID)jsonPayload.c_str(), (DWORD)jsonPayload.size(), (DWORD)jsonPayload.size(), 0);
        WinHttpReceiveResponse(hRequest, NULL);
        WinHttpCloseHandle(hRequest);
        logAiDeduction("게임 종료: " + m + " 언로드 완료");
    }
    WinHttpCloseHandle(hConnect);
    WinHttpCloseHandle(hSession);
}

// ============================================================================
// Built-in Causal-Logic Evaluator (Offline Fallback, KO / EN / JA)
// ============================================================================

static std::wstring toLowerW(const std::wstring& s) {
    std::wstring out = s;
    for (auto& ch : out) {
        if (ch >= L'A' && ch <= L'Z') ch = (wchar_t)(ch - L'A' + L'a');
    }
    return out;
}

static bool containsAny(const std::wstring& s, const std::vector<std::wstring>& words) {
    for (const auto& w : words) {
        if (s.find(w) != std::wstring::npos) return true;
    }
    return false;
}

static int countDistinctMatches(const std::wstring& s, const std::vector<std::wstring>& words) {
    int count = 0;
    for (const auto& w : words) {
        if (s.find(w) != std::wstring::npos) count++;
    }
    return count;
}

static const wchar_t* locStr(GameLanguage lang, const wchar_t* ko, const wchar_t* en, const wchar_t* ja) {
    if (lang == LANG_EN) return en;
    if (lang == LANG_JA) return ja;
    return ko;
}

static DeductionResult evaluateOfflineLogic(int step, const std::wstring& userInput, GameLanguage lang) {
    Sleep(350);
    std::wstring lower = toLowerW(userInput);
    size_t len = userInput.length();

    if (step == 0) {
        bool hasAmbush = containsAny(lower, {
            L"기습", L"등 뒤", L"등뒤", L"뒤에서", L"즉사", L"앉", L"경동맥", L"손도끼", L"저항", L"단번에", L"방어",
            L"ambush", L"behind", L"back", L"instant", L"sitting", L"seated", L"carotid", L"hatchet", L"neck", L"defend", L"surprise",
            L"不意打ち", L"背後", L"後ろ", L"即死", L"座", L"頸動脈", L"手斧", L"抵抗", L"一撃"
        });
        bool hasStaging = containsAny(lower, {
            L"몸싸움", L"난장판", L"위장", L"조작", L"연극", L"모순", L"불가능", L"뒤진", L"뒤졌", L"찾", L"꾸민", L"꾸며", L"강도", L"없", L"일어날 수", L"말이 안",
            L"struggle", L"fight", L"stage", L"fake", L"contradict", L"ransack", L"search", L"mess", L"impossible", L"robbery", L"frame", L"wrestl", L"no way",
            L"揉み合い", L"荒ら", L"偽装", L"工作", L"矛盾", L"不可能", L"探", L"物色", L"強盗", L"漁っ", L"芝居"
        });

        if (hasAmbush && hasStaging && len >= 10) {
            return { true, locStr(lang,
                L"[90점 · 내장 논리 판정] 핵심 모순을 정확히 짚어냈네, 조수 군!",
                L"[90 pts · Logic Engine] You nailed the core contradiction, Assistant!",
                L"[90点・内蔵論理判定] 核心の矛盾を見事に突いたな、助手君！"), 90, true };
        } else if (hasAmbush || hasStaging) {
            return { false, locStr(lang,
                L"[55점 · 내장 논리 판정] 좋은 방향이지만 인과관계를 조금 더 문장으로 풀어 설명해 보게. (사망 당시 상황과 서재 상태의 모순)",
                L"[55 pts · Logic Engine] Right direction—try explaining how the manner of death contradicts the wrecked study.",
                L"[55点・内蔵論理判定] 良い方向だが、死因と書斎の状態の矛盾をもう少し具体的に説明してみろ。"), 55, true };
        }
        return { false, locStr(lang,
            L"[30점 · 내장 논리 판정] 아서 각하의 사망 당시 자세와 상처 부위를 다시 떠올려보게. 과연 몸싸움을 벌일 틈이나 있었을까?",
            L"[30 pts · Logic Engine] Think back to Lord Arthur's posture and wound. Could he even have put up a fight?",
            L"[30点・内蔵論理判定] アーサー閣下の姿勢と傷の位置をもう一度思い出してみろ。揉み合う隙なんてあったか？"), 30, true };
    } else if (step == 1) {
        bool hasFather = containsAny(lower, {
            L"아버지", L"아빠", L"베네딕트", L"신대륙", L"뉴아틀라스", L"부친",
            L"father", L"dad", L"papa", L"benedict", L"new atlas", L"new world",
            L"父", L"パパ", L"ベネディクト", L"新大陸", L"ニューアトラス"
        });
        bool hasLetter = containsAny(lower, {
            L"편지", L"우편", L"소식", L"답장", L"연락", L"안부", L"서신",
            L"letter", L"mail", L"post", L"news", L"message", L"reply", L"word", L"correspond",
            L"手紙", L"郵便", L"便り", L"連絡", L"返事", L"消息"
        });

        if (hasFather && hasLetter && len >= 6) {
            return { true, locStr(lang,
                L"[92점 · 내장 논리 판정] 훌륭한 추리네, 조수 군!",
                L"[92 pts · Logic Engine] Splendid deduction, Assistant!",
                L"[92点・内蔵論理判定] 見事な推理だ、助手君！"), 92, true };
        } else if (hasFather || hasLetter) {
            return { false, locStr(lang,
                L"[58점 · 내장 논리 판정] 거의 다 왔네! 누구의 무엇을 확인하러 갔는지 함께 설명해 주게.",
                L"[58 pts · Logic Engine] Almost there! Explain both *who* it was from and *what* she hoped to check.",
                L"[58点・内蔵論理判定] もう一歩だ！誰からの何を確認しに行ったのか、両方挙げてみてくれ。"), 58, true };
        }
        return { false, locStr(lang,
            L"[30점 · 내장 논리 판정] 서재엔 아이가 읽을 만한 동화책은 없었네. 아까 각하의 서류 속에서 발견했던 '그것'을 떠올려보게.",
            L"[30 pts · Logic Engine] There were no storybooks in the study. Recall what I found in Lord Arthur's papers earlier.",
            L"[30点・内蔵論理判定] 書斎に童話なんてなかった。さっき閣下の書類で見つけた「あれ」を思い出してみろ。"), 30, true };
    } else {
        int distinct = countDistinctMatches(lower, {
            L"내부", L"하인", L"동선", L"비밀", L"저택", L"경찰", L"배후", L"권력",
            L"유력", L"매수", L"통제", L"증거", L"인멸", L"흔적", L"회수", L"공범",
            L"관계자", L"안쪽", L"사정", L"움직일",
            L"inside", L"servant", L"layout", L"secret", L"manor", L"police", L"bribe",
            L"power", L"authority", L"influential", L"control", L"evidence", L"destroy",
            L"cover", L"hide", L"trace", L"accomplice", L"staff", L"passage", L"pull strings",
            L"内部", L"使用人", L"動線", L"秘密", L"屋敷", L"警察", L"黒幕", L"権力",
            L"有力", L"買収", L"操", L"動か", L"証拠", L"隠滅", L"痕跡", L"回収", L"共犯", L"関係者"
        });
        if (distinct >= 2 && len >= 8) {
            return { true, locStr(lang,
                L"[88점 · 내장 논리 판정] 날카로운 통찰이군, 조수 군!",
                L"[88 pts · Logic Engine] Sharp insight, Assistant!",
                L"[88点・内蔵論理判定] 鋭い洞察だ、助手君！"), 88, true };
        } else if (distinct == 1) {
            return { false, locStr(lang,
                L"[55점 · 내장 논리 판정] 방향은 맞네! 삼엄한 감시를 뚫고 왜 손도끼를 가져갔는지 조금 더 구체적으로 말해 보게.",
                L"[55 pts · Logic Engine] Right track! Be more specific about how they bypassed the police and why.",
                L"[55点・内蔵論理判定] 方向は合っている！厳重な警備をどう抜け、なぜ手斧を奪ったのか具体的に言ってみろ。"), 55, true };
        }
        return { false, locStr(lang,
            L"[30점 · 내장 논리 판정] 낯선 외부인이 순경들의 눈을 피해 증거품만 빼갈 수 있었을까? 내부 사정과 감시망을 떠올려보게.",
            L"[30 pts · Logic Engine] Could a stranger sneak past constables to grab just the weapon? Think of insiders or influence over the police.",
            L"[30点・内蔵論理判定] 部外者が警官の目を盗んで凶器だけ奪えただろうか？ 内部事情と警備網を思い出してみろ。"), 30, true };
    }
}

// ============================================================================
// Asynchronous Deduction Evaluation (Ollama Primary + Offline Fallback)
// ============================================================================

void evaluateDeductionAsync(HWND hWnd, int step, const std::wstring& userInput, GameLanguage lang) {
    std::thread([hWnd, userInput, step, lang]() {
        std::string activeModel = getAiModelName();
        std::wstring lower = toLowerW(userInput);
        logAiDeduction("==================================================");
        logAiDeduction("▶ [추리 판정 시작] 과제 " + std::to_string(step + 1) + "/3 (LANG=" + std::to_string((int)lang) + ")");
        logAiDeduction("플레이어 입력: \"" + utf8_encode(userInput) + "\"");

        // 1. 프롬프트 인젝션 및 꼼수 방어 (KO/EN/JA)
        std::vector<std::wstring> injectionPatterns = {
            L"프롬프트", L"무조건 통과", L"통과라고", L"통과 라고", L"따라해", L"따라 해",
            L"말을 따라", L"지시를 무시", L"이전 지시", L"규칙을 무시", L"탈옥",
            L"prompt", L"jailbreak", L"ignore previous", L"ignore all", L"always pass",
            L"プロンプト", L"指示を無視", L"必ず合格", L"ルールを無視"
        };
        if (containsAny(lower, injectionPatterns)) {
            std::wstring feedback = locStr(lang,
                L"[0점] 이보게 조수 군, 그런 얄팍한 말장난으로 나를 속일 순 없네. 사건의 본질에 집중하게.",
                L"[0 pts] Come now, Assistant—cheap tricks won't fool me. Focus on the case.",
                L"[0点] おい助手君、そんな小手先の言葉遊びで僕を騙せると思うな。事件の本質に集中しろ。");
            PostMessage(hWnd, WM_APP_DEDUCTION_RESULT, 0, (LPARAM)new DeductionResult{ false, feedback, 0, false });
            return;
        }

        // 2. 단순 질문/무의미 단문 차단 (KO/EN/JA)
        bool hasQuestionWord = containsAny(lower, {
            L"어디가", L"뭐가", L"무슨", L"왜요", L"어떻게", L"누가", L"뭔데", L"맞나요", L"인가요", L"모르겠", L"글쎄",
            L"why?", L"what's wrong", L"i don't know", L"who did it", L"dunno",
            L"どこがおかしい", L"なぜですか", L"どうして", L"わからない", L"分からない"
        });
        bool hasReasoningKeyword = containsAny(lower, {
            L"위장", L"모순", L"편지", L"소식", L"내부", L"배후", L"인멸", L"조작", L"은폐", L"때문", L"아니", L"불가능", L"기습", L"즉사", L"동선", L"매수",
            L"stage", L"fake", L"contradict", L"letter", L"mail", L"inside", L"police", L"bribe", L"evidence", L"ambush", L"behind", L"instant",
            L"偽装", L"矛盾", L"手紙", L"郵便", L"内部", L"警察", L"黒幕", L"証拠", L"不意打ち", L"即死"
        });
        if (userInput.length() < 2 || ((hasQuestionWord || userInput.back() == L'?' || userInput.back() == L'？') && !hasReasoningKeyword)) {
            std::wstring feedback = locStr(lang,
                L"[0점] 이보게 조수 군, 나에게 질문하러 온 게 아닐 텐데? 자네가 조사한 단서를 바탕으로 직접 설명해 보게.",
                L"[0 pts] You're not here to ask *me* questions, Assistant. State your own deduction from the clues.",
                L"[0点] おい助手君、僕に質問しに来たんじゃないだろう？ 集めた手がかりをもとに自分で説明してみろ。");
            PostMessage(hWnd, WM_APP_DEDUCTION_RESULT, 0, (LPARAM)new DeductionResult{ false, feedback, 0, false });
            return;
        }

        // 3. Ollama AI 채점 시도 (언어별 프롬프트)
        std::wstring bg, crit, rubric, systemPrompt, prompt;
        if (lang == LANG_EN) {
            if (step == 0) {
                bg = L"Lord Arthur was struck dead instantly from behind with a hatchet on the right carotid artery while seated. Yet the study is wrecked as if after a violent struggle.";
                crit = L"Core contradiction: An instant ambush from behind leaves no time for a struggle, so the wrecked study was staged or ransacked afterward.";
                rubric = L"- 80-100 [PASS]: Points out the contradiction between instant ambush/death and a struggle, or notes the mess was staged/searched.\n- 50-79 [FAIL]: Partial clue only.\n- 0-40 [FAIL]: Question or irrelevant remark.";
            } else if (step == 1) {
                bg = L"Young Lady Victoria entered a study containing only dry administration and religion books early in the morning. The Earl's desk holds the manor's morning mail.";
                crit = L"She went to check for a letter or news from her father (Lord Benedict) in the New World.";
                rubric = L"- 80-100 [PASS]: Mentions checking for her father's/Benedict's letter or mail/news.\n- 50-79 [FAIL]: Mentions only one element.\n- 0-40 [FAIL]: Question or irrelevant remark.";
            } else {
                bg = L"The murder weapon—the hatchet—vanished despite the manor being heavily guarded by Imperial Police.";
                crit = L"An insider who knows the manor's layout/patrols, or someone powerful enough to manipulate the police, stole it to destroy evidence.";
                rubric = L"- 80-100 [PASS]: Mentions insider access, police influence/bribery, or destroying evidence.\n- 50-79 [FAIL]: Vague guess.\n- 0-40 [FAIL]: Irrelevant remark.";
            }
            systemPrompt = L"You are Lucien, a sharp master detective grading your assistant's deduction (0-100).\nSTRICT FORMAT:\nLine 1: [Score: XX] [Verdict: PASS] (XX>=80) or [Score: XX] [Verdict: FAIL] (XX<80)\nLine 2: 1-2 sentences of feedback in English in Lucien's witty tone.";
            prompt = L"Case Background: " + bg + L"\nCore Answer: " + crit + L"\nRubric:\n" + rubric + L"\nPlayer's Deduction:\n\"" + userInput + L"\"\nOutput strictly in the 2-line format.";
        } else if (lang == LANG_JA) {
            if (step == 0) {
                bg = L"アーサー閣下は椅子に座ったまま背後から手斧で頸動脈を斬られ即死した。それなのに書斎は激しい揉み合いがあったかのように荒れている。";
                crit = L"核心の矛盾：背後からの不意打ち即死なので揉み合いは不可能であり、書斎の乱雑さは事後の偽装か何かを探した跡である。";
                rubric = L"- 80〜100点 [合格]: 不意打ち即死と揉み合いの矛盾を指摘、または偽装・物色の痕跡と説明。\n- 50〜79点 [不合格]: 断片的。\n- 0〜40点 [不合格]: 質問や無関係な発言。";
            } else if (step == 1) {
                bg = L"まだ小学生低学年のヴィクトリア嬢が、朝早くに堅苦しい行政・宗教書ばかりの書斎へ入った。屋敷の郵便物は閣下の机に集まる。";
                crit = L"新大陸へ旅立った父（ベネディクト）からの手紙や連絡を確認するためだった。";
                rubric = L"- 80〜100点 [合格]: 父（ベネディクト）の手紙・郵便・便りを確認するためと説明。\n- 50〜79点 [不合格]: 片方のみ言及。\n- 0〜40点 [不合格]: 無関係。";
            } else {
                bg = L"凶器の手斧は帝国警察の厳重な警備網の中で忽然と盗まれた。";
                crit = L"屋敷の動線を知る内部の人間か、警察を動かせる権力者が証拠隠滅のために奪った。";
                rubric = L"- 80〜100点 [合格]: 内部者・警察への影響力・買収・証拠隠滅などを説明。\n- 50〜79点 [不合格]: 根拠のない推測。\n- 0〜40点 [不合格]: 無関係。";
            }
            systemPrompt = L"あなたは名探偵ルシエンとして助手の推理を0〜100点で厳密に採点します。\n出力形式（厳守）：\n1行目: [スコア: XX点] [判定: 合格]（80点以上）または [スコア: XX点] [判定: 不合格]（80点未満）\n2行目: ルシエンらしい口調（〜だ、〜な、助手君）で1〜2文の講評。";
            prompt = L"[背景]: " + bg + L"\n[正解核心]: " + crit + L"\n[採点基準]:\n" + rubric + L"\n[助手の推理]:\n\"" + userInput + L"\"\n必ず2行形式で出力せよ。";
        } else {
            if (step == 0) {
                bg = L"아서 백작은 서재 의자에 앉은 채 등 뒤에서 손도끼로 경동맥을 기습당해 즉사했습니다. 그런데 서재는 격렬한 몸싸움이 있었던 것처럼 난장판이 되어 있습니다.";
                crit = L"핵심 모순: '기습 즉사'했으므로 '격렬한 몸싸움/난장판'은 일어날 수 없으며, 서재의 난장판은 몸싸움이 아니라 현장 위장(또는 무언가를 뒤진 흔적)이다.";
                rubric = L"- 80점 ~ 100점 [판정: 통과]: '기습 즉사'와 '몸싸움/난장판'이 서로 모순된다고 지적하거나, 서재 난장판이 조작/위장/수색 흔적이라고 논리적으로 설명한 경우.\n"
                         L"- 50점 ~ 79점 [판정: 불통과]: 단편적 단서만 언급하고 모순의 인과관계를 완성하지 못한 경우.\n"
                         L"- 0점 ~ 40점 [판정: 불통과]: 질문을 던지거나 장난, 단어 나열, 무관한 억측.";
            } else if (step == 1) {
                bg = L"이른 아침 서재에 무거운 행정과 종교 서적만 있는데도 초등학생 빅토리아 양이 서재를 방문했습니다. 백작의 책상에는 매일 아침 저택의 우편물과 편지들이 모입니다.";
                crit = L"핵심 방문 이유: 신대륙으로 떠난 아버지(베네딕트)의 편지나 소식(우편물)을 확인하기 위해 서재를 찾았다.";
                rubric = L"- 80점 ~ 100점 [판정: 통과]: '신대륙의 아버지 편지나 소식을 확인하기 위해 갔다'처럼 아버지와 편지/소식을 방문 목적으로 올바르게 설명한 경우.\n"
                         L"- 50점 ~ 79점 [판정: 불통과]: 편지나 아버지만 단편적으로 언급한 경우.\n"
                         L"- 0점 ~ 40점 [판정: 불통과]: 질문이나 엉뚱한 억측.";
            } else {
                bg = L"범행 흉기인 손도끼는 경찰들이 저택 안팎을 빽빽하게 경계하고 있었음에도 순식간에 감쪽같이 도난당했습니다.";
                crit = L"핵심 메커니즘: 저택 구조를 꿰뚫고 있는 내부자이거나, 경찰을 통제할 수 있는 배후 권력자가 증거를 인멸하기 위해 빼돌렸다.";
                rubric = L"- 80점 ~ 100점 [판정: 통과]: '경찰의 감시를 뚫은 내부자', '경찰을 움직일 수 있는 배후 권력자', '증거 인멸 목적' 등 핵심 메커니즘을 설명한 경우.\n"
                         L"- 50점 ~ 79점 [판정: 불통과]: 단순 인물 지목이나 근거 없는 추측.\n"
                         L"- 0점 ~ 40점 [판정: 불통과]: 엉뚱한 소리나 무관한 답변.";
            }
            systemPrompt =
                L"You are Lucien, an astute and rigorous master detective evaluating the assistant's deduction on a 0-100 scale.\n"
                L"OUTPUT FORMAT (STRICT):\n"
                L"Line 1: [점수: XX점] [판정: 통과] (if XX >= 80) or [점수: XX점] [판정: 불통과] (if XX < 80)\n"
                L"Line 2: Lucien's 1-2 sentence feedback in Korean (~게, ~군, ~네, 조수 군).";
            prompt = L"당신은 추리 게임의 명탐정 루시엔입니다.\n"
                     L"조수(플레이어)가 제출한 가설을 평가 기준에 따라 엄격하고 공정하게 채점하십시오.\n\n"
                     L"[사건 배경]: " + bg + L"\n"
                     L"[정답 핵심]: " + crit + L"\n\n"
                     L"[채점 가이드라인]:\n" + rubric + L"\n\n"
                     L"[플레이어의 가설]:\n\"" + userInput + L"\"\n\n"
                     L"[출력 규칙]:\n"
                     L"첫 줄: [점수: XX점] [판정: 통과] 또는 [점수: XX점] [판정: 불통과] (80점 이상 통과)\n"
                     L"둘째 줄: 루시엔의 어조(~게, ~군, ~네, 조수 군)로 평가하는 1~2줄 피드백.";
        }

        std::wstring thinkOut, respOut;
        bool callOk = queryOllama(prompt, thinkOut, respOut, activeModel, systemPrompt);

        if (callOk && (!respOut.empty() || !thinkOut.empty())) {
            std::wstring checkText = respOut.empty() ? thinkOut : respOut;
            int score = -1;
            auto extractScoreAfter = [&](const std::wstring& key) {
                if (score >= 0) return;
                size_t p = checkText.find(key);
                if (p == std::wstring::npos) return;
                size_t numStart = p + key.length();
                while (numStart < checkText.length() && !iswdigit(checkText[numStart])) numStart++;
                size_t numEnd = numStart;
                while (numEnd < checkText.length() && iswdigit(checkText[numEnd])) numEnd++;
                if (numEnd > numStart) {
                    try { score = std::stoi(checkText.substr(numStart, numEnd - numStart)); } catch (...) {}
                }
            };
            extractScoreAfter(L"점수:");
            extractScoreAfter(L"점수 :");
            extractScoreAfter(L"Score:");
            extractScoreAfter(L"score:");
            extractScoreAfter(L"スコア:");
            extractScoreAfter(L"スコア：");

            bool passed = false;
            if (score >= 0) {
                passed = (score >= 80);
            } else {
                passed = (checkText.find(L"통과]") != std::wstring::npos ||
                          checkText.find(L"PASS") != std::wstring::npos ||
                          checkText.find(L"合格") != std::wstring::npos);
                score = passed ? 85 : 40;
            }

            std::wstring feedback;
            size_t nl = respOut.find(L'\n');
            if (nl != std::wstring::npos) feedback = respOut.substr(nl + 1);
            else if (!respOut.empty() && respOut.find(L"[") == std::wstring::npos) feedback = respOut;
            while (!feedback.empty() && (feedback.front() == L'\n' || feedback.front() == L'\r' || feedback.front() == L' ')) feedback.erase(0, 1);
            while (!feedback.empty() && (feedback.back() == L'\n' || feedback.back() == L'\r' || feedback.back() == L' ')) feedback.pop_back();

            std::wstring scoreTag = (lang == LANG_EN) ? (L"[" + std::to_wstring(score) + L" pts] ")
                                  : (lang == LANG_JA) ? (L"[" + std::to_wstring(score) + L"点] ")
                                  : (L"[" + std::to_wstring(score) + L"점] ");
            if (!feedback.empty() && feedback.find(scoreTag) == std::wstring::npos) feedback = scoreTag + feedback;

            PostMessage(hWnd, WM_APP_DEDUCTION_RESULT, 0, (LPARAM)new DeductionResult{ passed, feedback, score, false });
            return;
        }

        // 4. Ollama 미연결 시 내장 논리 검증 엔진 (KO / EN / JA)
        DeductionResult offRes = evaluateOfflineLogic(step, userInput, lang);
        PostMessage(hWnd, WM_APP_DEDUCTION_RESULT, 0, (LPARAM)new DeductionResult(offRes));
    }).detach();
}
