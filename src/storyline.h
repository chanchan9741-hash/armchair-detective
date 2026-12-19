#pragma once

#include "game_types.h"
#include <vector>
#include <string>

// ============================================================================
// Storyline & Scenario Dialogue Manager (대사 1.txt 원문 기반)
// ============================================================================

// 법정기록 데이터베이스 (인물 프로필 및 증거품 목록)
void initStoryDatabase(std::vector<CharacterProfile>& profiles, std::vector<EvidenceItem>& evidences);

// 오프닝 스크립트 (대사 1.txt 원문)
std::vector<ScriptLine> getOpeningScript();

// 응접실 질문 시퀀스 (0: 서류내용, 1: 켈러경감, 2: 빅토리아, 3: 베네딕트, 4: 체임벌린&손도끼도난)
std::vector<ScriptLine> getReceptionTopicSequence(int index, bool& outHatchetLost);

// 정원 빅토리아 조우 시퀀스 (첫 방문)
std::vector<ScriptLine> getGardenSequence();

// 정원 재방문 안내 대사
std::wstring getGardenRevisitText();

// 하인들의 침소 발레리아 인사 시퀀스 (첫 방문)
std::vector<ScriptLine> getServantsGreetingSequence();

// 하인들의 침소 발레리아 심문 시퀀스 (0: 오늘사건, 1: 경찰불신, 2: 신고경위, 3: 아서각하&체임벌린해금)
std::vector<ScriptLine> getServantsTopicSequence(int index, bool& outUnlockChamberlain);

// 서재 조사 대사 (0: 초상화, 1: 마스킹테이프, 2: 서재문, 3: 창문)
std::wstring getStudyExamineDialogue(int index);

// 오후 5시 AI 추리 세션 도입부 시퀀스
std::vector<ScriptLine> getAfternoonDeductionIntroSequence();

// 과제 2, 3 질문 직전의 짧은 대화 (대사 1.txt 원문)
std::vector<ScriptLine> getDeductionTopicLeadInSequence(int step);

// 과제별 질문 프롬프트 텍스트 (0, 1, 2)
std::wstring getDeductionTopicPromptText(int step);

// 과제별 힌트 대사 (대사 1.txt 원문)
std::wstring getDeductionHintText(int step);

// 추리 통과 시퀀스 (과제 0, 1, 2 완료 - 대사 1.txt 원문)
std::vector<ScriptLine> getDeductionPassSequence(int step, const std::wstring& aiFeedback);

// 1일차 에필로그 시퀀스 (대사 1.txt 원문)
std::vector<ScriptLine> getDay1EpilogueSequence();

// 추리 실패 피드백 대사
std::wstring getDeductionFailDialogue(int step, const std::wstring& aiFeedback);
