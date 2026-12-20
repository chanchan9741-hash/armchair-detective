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
// Built-in Causal-Logic Evaluator (Offline Fallback when Ollama Unavailable)
// ============================================================================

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

static DeductionResult evaluateOfflineLogic(int step, const std::wstring& userInput) {
    Sleep(450); // 자연스러운 짧은 추론 연출
    size_t len = userInput.length();

    if (step == 0) {
        bool hasAmbush = containsAny(userInput, {
            L"기습", L"등 뒤", L"등뒤", L"뒤에서", L"즉사", L"앉", L"경동맥", L"손도끼", L"저항", L"단번에", L"방어"
        });
        bool hasStaging = containsAny(userInput, {
            L"몸싸움", L"난장판", L"위장", L"조작", L"연극", L"모순", L"불가능", L"뒤진", L"뒤졌", L"찾", L"꾸민", L"꾸며", L"강도", L"없", L"일어날 수", L"말이 안"
        });

        if (hasAmbush && hasStaging && len >= 12) {
            return { true, L"[90점 · 내장 논리 판정] 핵심 모순을 정확히 짚어냈네, 조수 군!", 90, true };
        } else if (hasAmbush || hasStaging) {
            return { false, L"[55점 · 내장 논리 판정] 좋은 방향이지만 인과관계를 조금 더 문장으로 풀어 설명해 보게. (사망 당시 상황과 서재 상태의 모순)", 55, true };
        }
        return { false, L"[30점 · 내장 논리 판정] 아서 각하의 사망 당시 자세와 상처 부위를 다시 떠올려보게. 과연 몸싸움을 벌일 틈이나 있었을까?", 30, true };
    } else if (step == 1) {
        bool hasFather = containsAny(userInput, {
            L"아버지", L"아빠", L"베네딕트", L"신대륙", L"뉴아틀라스", L"부친"
        });
        bool hasLetter = containsAny(userInput, {
            L"편지", L"우편", L"소식", L"답장", L"연락", L"안부", L"서신"
        });

        if (hasFather && hasLetter && len >= 8) {
            return { true, L"[92점 · 내장 논리 판정] 훌륭한 추리네, 조수 군!", 92, true };
        } else if (hasFather || hasLetter) {
            return { false, L"[58점 · 내장 논리 판정] 거의 다 왔네! 누구의 무엇을 확인하러 갔는지 함께 설명해 주게.", 58, true };
        }
        return { false, L"[30점 · 내장 논리 판정] 서재엔 아이가 읽을 만한 동화책은 없었네. 아까 각하의 서류 속에서 발견했던 '그것'을 떠올려보게.", 30, true };
    } else {
        int distinct = countDistinctMatches(userInput, {
            L"내부", L"하인", L"동선", L"비밀", L"저택", L"경찰", L"배후", L"권력",
            L"유력", L"매수", L"통제", L"증거", L"인멸", L"흔적", L"회수", L"공범",
            L"관계자", L"안쪽", L"사정", L"움직일"
        });
        if (distinct >= 2 && len >= 10) {
            return { true, L"[88점 · 내장 논리 판정] 날카로운 통찰이군, 조수 군!", 88, true };
        } else if (distinct == 1) {
            return { false, L"[55점 · 내장 논리 판정] 방향은 맞네! 삼엄한 감시를 뚫고 왜 손도끼를 가져갔는지 조금 더 구체적으로 말해 보게.", 55, true };
        }
        return { false, L"[30점 · 내장 논리 판정] 낯선 외부인이 순경들의 눈을 피해 증거품만 빼갈 수 있었을까? 내부 사정과 감시망을 떠올려보게.", 30, true };
    }
}

// ============================================================================
// Asynchronous Deduction Evaluation (Ollama Primary + Offline Fallback)
// ============================================================================

void evaluateDeductionAsync(HWND hWnd, int step, const std::wstring& userInput) {
    std::thread([hWnd, userInput, step]() {
        std::string activeModel = getAiModelName();
        logAiDeduction("==================================================");
        logAiDeduction("▶ [추리 판정 시작] 과제 " + std::to_string(step + 1) + "/3");
        logAiDeduction("플레이어 입력: \"" + utf8_encode(userInput) + "\"");

        // 1. 프롬프트 인젝션 및 꼼수 방어
        std::vector<std::wstring> injectionPatterns = {
            L"프롬프트", L"무조건 통과", L"통과라고", L"통과 라고", L"따라해", L"따라 해",
            L"말을 따라", L"지시를 무시", L"이전 지시", L"규칙을 무시", L"탈옥", L"jailbreak", L"ignore"
        };
        if (containsAny(userInput, injectionPatterns)) {
            std::wstring feedback = L"[0점] 이보게 조수 군, 그런 얄팍한 말장난으로 나를 속일 순 없네. 사건의 본질에 집중하게.";
            logAiDeduction("판정: 0점 불통과 (인젝션 방어)");
            PostMessage(hWnd, WM_APP_DEDUCTION_RESULT, 0, (LPARAM)new DeductionResult{ false, feedback, 0, false });
            return;
        }

        // 2. 단순 질문/무의미 단문 차단
        bool hasQuestionWord = containsAny(userInput, {
            L"어디가", L"뭐가", L"무슨", L"왜요", L"어떻게", L"누가", L"뭔데", L"맞나요", L"인가요", L"모르겠", L"글쎄"
        });
        bool hasReasoningKeyword = containsAny(userInput, {
            L"위장", L"모순", L"편지", L"소식", L"내부", L"배후", L"인멸", L"조작", L"은폐", L"때문", L"아니", L"불가능", L"기습", L"즉사", L"동선", L"매수"
        });
        if (userInput.length() < 2 || ((hasQuestionWord || userInput.back() == L'?') && !hasReasoningKeyword)) {
            std::wstring feedback = L"[0점] 이보게 조수 군, 나에게 질문하러 온 게 아닐 텐데? 자네가 조사한 단서를 바탕으로 직접 설명해 보게.";
            logAiDeduction("판정: 0점 불통과 (단순 질문 차단)");
            PostMessage(hWnd, WM_APP_DEDUCTION_RESULT, 0, (LPARAM)new DeductionResult{ false, feedback, 0, false });
            return;
        }

        // 3. Ollama AI 채점 시도
        std::wstring bg, crit, rubric;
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

        std::wstring systemPrompt =
            L"You are Lucien, an astute and rigorous master detective evaluating the assistant's deduction on a 0-100 scale.\n"
            L"OUTPUT FORMAT (STRICT):\n"
            L"Line 1: [점수: XX점] [판정: 통과] (if XX >= 80) or [점수: XX점] [판정: 불통과] (if XX < 80)\n"
            L"Line 2: Lucien's 1-2 sentence feedback in Korean (~게, ~군, ~네, 조수 군).";

        std::wstring prompt = L"당신은 추리 게임의 명탐정 루시엔입니다.\n"
                              L"조수(플레이어)가 제출한 가설을 평가 기준에 따라 엄격하고 공정하게 채점하십시오.\n\n"
                              L"[사건 배경]: " + bg + L"\n"
                              L"[정답 핵심]: " + crit + L"\n\n"
                              L"[채점 가이드라인]:\n" + rubric + L"\n\n"
                              L"[플레이어의 가설]:\n\"" + userInput + L"\"\n\n"
                              L"[출력 규칙]:\n"
                              L"첫 줄: [점수: XX점] [판정: 통과] 또는 [점수: XX점] [판정: 불통과] (80점 이상 통과)\n"
                              L"둘째 줄: 루시엔의 어조(~게, ~군, ~네, 조수 군)로 평가하는 1~2줄 피드백.";

        std::wstring thinkOut, respOut;
        bool callOk = queryOllama(prompt, thinkOut, respOut, activeModel, systemPrompt);

        if (callOk && (!respOut.empty() || !thinkOut.empty())) {
            std::wstring checkText = respOut.empty() ? thinkOut : respOut;
            int score = -1;
            size_t scPos = checkText.find(L"점수:");
            if (scPos == std::wstring::npos) scPos = checkText.find(L"점수 :");
            if (scPos != std::wstring::npos) {
                size_t numStart = scPos + 3;
                while (numStart < checkText.length() && !iswdigit(checkText[numStart])) numStart++;
                size_t numEnd = numStart;
                while (numEnd < checkText.length() && iswdigit(checkText[numEnd])) numEnd++;
                if (numEnd > numStart) {
                    try { score = std::stoi(checkText.substr(numStart, numEnd - numStart)); } catch (...) {}
                }
            }
            if (score < 0) {
                size_t jPos = checkText.find(L"점");
                if (jPos != std::wstring::npos && jPos > 0) {
                    size_t p = jPos;
                    while (p > 0 && iswdigit(checkText[p - 1])) p--;
                    if (p < jPos) {
                        try { score = std::stoi(checkText.substr(p, jPos - p)); } catch (...) {}
                    }
                }
            }

            bool passed = (score >= 0) ? (score >= 80) : (checkText.find(L"[판정: 통과]") != std::wstring::npos);
            if (score < 0) score = passed ? 85 : 40;

            std::wstring feedback;
            size_t nl = respOut.find(L'\n');
            if (nl != std::wstring::npos) {
                feedback = respOut.substr(nl + 1);
            } else if (!respOut.empty() && respOut.find(L"[판정:") == std::wstring::npos) {
                feedback = respOut;
            }
            while (!feedback.empty() && (feedback.front() == L'\n' || feedback.front() == L'\r' || feedback.front() == L' ')) feedback.erase(0, 1);
            while (!feedback.empty() && (feedback.back() == L'\n' || feedback.back() == L'\r' || feedback.back() == L' ')) feedback.pop_back();

            auto cleanPrefix = [](std::wstring& s, const std::wstring& prefix) {
                if (s.rfind(prefix, 0) == 0) s.erase(0, prefix.length());
            };
            cleanPrefix(feedback, L"루시엔:");
            cleanPrefix(feedback, L"루시엔 :");
            cleanPrefix(feedback, L"둘째 줄:");
            cleanPrefix(feedback, L"두 번째 줄:");
            while (!feedback.empty() && (feedback.front() == L' ' || feedback.front() == L'\"' || feedback.front() == L'\'')) feedback.erase(0, 1);
            while (!feedback.empty() && (feedback.back() == L' ' || feedback.back() == L'\"' || feedback.back() == L'\'')) feedback.pop_back();

            std::wstring scoreTag = L"[" + std::to_wstring(score) + L"점] ";
            if (!feedback.empty() && feedback.find(scoreTag) == std::wstring::npos) {
                feedback = scoreTag + feedback;
            }

            logAiDeduction("Ollama 판정: " + std::to_string(score) + "점 -> " + (passed ? "PASS" : "FAIL"));
            PostMessage(hWnd, WM_APP_DEDUCTION_RESULT, 0, (LPARAM)new DeductionResult{ passed, feedback, score, false });
            return;
        }

        // 4. Ollama 미연결 시 내장 논리 검증 엔진으로 매끄럽게 폴백
        logAiDeduction("Ollama 미연결 -> 내장 논리 검증 엔진(오프라인 모드)으로 판정");
        DeductionResult offRes = evaluateOfflineLogic(step, userInput);
        logAiDeduction("오프라인 판정: " + std::to_string(offRes.score) + "점 -> " + (offRes.passed ? "PASS" : "FAIL"));
        PostMessage(hWnd, WM_APP_DEDUCTION_RESULT, 0, (LPARAM)new DeductionResult(offRes));
    }).detach();
}
