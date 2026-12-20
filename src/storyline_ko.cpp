#include "storyline.h"

namespace story_ko {

// ============================================================================
// 법정기록 데이터베이스 (등장인물 정리 및 단서 메모 - 대사 1.txt 원문 기반)
// ============================================================================

void initStoryDatabase(std::vector<CharacterProfile>& profiles, std::vector<EvidenceItem>& evidences) {
    profiles = {
        { L"protagonist", L"나", L"루시엔 탐정사무소의 현장 조수", L"루시엔 탐정사무소의 현장 조수(플레이어). 현장을 직접 발로 뛰며 단서와 증언을 수집한다.", true },
        { L"lucien", L"루시엔", L"천재 안락의자 탐정", L"천재 안락의자 탐정. 안락의자에서 사색하며, 조수가 가져온 단서들의 모순을 연역적으로 추리한다.", true },
        { L"arthur", L"아서 각하 (아서 블랙우드)", L"[피해자] 서비톤의 백작", L"서비톤의 백작이자 철도 산업의 거물. 새벽 2시 서재에서 피살되었다.", false },
        { L"william", L"윌리엄", L"[의뢰인] 서비톤 가문의 하인", L"서비톤 가문의 하인. 사건의 진상을 밝혀달라며 루시엔 사무소를 찾아왔다.", false },
        { L"victoria", L"빅토리아", L"[용의자 1] 아서 각하의 조카", L"아서 각하의 조카이자 베네딕트 경의 딸. 아침에 서재 문을 열었다가 시신을 발견했다.", false },
        { L"chamberlain", L"체임벌린 박사 (앤드루 체임벌린)", L"[용의자 2] 서비톤 기업연합회 회장", L"서비톤 철도의 수석 엔지니어이자 기업연합회 회장. 차세대 증기 특허권과 철도 부설권을 두고 아서 각하와 심하게 다퉜다.", false },
        { L"benedict", L"베네딕트 경", L"아서 각하의 동생 · 사업가", L"아서 각하의 동생이자 빅토리아의 아버지. 아서 각하의 지원을 받아 신대륙 '뉴아틀라스'에서 무역 사업을 진행 중이다.", false },
        { L"keller", L"켈러 경감", L"제국 경찰 수사관 (3급 경찰)", L"사건 현장을 통제하며 루시엔 일행을 경계하지만 정보 공유를 약속한다.", false },
        { L"valeria", L"발레리아", L"서비톤 가문의 하녀장", L"엄격하고 위압적이며, 무능한 제국 경찰을 극도로 불신하여 사설탐정 고용을 강하게 주도했다.", false }
    };

    evidences = {
        { L"newspaper", L"오늘의 조간신문", L"[신문 기사]", L"2129년 6월 21일 수요일 Praecipui. 오늘 새벽 2시 경. 아서 각하께서 자신의 서재에서 정체불명의 괴한에게 피살되었다.", false },
        { L"crime_scene_tape", L"사망 현장 마스킹 테이프", L"[현장 흔적]", L"서비톤 저택의 서재. 아서 각하의 시신이 있던 자리에 마스킹 테이프로 표시되어 있다. 시신은 오늘 아침 경찰이 세레누스 공작병원으로 이송했다.", false },
        { L"portrait", L"아서 각하의 초상화", L"[서재 단서]", L"벽난로 위에 걸려 있는 황동 훈장을 단 위엄 있는 서비톤 백작 아서의 대형 초상화.", false },
        { L"memo_cause", L"[메모] 피해자 사인 및 범인 체격", L"[응접실 조사]", L"피해자는 새벽 2시 사망. 앉은 자세에서 손도끼로 오른쪽 목 경동맥 부근을 가격당한 것으로 보인다. 범인은 최소 160cm 이상으로 추정된다.", false },
        { L"memo_victoria", L"[메모] 빅토리아 양의 서재 방문", L"[응접실 조사]", L"빅토리아 양은 사건 당일 서재를 방문했으며 아서 각하의 시신을 발견했다. 방문 목적은 알 수 없음.", false },
        { L"memo_benedict", L"[메모] 베네딕트 씨의 신대륙 사업", L"[응접실 조사]", L"베네딕트 씨는 아서 각하의 지원을 받아 신대륙에서 무역 사업을 하고 있다.", false },
        { L"memo_hatchet_lost", L"[메모] 손도끼 분실", L"[돌발 사건]", L"켈러 경감은 손도끼를 분실했다.", false },
        { L"memo_alibi", L"[메모] 사건 당시 근무자 알리바이", L"[하인 침소]", L"사건 당시 야간 근무자들은 모두 자고 있었으며 보초병들은 포커를 치고 있었다.", false },
        { L"memo_crime_scene_state", L"[메모] 사건 신고 및 서재 상태", L"[하인 침소]", L"사건은 오늘 아침 7시경에 신고되었다. 발견 당시 아서 각하는 2층 서재에서 쓰러져 있었다. 서재에는 몸싸움의 흔적이 있다.", false },
        { L"memo_chamberlain_conflict", L"[메모] 앤드루 체임벌린과의 갈등", L"[하인 침소]", L"아서 각하는 앤드루 체임벌린이 서비톤의 통치권을 흔들려고 한다고 주장했다. 철도 부설권을 두고 갈등이 있었던 것으로 추정된다.", false },
        { L"memo_deduction_1", L"[메모] 서재 난장판의 진실", L"[추리 완료]", L"서재의 난장판은 몸싸움의 흔적이 아니라 사후 위장이거나 무언가를 찾으려 뒤진 흔적이다.", false },
        { L"memo_deduction_2", L"[메모] 빅토리아의 서재 방문 이유", L"[추리 완료]", L"빅토리아 양이 서재에 간 이유는 신대륙의 아버지(베네딕트)가 보낸 편지를 확인하기 위함이었다.", false },
        { L"memo_deduction_3", L"[메모] 손도끼 절도범", L"[추리 완료]", L"손도끼를 훔쳐 간 자는 저택 내부 사정을 훤히 아는 인물이거나 경찰을 움직일 수 있는 자다.", false }
    };
}

// ============================================================================
// 오프닝 스크립트 (대사 1.txt 17~82행 원문)
// ============================================================================

std::vector<ScriptLine> getOpeningScript() {
    return {
        // 0
        { L"나레이션", L"2129년, 론니디아.\n가벼운 비가 내리는 론니디아의 거리, 실비우스 거리의 작은 상가건물의 문을 열고 들어선다.", EXPR_IDLE, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_NONE, L"", L"", false, BG_OFFICE },
        // 1
        { L"나레이션", L"*짤랑*", EXPR_IDLE, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_NONE, L"", L"", true, BG_OFFICE },
        // 2
        { L"루시엔", L"아 마침내 왔군 그래! 조수 군, 오늘 아침에 나온 이 신문 봤나?", EXPR_IDLE, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_OFFICE },
        // 3
        { L"나레이션", L"루시엔은 탁상에 앉은 나에게 신문을 건네주며 말했다.", EXPR_IDLE, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_NONE, L"", L"", false, BG_OFFICE },
        // 4
        { L"루시엔", L"서비톤에서 살인 사건이 일어난 모양이야...", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_OFFICE },
        // 5
        { L"신문 기사", L"나는 신문을 집어 들고 사건의 내용을 읽어본다.\n2129년 6월 21일 수요일 Praecipui.\n오늘 새벽 2시 경. 아서 각하께서 자신의 서재에서 정체불명의 괴한에게 피살되었다. 현재 제국 경찰은 용의자를 특정하기 위해 수사를 진행 중이지만....", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"arthur", L"newspaper", true, BG_OFFICE },
        // 6
        { L"나", L"아서 각하..? 아서 각하는 서비톤의 백작이시잖아요.", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"", L"", false, BG_OFFICE },
        // 7
        { L"루시엔", L"맞아... 아주 큰일이지...\n    -하지만 이것보다 더 큰일이 일어났단 말이지....", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_OFFICE },
        // 8
        { L"나", L"네? 무슨 일인데요??", EXPR_SHOCKED, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"", L"", false, BG_OFFICE },
        // 9
        { L"루시엔", L"사실... 방금 서비톤의 하인이 이 사무소를 다녀갔어. 사건을 해결해 달라고 부탁하더군.", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"william", L"", true, BG_OFFICE },
        // 10
        { L"나", L"네? 이 건을요??", EXPR_SHOCKED, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"", L"", false, BG_OFFICE },
        // 11
        { L"루시엔", L"맞아! 우선 서비톤으로 가보자고.", EXPR_OBJECTION, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", true, BG_OFFICE },
        // 12 (저택 문 앞)
        { L"나레이션", L"2129년 6월 21일 수요일 아침. 서비톤 저택 문 앞", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_WILLIAM, CHAR_NONE, L"", L"", false, BG_MANSION_GATE },
        // 13
        { L"나", L"안녕하십니까. 루시엔 탐정사무소에서 왔습니다.", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_WILLIAM, CHAR_PROTAGONIST, L"", L"", false, BG_MANSION_GATE },
        // 14
        { L"윌리엄", L"안녕하십니까. 서비톤 가문의 하인 윌리엄이라고 합니다. 우선 사건 현장을 보여드리겠습니다.", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_WILLIAM, CHAR_WILLIAM, L"", L"", false, BG_MANSION_GATE },
        // 15 (서재 이동)
        { L"나레이션", L"서비톤 저택으로 이동한다.\n서비톤 저택의 서재. 아서 각하의 시신이 있던 자리에 마스킹 테이프로 표시되어 있다.", EXPR_THINKING, CHAR_LUCIEN, CHAR_WILLIAM, CHAR_NONE, L"", L"crime_scene_tape", true, BG_CRIME_SCENE },
        // 16
        { L"루시엔", L"윌리엄 씨. 시신은 언제 치워졌습니까?", EXPR_THINKING, CHAR_LUCIEN, CHAR_WILLIAM, CHAR_LUCIEN, L"", L"", false, BG_CRIME_SCENE },
        // 17
        { L"윌리엄", L"오늘 아침에 경찰이 치웠습니다. 현재 세레누스 공작병원에 안치되어 있습니다.", EXPR_THINKING, CHAR_LUCIEN, CHAR_WILLIAM, CHAR_WILLIAM, L"", L"", false, BG_CRIME_SCENE },
        // 18
        { L"루시엔", L"장례 준비는 어떻게 되어가고 있습니까?", EXPR_THINKING, CHAR_LUCIEN, CHAR_WILLIAM, CHAR_LUCIEN, L"", L"", false, BG_CRIME_SCENE },
        // 19
        { L"윌리엄", L"장례는 다음 주 토요일에 열릴 예정입니다.", EXPR_IDLE, CHAR_LUCIEN, CHAR_WILLIAM, CHAR_WILLIAM, L"", L"", false, BG_CRIME_SCENE },
        // 20
        { L"루시엔", L"... 알겠습니다. 자, 조수 군, 사건 현장을 한번 둘러보자고.", EXPR_IDLE, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_CRIME_SCENE },
        // 21
        { L"나레이션", L"서재 내부로 들어가 본다.\n벽난로 위에는 아서 각하의 초상화가 걸려있다.", EXPR_THINKING, CHAR_LUCIEN, CHAR_WILLIAM, CHAR_NONE, L"", L"portrait", true, BG_PORTRAIT_ZOOM },
        // 22
        { L"나", L"윌리엄 씨. 살해된 아서 각하를 처음 발견한 사람은 누구였습니까?", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_WILLIAM, CHAR_PROTAGONIST, L"", L"", false, BG_CRIME_SCENE },
        // 23
        { L"윌리엄", L"빅토리아 양이었습니다. 아침에 서재 문을 열었다가 시신을 발견했습니다.", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_WILLIAM, CHAR_WILLIAM, L"victoria", L"", true, BG_CRIME_SCENE },
        // 24
        { L"나", L"빅토리아 양은 피해자와 어떤 관계였습니까?", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_WILLIAM, CHAR_PROTAGONIST, L"", L"", false, BG_CRIME_SCENE },
        // 25
        { L"윌리엄", L"아서 각하의 조카이십니다. 아서 각하의 동생 베네딕트 경의 딸이시지요.", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_WILLIAM, CHAR_WILLIAM, L"benedict", L"", false, BG_CRIME_SCENE },
        // 26
        { L"루시엔", L"베네딕트 경께서는 어디 계시길래 딸을 이곳에 맡기신 겁니까?", EXPR_THINKING, CHAR_LUCIEN, CHAR_WILLIAM, CHAR_LUCIEN, L"", L"", false, BG_CRIME_SCENE },
        // 27
        { L"윌리엄", L"베네딕트 경은 지난주에 서비톤을 떠나 신대륙의 뉴아틀라스로 가셨습니다. 아무래도 신대륙은 아이에게 좋은 환경이 아니니까요.", EXPR_IDLE, CHAR_LUCIEN, CHAR_WILLIAM, CHAR_WILLIAM, L"", L"", false, BG_CRIME_SCENE },
        // 28 (켈러 경감 난입)
        { L"나레이션", L"그때 서재 문이 열리며 한 남자가 들어온다.", EXPR_SHOCKED, CHAR_LUCIEN, CHAR_KELLER, CHAR_NONE, L"", L"", true, BG_CRIME_SCENE },
        // 29
        { L"켈러 경감", L"아아니---! 윌리엄 씨. 결국엔 사설탐정을 고용하신 겁니까---! 저희 제국 경찰이 그렇게나 미덥지 못했단 말입니까---!", EXPR_SHOCKED, CHAR_WILLIAM, CHAR_KELLER, CHAR_KELLER, L"keller", L"", true, BG_CRIME_SCENE },
        // 30
        { L"루시엔", L"켁...! 하필이면 켈러 경감이야..?", EXPR_SHOCKED, CHAR_LUCIEN, CHAR_KELLER, CHAR_LUCIEN, L"", L"", false, BG_CRIME_SCENE },
        // 31
        { L"켈러 경감", L"그것도 하필이면 루시엔을...! 이번에도 맨날 저희가 죽어라고 조사한 증거들 한번 훑어보고 범인만 쏙 빼갈 셈이십니까----!", EXPR_SHOCKED, CHAR_LUCIEN, CHAR_KELLER, CHAR_KELLER, L"", L"", false, BG_CRIME_SCENE },
        // 32
        { L"루시엔", L"에이 왜 이러십니까~ 서로 도우면 좋은 거 아니겠습니까~?", EXPR_SMUG, CHAR_LUCIEN, CHAR_KELLER, CHAR_LUCIEN, L"", L"", false, BG_CRIME_SCENE },
        // 33
        { L"켈러 경감", L"안 됩니다!!!!!!! 이렇게 항상 제국 경찰의 공을 사설탐정에게 빼앗기니 점점 제국 경찰의 권위와 명예가 바닥으로 떨어지고 있습니다!!!!", EXPR_SHOCKED, CHAR_LUCIEN, CHAR_KELLER, CHAR_KELLER, L"", L"", false, BG_CRIME_SCENE },
        // 34 (발레리아 일갈)
        { L"발레리아", L"모두 조용히 하세요!", EXPR_SHOCKED, CHAR_VALERIA, CHAR_KELLER, CHAR_VALERIA, L"valeria", L"", true, BG_CRIME_SCENE },
        // 35
        { L"나레이션", L"갑작스럽게 들리는 고함 소리에 서재는 찬물을 끼얹은 듯 조용해졌다.", EXPR_SHOCKED, CHAR_VALERIA, CHAR_KELLER, CHAR_NONE, L"", L"", false, BG_CRIME_SCENE },
        // 36
        { L"발레리아", L"주인님이 돌아가신 상황에서 이게 무슨 소란이십니까!!", EXPR_SHOCKED, CHAR_VALERIA, CHAR_KELLER, CHAR_VALERIA, L"", L"", false, BG_CRIME_SCENE },
        // 37
        { L"켈러 경감", L"켁...! 발레리아 여사...", EXPR_SHOCKED, CHAR_VALERIA, CHAR_KELLER, CHAR_KELLER, L"", L"", false, BG_CRIME_SCENE },
        // 38
        { L"나", L"(어째 새로운 사람이 등장할 때마다 숨이 턱 막히네..)", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_KELLER, CHAR_PROTAGONIST, L"", L"", false, BG_CRIME_SCENE },
        // 39
        { L"발레리아", L"애초에 당신네들이 사건만 잘 해결했다면 이렇게 사설탐정을 고용할 필요가 없었을 거 아닙니까? 켈러 경감께서는 이번 살인 사건의 범인 색출에나 집중하십시오!!", EXPR_SHOCKED, CHAR_VALERIA, CHAR_KELLER, CHAR_VALERIA, L"", L"", false, BG_CRIME_SCENE },
        // 40
        { L"나레이션", L"발레리아 여사는 문을 쾅 닫고 나갔다.", EXPR_IDLE, CHAR_LUCIEN, CHAR_KELLER, CHAR_NONE, L"", L"", true, BG_CRIME_SCENE },
        // 41
        { L"윌리엄", L"...방금 저분은 서비톤 가문의 하녀장 발레리아라고 합니다. 여러분들을 고용하는 것을 강하게 주장하셨죠.", EXPR_IDLE, CHAR_LUCIEN, CHAR_WILLIAM, CHAR_WILLIAM, L"", L"", false, BG_CRIME_SCENE },
        // 42
        { L"켈러 경감", L"... 근데 발레리아 여사는 어떻게 루시엔 당신을 알고 있는 겁니까?", EXPR_THINKING, CHAR_LUCIEN, CHAR_KELLER, CHAR_KELLER, L"", L"", false, BG_CRIME_SCENE },
        // 43
        { L"루시엔", L"우리야 뭐 워낙에 유명하잖아요~", EXPR_SMUG, CHAR_LUCIEN, CHAR_KELLER, CHAR_LUCIEN, L"", L"", false, BG_CRIME_SCENE },
        // 44
        { L"켈러 경감", L"흥. 어디 한번 열심히 해보십쇼.", EXPR_THINKING, CHAR_LUCIEN, CHAR_KELLER, CHAR_KELLER, L"", L"", false, BG_CRIME_SCENE },
        // 45
        { L"루시엔", L"켈러 경감, 그러지 말고 우리와 정보 공유를 하는 건 어떠세요? 우리야 뭐 의뢰비만 받으면 되니까...", EXPR_SMUG, CHAR_LUCIEN, CHAR_KELLER, CHAR_LUCIEN, L"", L"", false, BG_CRIME_SCENE },
        // 46
        { L"루시엔", L"그리고 백작가에서 황제의 경찰을 못 믿고 사설탐정을 고용했다는 이야기가 돌면 서비톤에서도 별로 좋지 않잖아요?", EXPR_SMUG, CHAR_LUCIEN, CHAR_KELLER, CHAR_LUCIEN, L"", L"", false, BG_CRIME_SCENE },
        // 47
        { L"루시엔", L"그러니 우리끼리 사이좋게 지내봅시다~", EXPR_SMUG, CHAR_LUCIEN, CHAR_KELLER, CHAR_LUCIEN, L"", L"", false, BG_CRIME_SCENE },
        // 48
        { L"켈러 경감", L"...흥. 보고서에는 루시엔 씨의 공을 하나도 안 적을 테니 마음대로 해보십쇼.", EXPR_THINKING, CHAR_LUCIEN, CHAR_KELLER, CHAR_KELLER, L"", L"", false, BG_CRIME_SCENE },
        // 49
        { L"루시엔", L"그래도 상관없으니까 이번에는 같이 힘을 합쳐보자고요~", EXPR_SMUG, CHAR_LUCIEN, CHAR_KELLER, CHAR_LUCIEN, L"", L"", false, BG_CRIME_SCENE },
        // 50
        { L"켈러 경감", L"...알겠습니다.", EXPR_IDLE, CHAR_LUCIEN, CHAR_KELLER, CHAR_KELLER, L"", L"", false, BG_CRIME_SCENE },
        // 51
        { L"나레이션", L"켈러 경감은 서류 뭉치를 툭 던져주었다.", EXPR_IDLE, CHAR_LUCIEN, CHAR_KELLER, CHAR_NONE, L"", L"", true, BG_CRIME_SCENE },
        // 52
        { L"켈러 경감", L"우리가 지금까지 조사한 내용이오. 다 읽었으면 돌려주시오.", EXPR_IDLE, CHAR_LUCIEN, CHAR_KELLER, CHAR_KELLER, L"", L"", false, BG_CRIME_SCENE },
        // 53
        { L"루시엔", L"네 알겠어요~", EXPR_SMUG, CHAR_LUCIEN, CHAR_KELLER, CHAR_LUCIEN, L"", L"", false, BG_CRIME_SCENE },
        // 54
        { L"나레이션", L"루시엔과 나는 서류 뭉치를 받아들고 응접실로 이동했다.", EXPR_IDLE, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_NONE, L"", L"", false, BG_STUDY },
        // 55
        { L"루시엔", L"우선 나는 여기서 정보들을 훑어보고 있겠네. 조수 군은 저택을 한번 둘러보도록 하게.", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
        // 56
        { L"나", L"결국 몸 쓰는 일은 제 몫인 건가요...", EXPR_IDLE, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"", L"", false, BG_STUDY },
        // 57
        { L"루시엔", L"후후후. 잘 부탁하네~", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
        // 58 (오후 1시 전환)
        { L"시스템 안내", L"2129년 6월 21일 오후 1시\n저택 곳곳을 이동하며 단서와 증언을 수집할 수 있습니다.", EXPR_IDLE, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_NONE, L"", L"", true, BG_STUDY }
    };
}

// ============================================================================
// 응접실 질문 시퀀스 (대사 1.txt 89~152행 원문)
// ============================================================================

std::vector<ScriptLine> getReceptionTopicSequence(int index, bool& outHatchetLost) {
    outHatchetLost = false;
    if (index == 0) {
        // 1. 서류의 내용은 어떤가요?
        return {
            { L"루시엔", L"흠. 켈러 경감도 나름대로 열심히 조사한 것 같네. 사건이 신고된 지 반나절 정도밖에 되지 않았는데 벌써 이만큼이나 조사했어.", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"나", L"아무래도 백작이 연루된 사건이니까요. 세레누스 저하께서도 이 일에 관심이 많으실 겁니다.", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"", L"", false, BG_STUDY },
            { L"루시엔", L"아무래도 세레누스 저하의 방계 가문이니 말이지...", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"루시엔", L"어쨌든 켈러 경감의 조사에 의하면 아서 각하의 주요 사인은 손도끼로 인한 경동맥 파열인가 봐. 앉아 있는 채로 등 뒤에서 찍힌 걸 보면 범인은 최소한 키가 160cm 이상은 되겠지.", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", true, BG_STUDY },
            { L"메모 추가", L"피해자는 새벽 2시 사망. 앉은 자세에서 손도끼로 오른쪽 목 경동맥 부근을 가격당한 것으로 보인다. 범인은 최소 160cm 이상으로 추정된다.", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_NONE, L"", L"memo_cause", true, BG_STUDY }
        };
    } else if (index == 1) {
        // 2. 켈러 경감과 아는 사이신가요?
        return {
            { L"루시엔", L"조수 군은 켈러 경감이랑 만나본 적 없나? 벌써 일한 지 몇 달이나 됐잖아?", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"나", L"켈러 경감은 고사하고 탐정님이 일하시는 것도 처음 보는데요...", EXPR_IDLE, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"", L"", false, BG_STUDY },
            { L"루시엔", L"후후, 요즘은 꽤나 한가했으니 그럴 만도 하지.", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"루시엔", L"그래도 우리가 일이 없다는 건 오히려 좋은 거 아니겠어?", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"루시엔", L"켈러 경감은 론니디아 동부경찰서의 3급 경찰이지. 강력범죄 전담이라서 우리랑은 자주 만날 거야.", EXPR_IDLE, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"루시엔", L"우리의 명성이 올라갈수록 그러는 동안 제국 경찰은 뭘 하고 있었냐는 목소리가 커지니 켈러 경감도 우리가 껄끄러울 수밖에.", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"루시엔", L"하지만 사람 자체가 나쁜 건 아니야. 그의 입장도 충분히 이해할 수 있지.", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY }
        };
    } else if (index == 2) {
        // 3. 빅토리아 양에 대해서
        return {
            { L"루시엔", L"아, 빅토리아 양을 만났나? 여기 그녀의 진술서가 있어. 굳이 나쁜 기억을 들춰낼 필요는 없겠지. 마음을 추스를 때까지 추궁하지는 말자고.", EXPR_IDLE, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"루시엔", L"여기 이 진술서에 따르면 아침에 왕립학교에 가기 전 서재에 들렀는데 아서 각하의 시신을 발견했다고 하더군.", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"나", L"서재에 아이가 볼 만한 책은 없어 보이던데요...", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"", L"", false, BG_STUDY },
            { L"루시엔", L"후후. 그녀가 서재에 볼일이 있었던 건 어른들만 읽을 수 있는 책을 몰래 보기 위함이었을지도 모르지.", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"나", L"(행정과 종교 관련 책밖에 없어 보이던데..)", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"", L"", false, BG_STUDY },
            { L"메모 추가", L"빅토리아 양은 사건 당일 서재를 방문했으며 아서 각하의 시신을 발견했다. 방문 목적은 알 수 없음.", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_NONE, L"", L"memo_victoria", true, BG_STUDY }
        };
    } else if (index == 3) {
        // 4. 베네딕트 씨에 대해서
        return {
            { L"나", L"베네딕트 씨는 어째서 뉴아틀라스로 가신 걸까요?", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"", L"", false, BG_STUDY },
            { L"루시엔", L"후후후. 그걸 나도 방금 알게 됐네.", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"루시엔", L"아서 각하의 서류를 정리하다가 우연히 편지를 발견했거든.", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"나", L"편지요?", EXPR_SHOCKED, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"", L"", false, BG_STUDY },
            { L"루시엔", L"그래. 아무래도 아서 각하의 지원을 받아서 신대륙에서 무역 사업을 꽤나 크게 벌인 모양이야.", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"루시엔", L"이제 이 구대륙에서 파먹을 만한 사업은 많이 없으니 말이야.", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"나", L"귀족가의 차남이 기름투성이 공장 자본가가 되는 건 아무래도 원하지 않았을 테니까요.", EXPR_IDLE, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"", L"", false, BG_STUDY },
            { L"루시엔", L"어쨌든 신대륙은 기회의 땅이니까 말이야. 하지만 그만큼 문명이 미치지 않은 곳이기도 하니 위험한 일도 많을 테고.", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"나", L"그래서 빅토리아 양을 이곳에 남겨둔 거군요.", EXPR_IDLE, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"", L"", false, BG_STUDY },
            { L"메모 추가", L"베네딕트 씨는 아서 각하의 지원을 받아 신대륙에서 무역 사업을 하고 있다.", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_NONE, L"", L"memo_benedict", true, BG_STUDY }
        };
    } else if (index == 4) {
        // 5. 앤드루 체임벌린에 대해서 -> 손도끼 분실 난입
        outHatchetLost = true;
        return {
            { L"나", L"발레리아 씨는 체임벌린이 아서 각하를 살해할 동기가 충분하다고 생각하는 것 같던데요.", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"", L"", false, BG_STUDY },
            { L"루시엔", L"음... 체임벌린과 아서 각하의 관계는 유명하지.", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"루시엔", L"하지만 아서 각하께서 살해당했을 때 체임벌린이 가장 의심받을 게 뻔한 상황에서 그런 위험까지 지고 아서 각하를 살해했을까?", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"나", L"확실히 그렇죠. 결국 철도 부설권은 세레누스 저하께서 주시는 것이니까 말입니다.", EXPR_IDLE, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"", L"", false, BG_STUDY },
            { L"루시엔", L"이번 사건으로 인해 가장 큰 이득을 볼 사람은 체임벌린이 아니야. 그리고 아서 각하께서 재혼을 하지 않은 이유는 정말 뭐였을까?", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"나", L"(아침 드라마를 너무 많이 들으신 거 아닌가..)", EXPR_IDLE, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"", L"", false, BG_STUDY },
            { L"루시엔", L"아서 각하의 외가 쪽도 한번 조사해 봐야겠어. 조수 군은 계속 여기를 조사해 줘.", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"켈러 경감", L"아아니--! 당신들! 여기서 뭐 하고 있습니까!!!!", EXPR_SHOCKED, CHAR_LUCIEN, CHAR_KELLER, CHAR_KELLER, L"", L"", true, BG_STUDY },
            { L"나", L"누가 각하를 살해했는지에 대해서 이야기 중이었습니다.", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_KELLER, CHAR_PROTAGONIST, L"", L"", false, BG_STUDY },
            { L"켈러 경감", L"그런 건 됐습니다!! 빨리 증거품이나 내놓으십쇼!!!!", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_KELLER, CHAR_KELLER, L"", L"", false, BG_STUDY },
            { L"나", L"네?? (이 사람, 무슨 강도야?)", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_KELLER, CHAR_PROTAGONIST, L"", L"", false, BG_STUDY },
            { L"켈러 경감", L"증거품 정보를 공유한다고 했지 몰래 증거품을 훔쳐 가도 된다고 한 적은 없습니다!!!!!", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_KELLER, CHAR_KELLER, L"", L"", false, BG_STUDY },
            { L"나", L"훔치긴 뭘 훔칩니까!", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_KELLER, CHAR_PROTAGONIST, L"", L"", false, BG_STUDY },
            { L"켈러 경감", L"...? 손도끼 가져가신 거 아닙니까?", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_KELLER, CHAR_KELLER, L"", L"", false, BG_STUDY },
            { L"루시엔", L"??? 그걸 도둑맞았다고요?", EXPR_SHOCKED, CHAR_LUCIEN, CHAR_KELLER, CHAR_LUCIEN, L"", L"", true, BG_STUDY },
            { L"나레이션", L"켈러 경감의 낯빛이 순식간에 어두워지고 식은땀을 흘리기 시작했다...", EXPR_SHOCKED, CHAR_LUCIEN, CHAR_KELLER, CHAR_NONE, L"", L"", false, BG_STUDY },
            { L"켈러 경감", L"...? ....? ........?", EXPR_SHOCKED, CHAR_LUCIEN, CHAR_KELLER, CHAR_KELLER, L"", L"", false, BG_STUDY },
            { L"켈러 경감", L"아.", EXPR_SHOCKED, CHAR_LUCIEN, CHAR_KELLER, CHAR_KELLER, L"", L"", true, BG_STUDY },
            { L"나레이션", L"켈러 경감은 순식간에 뒤돌아서 뛰쳐나갔다.", EXPR_IDLE, CHAR_LUCIEN, CHAR_KELLER, CHAR_NONE, L"", L"", true, BG_STUDY },
            { L"켈러 경감", L"증거품 관리하고 있던 2급 경찰들은 뭘 하고 있었나!!!! 빨리 손도끼를 찾아!!!!!!!!", EXPR_SHOCKED, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_NONE, L"", L"", true, BG_STUDY },
            { L"루시엔", L"손도끼가 가장 중요한 증거품 아니었나? 어떻게 관리를 했길래..", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"나", L"발레리아 씨의 경찰에 대한 불신도 이해가 가네요.", EXPR_IDLE, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"", L"", false, BG_STUDY },
            { L"메모 추가", L"켈러 경감은 손도끼를 분실했다.", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_NONE, L"", L"memo_hatchet_lost", true, BG_STUDY }
        };
    }
    return {};
}

// ============================================================================
// 정원 빅토리아 조우 시퀀스 (대사 1.txt 162~179행 원문)
// ============================================================================

std::vector<ScriptLine> getGardenSequence() {
    return {
        { L"나레이션", L"훌쩍 훌쩍...", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VICTORIA, CHAR_NONE, L"", L"", false, BG_WINDOW_ZOOM },
        { L"나", L"(저기서 훌쩍이는 사람은..)", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_VICTORIA, CHAR_PROTAGONIST, L"", L"", false, BG_WINDOW_ZOOM },
        { L"나레이션", L"우는 소리를 따라가 보니 정원의 조각상 뒤에서 어떤 아이가 웅크린 채 울고 있다.", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VICTORIA, CHAR_NONE, L"", L"", false, BG_WINDOW_ZOOM },
        { L"나", L"저기... 누구니?", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VICTORIA, CHAR_PROTAGONIST, L"", L"", false, BG_WINDOW_ZOOM },
        { L"나레이션", L"아이는 나를 보고 깜짝 놀라며 뒤로 물러선다.", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_VICTORIA, CHAR_NONE, L"", L"", true, BG_WINDOW_ZOOM },
        { L"빅토리아", L"힉! 으...응.. 누구신가요...?", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_VICTORIA, CHAR_VICTORIA, L"", L"", false, BG_WINDOW_ZOOM },
        { L"나", L"나는 루시엔 탐정사무소의 조수야. 이번 사건의 범인을 찾고 있어.", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VICTORIA, CHAR_PROTAGONIST, L"", L"", false, BG_WINDOW_ZOOM },
        { L"나레이션", L"아이의 낯빛이 순식간에 어두워졌다.", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_VICTORIA, CHAR_NONE, L"", L"", false, BG_WINDOW_ZOOM },
        { L"나", L"(그러고 보니 오늘 최초로 아서 각하의 시신을 발견한 게 빅토리아 양이라고 했지..)", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_VICTORIA, CHAR_PROTAGONIST, L"", L"", false, BG_WINDOW_ZOOM },
        { L"나", L"혹시 빅토리아 양이신가요?", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VICTORIA, CHAR_PROTAGONIST, L"", L"", false, BG_WINDOW_ZOOM },
        { L"빅토리아", L"네 맞아요...", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VICTORIA, CHAR_VICTORIA, L"", L"", false, BG_WINDOW_ZOOM },
        { L"나", L"(아무래도 심리적 충격이 큰 모양이야..)", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_VICTORIA, CHAR_PROTAGONIST, L"", L"", false, BG_WINDOW_ZOOM },
        { L"나", L"(경찰 쪽에서 조사를 했을 테니 괜히 힘든 기억을 들춰내 봤자겠지?)", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_VICTORIA, CHAR_PROTAGONIST, L"", L"", false, BG_WINDOW_ZOOM },
        { L"나", L"이번 사건은 굉장히 유감입니다. 최선을 다해서 범인을 잡아보겠습니다.", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VICTORIA, CHAR_PROTAGONIST, L"", L"", false, BG_WINDOW_ZOOM },
        { L"빅토리아", L"...", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VICTORIA, CHAR_VICTORIA, L"", L"", false, BG_WINDOW_ZOOM },
        { L"나레이션", L"빅토리아는 잠깐 눈을 마주치더니 다시 조각상 뒤에 웅크리고 앉았다.\n(응접실 '빅토리아 양에 대해서' 질문 해금)", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VICTORIA, CHAR_NONE, L"", L"", true, BG_WINDOW_ZOOM }
    };
}

std::wstring getGardenRevisitText() {
    return L"빅토리아는 여전히 조각상 뒤에 웅크리고 앉아 있다. 더 이상 방해하지 말고 다른 곳을 둘러보자.";
}

// ============================================================================
// 하인들의 침소 발레리아 시퀀스 (대사 1.txt 181~243행 원문)
// ============================================================================

std::vector<ScriptLine> getServantsGreetingSequence() {
    return {
        { L"나레이션", L"하인들은 분주히 움직이고 있다. 아서 각하의 장례를 준비하는 것으로 보인다.", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_NONE, L"", L"", false, BG_MANSION_GATE },
        { L"발레리아", L"아, 루시엔 탐정의 조수이시군요. 여기는 상당히 바쁜 곳이니 다른 곳으로 가보시는 게 좋겠습니다.", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
        { L"나", L"알겠습니다. 실례하겠습니다.", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_PROTAGONIST, L"", L"", false, BG_MANSION_GATE },
        { L"발레리아", L"루시엔 탐정의 실력에 상당히 큰 기대를 하고 있습니다. 제국 경찰들은 믿을 수가 있어야지...", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
        { L"발레리아", L"어찌 됐든 궁금한 사항이 있으면 다른 하인들한테 묻지 말고 저에게 질문해 주십시오. 하인들은 보다시피... 매우 바쁘니 말이죠.", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE }
    };
}

std::vector<ScriptLine> getServantsTopicSequence(int index, bool& outUnlockChamberlain) {
    outUnlockChamberlain = false;
    if (index == 0) {
        // 1. 오늘 사건에 대해서
        return {
            { L"나", L"오늘 사건에 대해서 여쭤볼 게 있는데요.", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_PROTAGONIST, L"", L"", false, BG_MANSION_GATE },
            { L"발레리아", L"오늘은 끔찍한 비극이 일어나고 말았죠. 켈러 경감이 아서 각하를 죽인 범인을 잡을 수 있을지 모르겠습니다...", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"나", L"경찰도 저희도 최선을 다하고 있습니다. 사건 발생 당시에는 어떤 일이 있었나요?", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_PROTAGONIST, L"", L"", false, BG_MANSION_GATE },
            { L"발레리아", L"밤 11시경 아서 각하께서 저택으로 돌아오셨습니다. 그리고 평소처럼 서재에서 밤늦도록 서류 정리를 하셨죠.", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"나", L"사건이 일어난 새벽 2시에는 어떤 일을 하고 있었습니까?", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_PROTAGONIST, L"", L"", false, BG_MANSION_GATE },
            { L"발레리아", L"저는 취침 중이었고 야간 근무를 서는 보초병들과 당직 하인들은 따로 있었습니다. 사건이 터지고 무슨 일이 있었는지 추궁했는데...", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"나레이션", L"발레리아의 얼굴이 갑자기 시뻘개졌다.", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_NONE, L"", L"", true, BG_MANSION_GATE },
            { L"발레리아", L"글쎄 이놈들은 쳐 자고 있었고 보초병들은 1층 홀에서 자기네들끼리 포커를 치고 있었답니다! 이런 무능한 놈들 같으니라고!", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"발레리아", L"제 의견을 말씀드리자면 그놈들이 공범입니다!! 그자들을 모두 지하실로 데려가서 고문한다면 범인이 나오겠지요!", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"나", L"어...어...! 진정하세요!!!", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_PROTAGONIST, L"", L"", false, BG_MANSION_GATE },
            { L"발레리아", L"30년 전만 같았어도 이런 놈들은 진작에 지하실에 들어갔을 텐데 말입니다!", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"나", L"(제국 경찰이 체포권을 가져가게 돼서 다행이라는 생각이 드는군...)", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_PROTAGONIST, L"", L"", false, BG_MANSION_GATE },
            { L"메모 추가", L"사건 당시 야간 근무자들은 모두 자고 있었으며 보초병들은 포커를 치고 있었다.", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_NONE, L"", L"memo_alibi", true, BG_MANSION_GATE }
        };
    } else if (index == 1) {
        // 2. 경찰을 믿지 않는 이유
        return {
            { L"나", L"발레리아 씨는 왜 제국 경찰을 믿지 않으시는 겁니까?", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_PROTAGONIST, L"", L"", false, BG_MANSION_GATE },
            { L"발레리아", L"제국 경찰들은 설립되고 벌써 30년이 지났지요. 하지만 지방 영주에게서 체포권도, 수사권도 빼앗아갔으면 그만큼 유능한 모습이라도 좀 보여야 할 것 아니겠습니까?", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"발레리아", L"황제의 이름을 내건 이들이 어쩜 그렇게 무능한지 모르겠습니다.", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"나", L"무슨 일이 있었습니까?", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_PROTAGONIST, L"", L"", false, BG_MANSION_GATE },
            { L"발레리아", L"서비톤은 황제 폐하의 지원을 받아 산업화에 성공했지요. 그래서 제국 곳곳에서 수많은 이민자들이 왔지만 그만큼 치안은 흔들리게 되었습니다.", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"발레리아", L"하지만 제국 경찰들은 범죄 신고를 해도 현장에는 오지도 않고 시늉만 하다가 사라져버리곤 했죠. 그러다가 저희가 치안대를 조직해서 영지에서 도둑질을 하는 도둑들을 체포하니 어떻게 한 줄 아십니까?", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"발레리아", L"체포권을 불법으로 사용했다고 고발해버렸습니다!", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", true, BG_MANSION_GATE },
            { L"발레리아", L"능력도 없으면서 권위만 채우려고 드는 멍청이들입니다! 제국 경찰들은 믿을 수가 없는 족속들입니다!", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"켈러 경감", L"아아니---! 지금 무슨 말씀을 하시는 겁니까!! 그때는 조직 초창기니까 인력도 부족했", EXPR_SHOCKED, CHAR_VALERIA, CHAR_KELLER, CHAR_KELLER, L"", L"", true, BG_MANSION_GATE },
            { L"발레리아", L"닥치세요!", EXPR_SHOCKED, CHAR_VALERIA, CHAR_KELLER, CHAR_VALERIA, L"", L"", true, BG_MANSION_GATE },
            { L"켈러 경감", L"...", EXPR_SHOCKED, CHAR_VALERIA, CHAR_KELLER, CHAR_KELLER, L"", L"", false, BG_MANSION_GATE },
            { L"나", L"...", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_PROTAGONIST, L"", L"", false, BG_MANSION_GATE }
        };
    } else if (index == 2) {
        // 3. 사건 신고의 경위
        return {
            { L"나", L"사건 신고는 발레리아 씨가 하신 겁니까?", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_PROTAGONIST, L"", L"", false, BG_MANSION_GATE },
            { L"발레리아", L"네 맞습니다. 오늘 아침 7시경에 서재에서 비명 소리가 나서 가보니 아서 각하께서는 바닥에 쓰러져 계셨고 빅토리아 양은 자리에 주저앉아서 울고 있었습니다.", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"발레리아", L"바로 신고를 하긴 했는데... 제국 경찰을 믿을 수나 있겠습니까? 하인들 중 하나를 시켜 루시엔 씨에게 사건 의뢰를 했습니다.", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"나", L"사건 당시의 현장은 어떤 상황이었습니까?", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_PROTAGONIST, L"", L"", false, BG_MANSION_GATE },
            { L"발레리아", L"2층 서재로 들어서자마자 피비린내가 진동을 했습니다. 피가 카펫을 흠뻑 적시고 있었고 벽에도 피가 튄 자국이 있었죠.", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"발레리아", L"서재는 난장판이었습니다. 책도 다 널브러져 있었고요. 뭐, 아까 조수 씨가 보셨다시피 말입니다.", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"메모 추가", L"사건은 오늘 아침 7시경에 신고되었다. 발견 당시 아서 각하는 2층 서재에서 쓰러져 있었다. 서재에는 몸싸움의 흔적이 있다.", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_NONE, L"", L"memo_crime_scene_state", true, BG_MANSION_GATE }
        };
    } else if (index == 3) {
        // 4. 아서 각하에 대해서 -> 앤드루 체임벌린 해금
        outUnlockChamberlain = true;
        return {
            { L"나", L"아서 각하는 어떤 사람이었습니까?", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_PROTAGONIST, L"", L"", false, BG_MANSION_GATE },
            { L"발레리아", L"아서 각하는 서비톤의 귀족이자 사교계의 유명인이었습니다. 서비톤의 산업화 이후 수십 배는 늘어난 행정 업무 강도 때문에 많이 고생하셨지요.", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"발레리아", L"부인이 자식 없이 사망한 지 10년도 넘었지만... 부인을 매우 사랑하셨기에 아직까지 재혼하지 않으셨습니다.", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"나", L"(그런 교과서적인 귀족의 삶을 살았다는 사람이 살해당하다니.)", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_PROTAGONIST, L"", L"", false, BG_MANSION_GATE },
            { L"나", L"혹시 아서 각하께서 최근에 누군가와 다투거나 문제를 겪은 일은 없었습니까?", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_PROTAGONIST, L"", L"", false, BG_MANSION_GATE },
            { L"발레리아", L"아! 아!!!!!", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", true, BG_MANSION_GATE },
            { L"나", L"(뭐야, 뭐야. 갑자기 왜 저래)", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_PROTAGONIST, L"", L"", false, BG_MANSION_GATE },
            { L"발레리아", L"그 놈!!! 그놈이 있다는 걸 깜빡 잊고 있었습니다!", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"나", L"대체 누구길래 그러십니까;;", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_PROTAGONIST, L"", L"", false, BG_MANSION_GATE },
            { L"발레리아", L"체임벌린!! 체임벌린 그놈입니다!", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"chamberlain", L"", true, BG_MANSION_GATE },
            { L"나", L"체임벌린?", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_PROTAGONIST, L"", L"", false, BG_MANSION_GATE },
            { L"발레리아", L"앤드루 체임벌린, 서비톤 기업연합회의 회장입니다! 그 자식이 아서 각하를 해코지할 줄이야!", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"나", L"어어, 아직 증거도 없지 않습니까..", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_PROTAGONIST, L"", L"", false, BG_MANSION_GATE },
            { L"발레리아", L"증거 따윈 필요 없습니다! 그 자식의 사악한 속내를 모른단 말입니까!", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"발레리아", L"그 자식은 서비톤 내에서 성장한 자본가들을 규합하여 서비톤의 통치권을 흔들려고 하는 자입니다!", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"발레리아", L"원래 서비톤 내의 산업권은 황제 폐하께서 주신 특허이기에 서비톤 백작인 아서 각하의 것이었습니다!", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"발레리아", L"하지만 산업화 이후 서비톤의 부가 급격히 늘어나자 체임벌린 같은 자들이 등장해서 자신의 이익을 챙기기 시작했습니다.", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"발레리아", L"그자들은 뇌물과 로비로 억지 면책 조항을 만들어서 서비톤 내에서 저희 허가도 없이 공장을 짓고, 저희 자산들을 자본력으로 앗아갔습니다.", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"발레리아", L"그러다가 이번에 새로 건설하려는 철도 부설권에마저 손을 뻗치려고 하다가 아서 각하께서 저지하려고 하니..!!", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"발레리아", L"그놈의 자식...!!!", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", true, BG_MANSION_GATE },
            { L"메모 추가", L"아서 각하는 앤드루 체임벌린이 서비톤의 통치권을 흔들려고 한다고 주장했다. 철도 부설권을 두고 갈등이 있었던 것으로 추정된다.\n(응접실 '앤드루 체임벌린에 대해서' 질문 해금)", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_NONE, L"", L"memo_chamberlain_conflict", true, BG_MANSION_GATE }
        };
    }
    return {};
}

// ============================================================================
// 서재 현장 조사 대사 (대사 1.txt 155~160행 원문)
// ============================================================================

std::wstring getStudyExamineDialogue(int index) {
    if (index == 0) {
        return L"황동 훈장을 단 위엄 있는 서비톤 백작 아서의 대형 초상화.";
    } else if (index == 1) {
        return L"아서 각하의 시신이 쓰러져 있던 자리. 새벽 2시 사망 후 병원으로 이송되었으며, 등 뒤 경동맥이 손도끼로 깊게 베였다.";
    } else if (index == 2) {
        return L"아침 7시 빅토리아 양이 열었던 묵직한 참나무 문. 강제 침입 흔적은 없다.";
    } else if (index == 3) {
        return L"저택 정원을 내려다보는 대형 아치형 유리창. 창밖엔 여전히 비가 내리고 있다.";
    }
    return L"서재에는 아무도 없다. 벽난로 위에는 아서 각하의 초상화가 걸려있다.";
}

// ============================================================================
// 오후 5시 AI 추리 세션 (대사 1.txt 245~323행 원문)
// ============================================================================

std::vector<ScriptLine> getAfternoonDeductionIntroSequence() {
    return {
        { L"나레이션", L"2129년 6월 21일 오후 5시\n경찰들이 분주하게 움직이면서 손도끼를 찾으러 다니고 있다. 아무도 움직이면 안 된다는 엄포가 떨어져서 나와 루시엔 씨는 응접실에 앉아서 기다리고 있다.", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_NONE, L"", L"", false, BG_STUDY },
        { L"루시엔", L"이래서는 한동안 조사는 힘들겠어. 기다리는 동안 지금까지 조사한 내용으로 정리를 해볼까?", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
        { L"루시엔", L"조수 군은 추리하는 건 처음이지? 나도 다른 사람이랑 같이 하는 건 처음인 것 같네.", EXPR_IDLE, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
        { L"루시엔", L"한번 같이 추리를 해보자.", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", true, BG_STUDY }
    };
}

std::vector<ScriptLine> getDeductionTopicLeadInSequence(int step) {
    if (step == 1) {
        return {
            { L"루시엔", L"빅토리아 양은 서재에서 아서 각하께서 사망한 것을 처음 발견한 분이시지.", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"나", L"네, 맞습니다.", EXPR_IDLE, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"", L"", false, BG_STUDY }
        };
    } else if (step == 2) {
        return {
            { L"루시엔", L"켈러 경감도 참.. 어쩌다가 그 중요한 증거를 잃어버린 걸까?", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"나", L"원래 좀 덜렁대는 구석이 있으신 분이신가요?", EXPR_IDLE, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"", L"", false, BG_STUDY },
            { L"루시엔", L"아니... 원래 그런 편은 아니었는데.. 상당히 유능한 편이지.", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"나", L"그렇다면 손도끼를 훔쳐 간 사람은...", EXPR_SHOCKED, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"", L"", false, BG_STUDY }
        };
    }
    return {};
}

std::wstring getDeductionTopicPromptText(int step) {
    if (step == 0) {
        return L"우선 사건의 시발점부터 확인해 보자고. 서재가 난장판이 되었다는 건 격렬한 몸싸움이 있었다는 증거지.\n"
               L"하지만 켈러 경감의 검시 기록과 대조해 보면... 분명 이상한 부분이 있지 않아?";
    } else if (step == 1) {
        return L"7시에서 8시 사이에 초등학교 저학년이신 빅토리아 양이 무거운 행정과 종교 서적뿐인 서재에 갔었던 진짜 이유는 뭐였을까?";
    } else if (step == 2) {
        return L"그래. 저 삼엄한 경찰들의 감시를 뚫고 손도끼를 훔쳐 간 자는 어떤 사람인 것 같아?";
    }
    return L"";
}

std::wstring getDeductionHintText(int step) {
    if (step == 0) {
        return L"흠, 그렇게 생각할 수도 있겠지만 조금 빗나갔네. 아서 각하의 사망 당시 자세와 상처 부위를 다시 떠올려보게. 과연 몸싸움을 벌일 틈이나 있었을까?";
    } else if (step == 1) {
        return L"글쎄... 서재엔 아이가 읽을 만한 동화책은 하나도 없었네. 하지만 아까 내가 각하의 서류 속에서 발견했던 '그것'을 한번 떠올려보게.";
    } else if (step == 2) {
        return L"낯선 외부인이 저택 안팎에 깔린 순경들의 눈을 피해 증거품만 쏙 빼갈 수 있었을까? 저택 안의 동선을 손바닥 보듯 아는 자가 아니라면 불가능해.";
    }
    return L"";
}

std::vector<ScriptLine> getDeductionPassSequence(int step, const std::wstring& aiFeedback) {
    std::vector<ScriptLine> seq;
    if (step == 0) {
        if (!aiFeedback.empty()) {
            seq.push_back({ L"루시엔", aiFeedback, EXPR_OBJECTION, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", true, BG_STUDY });
        }
        seq.push_back({ L"루시엔", L"빙고! 바로 그거야! 의자에 앉은 채 등 뒤에서 단번에 기습당해 즉사했는데, 도대체 누구와 어떻게 격렬한 몸싸움을 벌였겠나?", EXPR_OBJECTION, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", aiFeedback.empty(), BG_STUDY });
        seq.push_back({ L"루시엔", L"즉, 그 난장판은 누군가 일부러 강도 사건처럼 꾸며낸 연극이거나, 살해 후 필사적으로 무언가를 뒤진 흔적이라는 뜻이지!", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY });
        seq.push_back({ L"메모 추가", L"서재의 난장판은 몸싸움의 흔적이 아니라 사후 위장이거나 무언가를 찾으려 뒤진 흔적이다.", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_NONE, L"", L"memo_deduction_1", true, BG_STUDY });
    } else if (step == 1) {
        if (!aiFeedback.empty()) {
            seq.push_back({ L"루시엔", aiFeedback, EXPR_OBJECTION, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", true, BG_STUDY });
        }
        seq.push_back({ L"루시엔", L"훌륭해! 정확한 통찰이야. 신대륙으로 떠난 아버지가 얼마나 보고 싶었겠나. 매일 아침 저택의 우편물이 모이는 백작의 책상으로 달려갔던 거겠지.", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", aiFeedback.empty(), BG_STUDY });
        seq.push_back({ L"루시엔", L"아빠의 편지를 기대하며 문을 열었다가 삼촌의 참혹한 시신을 마주하고 만 거야... 빅토리아 양은 참 안타깝게 됐어.", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY });
        seq.push_back({ L"메모 추가", L"빅토리아 양이 서재에 간 이유는 신대륙의 아버지(베네딕트)가 보낸 편지를 확인하기 위함이었다.", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_NONE, L"", L"memo_deduction_2", true, BG_STUDY });
    } else if (step == 2) {
        if (!aiFeedback.empty()) {
            seq.push_back({ L"루시엔", aiFeedback, EXPR_OBJECTION, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", true, BG_STUDY });
        }
        seq.push_back({ L"루시엔", L"정답일세! 경찰들이 득실거리는 저택에서 유유히 증거품을 빼돌릴 수 있는 자는 둘 중 하나야.", EXPR_OBJECTION, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", aiFeedback.empty(), BG_STUDY });
        seq.push_back({ L"루시엔", L"저택의 비밀 통로와 순찰 동선을 꿰고 있는 '내부자'이거나, 경찰에게 손을 뻗칠 수 있을 만큼 막강한 배후를 가진 자지.", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY });
        seq.push_back({ L"루시엔", L"손도끼에 자신의 결정적인 흔적이 남아있어 필사적으로 회수한 걸세!", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY });
        seq.push_back({ L"메모 추가", L"손도끼를 훔쳐 간 자는 저택 내부 사정을 훤히 아는 인물이거나 경찰을 움직일 수 있는 자다.", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_NONE, L"", L"memo_deduction_3", true, BG_STUDY });
    }
    return seq;
}

// ============================================================================
// 1일차 에필로그 시퀀스 (대사 1.txt 325~352행 원문)
// ============================================================================

std::vector<ScriptLine> getDay1EpilogueSequence() {
    return {
        { L"루시엔", L"오늘 얻은 정보는 여기까지인 것 같네. 조금 더 알아보고 싶은 것은 있지만...", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
        { L"나레이션", L"루시엔 씨와 나는 조용히 켈러 경감을 바라보았다.", EXPR_THINKING, CHAR_LUCIEN, CHAR_KELLER, CHAR_NONE, L"", L"", false, BG_STUDY },
        { L"켈러 경감", L"............", EXPR_SHOCKED, CHAR_LUCIEN, CHAR_KELLER, CHAR_KELLER, L"", L"", false, BG_STUDY },
        { L"켈러 경감", L"............", EXPR_SHOCKED, CHAR_LUCIEN, CHAR_KELLER, CHAR_KELLER, L"", L"", false, BG_STUDY },
        { L"켈러 경감", L"............ 미안하게 됐습니다.", EXPR_SHOCKED, CHAR_LUCIEN, CHAR_KELLER, CHAR_KELLER, L"", L"", false, BG_STUDY },
        { L"켈러 경감", L"날도 저물었으니 돌아가 보십쇼. 저희는 손도끼를 찾아내기 전까지 돌아가지 못할 것 같습니다.", EXPR_THINKING, CHAR_LUCIEN, CHAR_KELLER, CHAR_KELLER, L"", L"", false, BG_STUDY },
        { L"루시엔", L"우리는 용의선상에서 제외된 건가요?", EXPR_SMUG, CHAR_LUCIEN, CHAR_KELLER, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
        { L"켈러 경감", L"그런 건 아니지만... 그냥 돌아가십쇼. 한참 걸릴 것 같으니.", EXPR_THINKING, CHAR_LUCIEN, CHAR_KELLER, CHAR_KELLER, L"", L"", false, BG_STUDY },
        { L"루시엔", L"역시 켈러 경감님, 융통성이 있으시다니까?", EXPR_SMUG, CHAR_LUCIEN, CHAR_KELLER, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
        { L"켈러 경감", L"......", EXPR_THINKING, CHAR_LUCIEN, CHAR_KELLER, CHAR_KELLER, L"", L"", false, BG_STUDY },
        { L"나레이션", L"루시엔 씨와 나는 저택을 나왔다.", EXPR_IDLE, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_NONE, L"", L"", false, BG_MANSION_GATE },
        { L"루시엔", L"아마 손도끼를 찾을 때까지 저택을 들락날락하는 건 무리일 것 같네.", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_MANSION_GATE },
        { L"나", L"저택이 가장 중요한 장소인데...", EXPR_IDLE, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"", L"", false, BG_MANSION_GATE },
        { L"루시엔", L"그치만 가장 중요한 장소에서 가장 결정적인 단서가 나온다는 보장은 없지. 가끔은 엉뚱한 장소에서 의외의 단서가 나오기도 하지 않나?", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_MANSION_GATE },
        { L"나", L"범인이 될 만한 배경과 동기를 가진 인물을 찾아내는 방향으로 가보자는 건가요?", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"", L"", false, BG_MANSION_GATE },
        { L"루시엔", L"바로 그거지. 조수 군도 오늘은 퇴근하고 내일은 일찍 출근해 주게.", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_MANSION_GATE },
        { L"나", L"알겠습니다.", EXPR_IDLE, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"", L"", false, BG_MANSION_GATE },
        { L"시스템 안내", L"[ 2129년 6월 21일 수요일 - 1일차 수사 종료 / Day 1 Complete ]", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_NONE, L"", L"", true, BG_MANSION_GATE }
    };
}

std::wstring getDeductionFailDialogue(int step, const std::wstring& aiFeedback) {
    if (!aiFeedback.empty()) {
        return aiFeedback;
    }
    return getDeductionHintText(step);
}

} // namespace story_ko
