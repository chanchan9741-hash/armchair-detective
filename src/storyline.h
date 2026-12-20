#pragma once

#include "game_types.h"
#include <vector>
#include <string>

// ============================================================================
// Storyline & Scenario Dialogue Manager (Korean / English / Japanese)
// ============================================================================

void initStoryDatabase(std::vector<CharacterProfile>& profiles, std::vector<EvidenceItem>& evidences, GameLanguage lang = LANG_KO);
std::vector<ScriptLine> getOpeningScript(GameLanguage lang = LANG_KO);
std::vector<ScriptLine> getReceptionTopicSequence(int index, bool& outHatchetLost, GameLanguage lang = LANG_KO);
std::vector<ScriptLine> getGardenSequence(GameLanguage lang = LANG_KO);
std::wstring getGardenRevisitText(GameLanguage lang = LANG_KO);
std::vector<ScriptLine> getServantsGreetingSequence(GameLanguage lang = LANG_KO);
std::vector<ScriptLine> getServantsTopicSequence(int index, bool& outUnlockChamberlain, GameLanguage lang = LANG_KO);
std::wstring getStudyExamineDialogue(int index, GameLanguage lang = LANG_KO);
std::vector<ScriptLine> getAfternoonDeductionIntroSequence(GameLanguage lang = LANG_KO);
std::vector<ScriptLine> getDeductionTopicLeadInSequence(int step, GameLanguage lang = LANG_KO);
std::wstring getDeductionTopicPromptText(int step, GameLanguage lang = LANG_KO);
std::wstring getDeductionHintText(int step, GameLanguage lang = LANG_KO);
std::vector<ScriptLine> getDeductionPassSequence(int step, const std::wstring& aiFeedback, GameLanguage lang = LANG_KO);
std::vector<ScriptLine> getDay1EpilogueSequence(GameLanguage lang = LANG_KO);
std::wstring getDeductionFailDialogue(int step, const std::wstring& aiFeedback, GameLanguage lang = LANG_KO);
