#include "storyline.h"

namespace story_ko {
    void initStoryDatabase(std::vector<CharacterProfile>& profiles, std::vector<EvidenceItem>& evidences);
    std::vector<ScriptLine> getOpeningScript();
    std::vector<ScriptLine> getReceptionTopicSequence(int index, bool& outHatchetLost);
    std::vector<ScriptLine> getGardenSequence();
    std::wstring getGardenRevisitText();
    std::vector<ScriptLine> getServantsGreetingSequence();
    std::vector<ScriptLine> getServantsTopicSequence(int index, bool& outUnlockChamberlain);
    std::wstring getStudyExamineDialogue(int index);
    std::vector<ScriptLine> getAfternoonDeductionIntroSequence();
    std::vector<ScriptLine> getDeductionTopicLeadInSequence(int step);
    std::wstring getDeductionTopicPromptText(int step);
    std::wstring getDeductionHintText(int step);
    std::vector<ScriptLine> getDeductionPassSequence(int step, const std::wstring& aiFeedback);
    std::vector<ScriptLine> getDay1EpilogueSequence();
    std::wstring getDeductionFailDialogue(int step, const std::wstring& aiFeedback);
}

namespace story_en {
    void initStoryDatabase(std::vector<CharacterProfile>& profiles, std::vector<EvidenceItem>& evidences);
    std::vector<ScriptLine> getOpeningScript();
    std::vector<ScriptLine> getReceptionTopicSequence(int index, bool& outHatchetLost);
    std::vector<ScriptLine> getGardenSequence();
    std::wstring getGardenRevisitText();
    std::vector<ScriptLine> getServantsGreetingSequence();
    std::vector<ScriptLine> getServantsTopicSequence(int index, bool& outUnlockChamberlain);
    std::wstring getStudyExamineDialogue(int index);
    std::vector<ScriptLine> getAfternoonDeductionIntroSequence();
    std::vector<ScriptLine> getDeductionTopicLeadInSequence(int step);
    std::wstring getDeductionTopicPromptText(int step);
    std::wstring getDeductionHintText(int step);
    std::vector<ScriptLine> getDeductionPassSequence(int step, const std::wstring& aiFeedback);
    std::vector<ScriptLine> getDay1EpilogueSequence();
    std::wstring getDeductionFailDialogue(int step, const std::wstring& aiFeedback);
}

namespace story_ja {
    void initStoryDatabase(std::vector<CharacterProfile>& profiles, std::vector<EvidenceItem>& evidences);
    std::vector<ScriptLine> getOpeningScript();
    std::vector<ScriptLine> getReceptionTopicSequence(int index, bool& outHatchetLost);
    std::vector<ScriptLine> getGardenSequence();
    std::wstring getGardenRevisitText();
    std::vector<ScriptLine> getServantsGreetingSequence();
    std::vector<ScriptLine> getServantsTopicSequence(int index, bool& outUnlockChamberlain);
    std::wstring getStudyExamineDialogue(int index);
    std::vector<ScriptLine> getAfternoonDeductionIntroSequence();
    std::vector<ScriptLine> getDeductionTopicLeadInSequence(int step);
    std::wstring getDeductionTopicPromptText(int step);
    std::wstring getDeductionHintText(int step);
    std::vector<ScriptLine> getDeductionPassSequence(int step, const std::wstring& aiFeedback);
    std::vector<ScriptLine> getDay1EpilogueSequence();
    std::wstring getDeductionFailDialogue(int step, const std::wstring& aiFeedback);
}

void initStoryDatabase(std::vector<CharacterProfile>& profiles, std::vector<EvidenceItem>& evidences, GameLanguage lang) {
    if (lang == LANG_EN) story_en::initStoryDatabase(profiles, evidences);
    else if (lang == LANG_JA) story_ja::initStoryDatabase(profiles, evidences);
    else story_ko::initStoryDatabase(profiles, evidences);
}

std::vector<ScriptLine> getOpeningScript(GameLanguage lang) {
    if (lang == LANG_EN) return story_en::getOpeningScript();
    if (lang == LANG_JA) return story_ja::getOpeningScript();
    return story_ko::getOpeningScript();
}

std::vector<ScriptLine> getReceptionTopicSequence(int index, bool& outHatchetLost, GameLanguage lang) {
    if (lang == LANG_EN) return story_en::getReceptionTopicSequence(index, outHatchetLost);
    if (lang == LANG_JA) return story_ja::getReceptionTopicSequence(index, outHatchetLost);
    return story_ko::getReceptionTopicSequence(index, outHatchetLost);
}

std::vector<ScriptLine> getGardenSequence(GameLanguage lang) {
    if (lang == LANG_EN) return story_en::getGardenSequence();
    if (lang == LANG_JA) return story_ja::getGardenSequence();
    return story_ko::getGardenSequence();
}

std::wstring getGardenRevisitText(GameLanguage lang) {
    if (lang == LANG_EN) return story_en::getGardenRevisitText();
    if (lang == LANG_JA) return story_ja::getGardenRevisitText();
    return story_ko::getGardenRevisitText();
}

std::vector<ScriptLine> getServantsGreetingSequence(GameLanguage lang) {
    if (lang == LANG_EN) return story_en::getServantsGreetingSequence();
    if (lang == LANG_JA) return story_ja::getServantsGreetingSequence();
    return story_ko::getServantsGreetingSequence();
}

std::vector<ScriptLine> getServantsTopicSequence(int index, bool& outUnlockChamberlain, GameLanguage lang) {
    if (lang == LANG_EN) return story_en::getServantsTopicSequence(index, outUnlockChamberlain);
    if (lang == LANG_JA) return story_ja::getServantsTopicSequence(index, outUnlockChamberlain);
    return story_ko::getServantsTopicSequence(index, outUnlockChamberlain);
}

std::wstring getStudyExamineDialogue(int index, GameLanguage lang) {
    if (lang == LANG_EN) return story_en::getStudyExamineDialogue(index);
    if (lang == LANG_JA) return story_ja::getStudyExamineDialogue(index);
    return story_ko::getStudyExamineDialogue(index);
}

std::vector<ScriptLine> getAfternoonDeductionIntroSequence(GameLanguage lang) {
    if (lang == LANG_EN) return story_en::getAfternoonDeductionIntroSequence();
    if (lang == LANG_JA) return story_ja::getAfternoonDeductionIntroSequence();
    return story_ko::getAfternoonDeductionIntroSequence();
}

std::vector<ScriptLine> getDeductionTopicLeadInSequence(int step, GameLanguage lang) {
    if (lang == LANG_EN) return story_en::getDeductionTopicLeadInSequence(step);
    if (lang == LANG_JA) return story_ja::getDeductionTopicLeadInSequence(step);
    return story_ko::getDeductionTopicLeadInSequence(step);
}

std::wstring getDeductionTopicPromptText(int step, GameLanguage lang) {
    if (lang == LANG_EN) return story_en::getDeductionTopicPromptText(step);
    if (lang == LANG_JA) return story_ja::getDeductionTopicPromptText(step);
    return story_ko::getDeductionTopicPromptText(step);
}

std::wstring getDeductionHintText(int step, GameLanguage lang) {
    if (lang == LANG_EN) return story_en::getDeductionHintText(step);
    if (lang == LANG_JA) return story_ja::getDeductionHintText(step);
    return story_ko::getDeductionHintText(step);
}

std::vector<ScriptLine> getDeductionPassSequence(int step, const std::wstring& aiFeedback, GameLanguage lang) {
    if (lang == LANG_EN) return story_en::getDeductionPassSequence(step, aiFeedback);
    if (lang == LANG_JA) return story_ja::getDeductionPassSequence(step, aiFeedback);
    return story_ko::getDeductionPassSequence(step, aiFeedback);
}

std::vector<ScriptLine> getDay1EpilogueSequence(GameLanguage lang) {
    if (lang == LANG_EN) return story_en::getDay1EpilogueSequence();
    if (lang == LANG_JA) return story_ja::getDay1EpilogueSequence();
    return story_ko::getDay1EpilogueSequence();
}

std::wstring getDeductionFailDialogue(int step, const std::wstring& aiFeedback, GameLanguage lang) {
    if (lang == LANG_EN) return story_en::getDeductionFailDialogue(step, aiFeedback);
    if (lang == LANG_JA) return story_ja::getDeductionFailDialogue(step, aiFeedback);
    return story_ko::getDeductionFailDialogue(step, aiFeedback);
}
