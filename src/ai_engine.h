#pragma once

#include "game_types.h"

// ============================================================================
// AI Deduction Engine (Ollama LLM + Graceful Offline Logic Fallback)
// ============================================================================

void logAiDeduction(const std::string& msg);
std::string utf8_encode(const std::wstring& wstr);
std::wstring utf8_decode(const std::string& str);
std::string getAiModelName();
std::wstring getAiHost();
int getAiPort();
bool isOllamaAvailable();
bool queryOllama(const std::wstring& prompt, std::wstring& outThinking, std::wstring& outResponse, const std::string& modelName = "", const std::wstring& systemPrompt = L"");
bool ensureOllamaRunning();
void probeOllamaAsync();
void warmupAiModel(const std::string& modelName = "");
void unloadAiModel(const std::string& modelName = "");
void evaluateDeductionAsync(HWND hWnd, int step, const std::wstring& userInput, GameLanguage lang = LANG_KO);
