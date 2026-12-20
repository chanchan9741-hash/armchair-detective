#include "storyline.h"

namespace story_ja {

// ============================================================================
// 捜査手帳データベース（人物・証拠メモ - 日本語）
// ============================================================================

void initStoryDatabase(std::vector<CharacterProfile>& profiles, std::vector<EvidenceItem>& evidences) {
    profiles = {
        { L"protagonist", L"僕", L"ルシエン探偵事務所の現場助手", L"ルシエン探偵事務所の現場助手（プレイヤー）。現場を直接駆け回り、手がかりと証言を集める。", true },
        { L"lucien", L"ルシエン", L"天才安楽椅子探偵", L"天才安楽椅子探偵。椅子に座ったまま思索し、助手が集めた手がかりの矛盾を演繹的に推理する。", true },
        { L"arthur", L"アーサー閣下（アーサー・ブラックウッド）", L"【被害者】サービトン伯爵", L"サービトン伯爵にして鉄道産業の大物。午前2時、書斎で殺害された。", false },
        { L"william", L"ウィリアム", L"【依頼人】サービトン家の使用人", L"アーサー閣下殺害事件の真相を解明してほしいとルシエン事務所を訪れた使用人。", false },
        { L"victoria", L"ヴィクトリア", L"【容疑者1】アーサー閣下の姪", L"アーサー閣下の姪であり、ベネディクト卿の娘。朝、書斎の扉を開けて遺体を発見した。", false },
        { L"chamberlain", L"チェンバレン博士（アンドリュー・チェンバレン）", L"【容疑者2】サービトン企業連合会会長", L"サービトン鉄道の主席技師にして企業連合会会長。次世代蒸気特許と鉄道敷設権をめぐり閣下と激しく対立していた。", false },
        { L"benedict", L"ベネディクト卿", L"アーサー閣下の弟・事業家", L"アーサー閣下の弟でありヴィクトリアの父。閣下の支援を受け、新大陸「ニューアトラス」で貿易事業を行っている。", false },
        { L"keller", L"ケラー警部", L"帝国警察捜査官（3級警察）", L"事件現場を統制する帝国警察官。ルシエン一味を警戒しつつも情報共有を約束する。", false },
        { L"valeria", L"ヴァレリア", L"サービトン家のメイド長", L"厳格で威圧的な性格。無能な帝国警察を極度に不信視し、私立探偵の雇用を強く推し進めた。", false }
    };

    evidences = {
        { L"newspaper", L"今朝の新聞", L"【新聞記事】", L"2129年6月21日水曜日 Praecipui。本日午前2時頃、アーサー閣下が自らの書斎で正体不明の暴漢に殺害された。", false },
        { L"crime_scene_tape", L"現場のマスキングテープ", L"【現場の痕跡】", L"サービトン邸の書斎。アーサー閣下の遺体があった位置がテープで示されている。遺体は今朝、警察がセレヌス公爵病院へ搬送した。", false },
        { L"portrait", L"アーサー閣下の肖像画", L"【書斎の手がかり】", L"暖炉の上に飾られている、真鍮の勲章を付けた威厳あるサービトン伯爵アーサーの大型肖像画。", false },
        { L"memo_cause", L"【メモ】死因と犯人の体格", L"【応接室調査】", L"被害者は午前2時死亡。座った姿勢で手斧により右頸動脈付近を背後から斬られたと見られる。犯人は身長160cm以上と推定。", false },
        { L"memo_victoria", L"【メモ】ヴィクトリア嬢の書斎訪問", L"【応接室調査】", L"ヴィクトリア嬢は事件当日に書斎を訪れ、アーサー閣下の遺体を発見した。訪問目的は不明。", false },
        { L"memo_benedict", L"【メモ】ベネディクト氏の新大陸事業", L"【応接室調査】", L"ベネディクト氏はアーサー閣下の支援を受け、新大陸で貿易事業を行っている。", false },
        { L"memo_hatchet_lost", L"【メモ】手斧の紛失", L"【突発事件】", L"ケラー警部が凶器である手斧を紛失した。", false },
        { L"memo_alibi", L"【メモ】当直使用人のアリバイ", L"【使用人部屋】", L"事件当時、夜間勤務の使用人は全員寝ており、警備兵たちは1階ホールでポーカーをしていた。", false },
        { L"memo_crime_scene_state", L"【メモ】通報時刻と書斎の状況", L"【使用人部屋】", L"事件は今朝7時頃に通報された。発見当時、閣下は2階書斎で倒れており、揉み合いの痕跡があった。", false },
        { L"memo_chamberlain_conflict", L"【メモ】チェンバレンとの対立", L"【使用人部屋】", L"アーサー閣下はアンドリュー・チェンバレンがサービトンの統治権を揺るがそうとしていると主張していた。鉄道敷設権をめぐる対立が推定される。", false },
        { L"memo_deduction_1", L"【メモ】荒らされた書斎の真相", L"【推理完了】", L"書斎の乱雑な状態は揉み合いの跡ではなく、事後の偽装か何かを探して荒らした痕跡である。", false },
        { L"memo_deduction_2", L"【メモ】ヴィクトリアの訪問理由", L"【推理完了】", L"ヴィクトリア嬢が書斎に行った理由は、新大陸の父（ベネディクト）から届いた手紙を確認するためだった。", false },
        { L"memo_deduction_3", L"【メモ】手斧を盗んだ人物", L"【推理完了】", L"手斧を盗んだ者は屋敷の内部事情を知り尽くした人物か、警察を動かせる権力者である。", false }
    };
}

// ============================================================================
// オープニングスクリプト（59行 - story_ko と 1:1 対応）
// ============================================================================

std::vector<ScriptLine> getOpeningScript() {
    return {
        { L"ナレーション", L"2129年、ロニディア。\n小雨の降るロニディアの街、シルヴィウス通りの小さな商業ビルの扉を開けて中に入る。", EXPR_IDLE, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_NONE, L"", L"", false, BG_OFFICE },
        { L"ナレーション", L"※チリン※", EXPR_IDLE, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_NONE, L"", L"", true, BG_OFFICE },
        { L"ルシエン", L"おお、やっと来たか！ 助手君、今朝出たこの新聞は見たかい？", EXPR_IDLE, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_OFFICE },
        { L"ナレーション", L"ルシエンはテーブルに座った僕に新聞を手渡しながら言った。", EXPR_IDLE, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_NONE, L"", L"", false, BG_OFFICE },
        { L"ルシエン", L"サービトンで殺人事件が起きたらしいんだ……", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_OFFICE },
        { L"新聞記事", L"僕は新聞を手に取って記事の内容を読んでみる。\n2129年6月21日水曜日 Praecipui。\n本日午前2時頃。アーサー閣下が自らの書斎にて正体不明の暴漢に殺害された。現在、帝国警察は容疑者の特定に向けて捜査を進めているが……。", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"arthur", L"newspaper", true, BG_OFFICE },
        { L"僕", L"アーサー閣下……？ アーサー閣下ってサービトンの伯爵ですよね。", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"", L"", false, BG_OFFICE },
        { L"ルシエン", L"そうさ……とんでもない大事だ……\n    ──だがな、それ以上に大きな事が起きてるんだよ……。", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_OFFICE },
        { L"僕", L"え？ 何がですか？？", EXPR_SHOCKED, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"", L"", false, BG_OFFICE },
        { L"ルシエン", L"実は……さっきサービトンの使用人がこの事務所を訪ねてきてね。事件を解決してほしいと依頼されたんだ。", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"william", L"", true, BG_OFFICE },
        { L"僕", L"ええっ？ この件をですか？？", EXPR_SHOCKED, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"", L"", false, BG_OFFICE },
        { L"ルシエン", L"そうさ！ まずはサービトンへ行ってみようじゃないか。", EXPR_OBJECTION, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", true, BG_OFFICE },
        { L"ナレーション", L"2129年6月21日水曜日・朝。サービトン邸の正門前。", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_WILLIAM, CHAR_NONE, L"", L"", false, BG_MANSION_GATE },
        { L"僕", L"おはようございます。ルシエン探偵事務所から参りました。", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_WILLIAM, CHAR_PROTAGONIST, L"", L"", false, BG_MANSION_GATE },
        { L"ウィリアム", L"おはようございます。サービトン家の使用人、ウィリアムと申します。まずは事件現場をご案内いたします。", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_WILLIAM, CHAR_WILLIAM, L"", L"", false, BG_MANSION_GATE },
        { L"ナレーション", L"サービトン邸の中へ移動する。\nアーサー閣下の書斎。遺体があった場所にマスキングテープが貼られている。", EXPR_THINKING, CHAR_LUCIEN, CHAR_WILLIAM, CHAR_NONE, L"", L"crime_scene_tape", true, BG_CRIME_SCENE },
        { L"ルシエン", L"ウィリアムさん。ご遺体はいつ運ばれたのですか？", EXPR_THINKING, CHAR_LUCIEN, CHAR_WILLIAM, CHAR_LUCIEN, L"", L"", false, BG_CRIME_SCENE },
        { L"ウィリアム", L"今朝、警察が運び出しました。現在はセレヌス公爵病院に安置されております。", EXPR_THINKING, CHAR_LUCIEN, CHAR_WILLIAM, CHAR_WILLIAM, L"", L"", false, BG_CRIME_SCENE },
        { L"ルシエン", L"ご葬儀の準備はどうなっていますか？", EXPR_THINKING, CHAR_LUCIEN, CHAR_WILLIAM, CHAR_LUCIEN, L"", L"", false, BG_CRIME_SCENE },
        { L"ウィリアム", L"来週の土曜日に執り行われる予定です。", EXPR_IDLE, CHAR_LUCIEN, CHAR_WILLIAM, CHAR_WILLIAM, L"", L"", false, BG_CRIME_SCENE },
        { L"ルシエン", L"……わかりました。さて助手君、現場を一通り見て回ろうか。", EXPR_IDLE, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_CRIME_SCENE },
        { L"ナレーション", L"書斎の奥へ踏み込む。\n暖炉の上にはアーサー閣下の肖像画が掛けられている。", EXPR_THINKING, CHAR_LUCIEN, CHAR_WILLIAM, CHAR_NONE, L"", L"portrait", true, BG_PORTRAIT_ZOOM },
        { L"僕", L"ウィリアムさん。アーサー閣下のご遺体を最初に発見したのはどなたですか？", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_WILLIAM, CHAR_PROTAGONIST, L"", L"", false, BG_CRIME_SCENE },
        { L"ウィリアム", L"ヴィクトリアお嬢様でございます。朝、書斎の扉を開けられた際に発見されました。", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_WILLIAM, CHAR_WILLIAM, L"victoria", L"", true, BG_CRIME_SCENE },
        { L"僕", L"ヴィクトリア嬢は被害者とどのようなご関係ですか？", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_WILLIAM, CHAR_PROTAGONIST, L"", L"", false, BG_CRIME_SCENE },
        { L"ウィリアム", L"アーサー閣下の姪御様です。閣下の弟君であるベネディクト卿のお嬢様でございます。", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_WILLIAM, CHAR_WILLIAM, L"benedict", L"", false, BG_CRIME_SCENE },
        { L"ルシエン", L"ベネディクト卿はどちらにいらして、娘さんをこちらに預けられたのですか？", EXPR_THINKING, CHAR_LUCIEN, CHAR_WILLIAM, CHAR_LUCIEN, L"", L"", false, BG_CRIME_SCENE },
        { L"ウィリアム", L"先週、サービトンを発って新大陸のニューアトラスへ向かわれました。新大陸はどうにもお子様には良い環境ではありませんので。", EXPR_IDLE, CHAR_LUCIEN, CHAR_WILLIAM, CHAR_WILLIAM, L"", L"", false, BG_CRIME_SCENE },
        { L"ナレーション", L"そのとき、書斎の扉が開いて一人の男が入ってきた。", EXPR_SHOCKED, CHAR_LUCIEN, CHAR_KELLER, CHAR_NONE, L"", L"", true, BG_CRIME_SCENE },
        { L"ケラー警部", L"な、なあああ―――っ！ ウィリアム殿！ 結局は私立探偵を雇われたのですかっ―――！ 我々帝国警察がそれほど頼りなかったとでも仰るのですかっ―――！", EXPR_SHOCKED, CHAR_WILLIAM, CHAR_KELLER, CHAR_KELLER, L"keller", L"", true, BG_CRIME_SCENE },
        { L"ルシエン", L"げっ……！ よりによってケラー警部かよ……？", EXPR_SHOCKED, CHAR_LUCIEN, CHAR_KELLER, CHAR_LUCIEN, L"", L"", false, BG_CRIME_SCENE },
        { L"ケラー警部", L"しかもよりによってルシエンを……！ 今回も我々が死ぬ気で集めた証拠をちらっと見て犯人だけ横取りする気ですなっ――――！", EXPR_SHOCKED, CHAR_LUCIEN, CHAR_KELLER, CHAR_KELLER, L"", L"", false, BG_CRIME_SCENE },
        { L"ルシエン", L"まあまあ、そう言わずに～ 協力した方がお互い楽じゃありませんか～？", EXPR_SMUG, CHAR_LUCIEN, CHAR_KELLER, CHAR_LUCIEN, L"", L"", false, BG_CRIME_SCENE },
        { L"ケラー警部", L"断ります！！！！！！ こうしていつも私立探偵に手柄を奪われるから、帝国警察の威信と名誉が地に落ちるのです！！！！", EXPR_SHOCKED, CHAR_LUCIEN, CHAR_KELLER, CHAR_KELLER, L"", L"", false, BG_CRIME_SCENE },
        { L"ヴァレリア", L"全員、静かになさい！", EXPR_SHOCKED, CHAR_VALERIA, CHAR_KELLER, CHAR_VALERIA, L"valeria", L"", true, BG_CRIME_SCENE },
        { L"ナレーション", L"突然の怒鳴り声に、書斎は水を打ったように静まり返った。", EXPR_SHOCKED, CHAR_VALERIA, CHAR_KELLER, CHAR_NONE, L"", L"", false, BG_CRIME_SCENE },
        { L"ヴァレリア", L"旦那様がお亡くなりになったというのに、なんという騒ぎですか！！", EXPR_SHOCKED, CHAR_VALERIA, CHAR_KELLER, CHAR_VALERIA, L"", L"", false, BG_CRIME_SCENE },
        { L"ケラー警部", L"ひっ……！ ヴァレリア女史……", EXPR_SHOCKED, CHAR_VALERIA, CHAR_KELLER, CHAR_KELLER, L"", L"", false, BG_CRIME_SCENE },
        { L"僕", L"（なんだろう、新しい人が来るたびに息が詰まりそうだ……）", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_KELLER, CHAR_PROTAGONIST, L"", L"", false, BG_CRIME_SCENE },
        { L"ヴァレリア", L"そもそもあなた方がきちんと事件を解決していれば、私立探偵など雇う必要はなかったのです。ケラー警部は一刻も早く犯人捜しに専念してください！！", EXPR_SHOCKED, CHAR_VALERIA, CHAR_KELLER, CHAR_VALERIA, L"", L"", false, BG_CRIME_SCENE },
        { L"ナレーション", L"ヴァレリア女史は扉をバタンと閉めて出て行った。", EXPR_IDLE, CHAR_LUCIEN, CHAR_KELLER, CHAR_NONE, L"", L"", true, BG_CRIME_SCENE },
        { L"ウィリアム", L"……ただ今の方は、サービトン家のメイド長ヴァレリアと申します。皆様を雇うことを強く主張された方でございます。", EXPR_IDLE, CHAR_LUCIEN, CHAR_WILLIAM, CHAR_WILLIAM, L"", L"", false, BG_CRIME_SCENE },
        { L"ケラー警部", L"……しかしヴァレリア女史はどうしてルシエン、あなたをご存じなのですか？", EXPR_THINKING, CHAR_LUCIEN, CHAR_KELLER, CHAR_KELLER, L"", L"", false, BG_CRIME_SCENE },
        { L"ルシエン", L"まあ、うちはそれなりに有名ですからね～", EXPR_SMUG, CHAR_LUCIEN, CHAR_KELLER, CHAR_LUCIEN, L"", L"", false, BG_CRIME_SCENE },
        { L"ケラー警部", L"フン。せいぜい頑張ることですな。", EXPR_THINKING, CHAR_LUCIEN, CHAR_KELLER, CHAR_KELLER, L"", L"", false, BG_CRIME_SCENE },
        { L"ルシエン", L"ケラー警部、そんなこと言わずに情報共有をしませんか？ 僕らは依頼料さえ貰えればいいんですから……", EXPR_SMUG, CHAR_LUCIEN, CHAR_KELLER, CHAR_LUCIEN, L"", L"", false, BG_CRIME_SCENE },
        { L"ルシエン", L"それに伯爵家が陛下の警察を信用せずに私立探偵を雇ったなんて噂が立ったら、サービトンの体面もよくないでしょう？", EXPR_SMUG, CHAR_LUCIEN, CHAR_KELLER, CHAR_LUCIEN, L"", L"", false, BG_CRIME_SCENE },
        { L"ルシエン", L"だから仲良くやりましょうよ～", EXPR_SMUG, CHAR_LUCIEN, CHAR_KELLER, CHAR_LUCIEN, L"", L"", false, BG_CRIME_SCENE },
        { L"ケラー警部", L"……フン。報告書にはルシエン殿の手柄など一文字も書きませんから、好きになさるがいい。", EXPR_THINKING, CHAR_LUCIEN, CHAR_KELLER, CHAR_KELLER, L"", L"", false, BG_CRIME_SCENE },
        { L"ルシエン", L"それでも構いませんよ。今回は力を合わせて頑張りましょう～", EXPR_SMUG, CHAR_LUCIEN, CHAR_KELLER, CHAR_LUCIEN, L"", L"", false, BG_CRIME_SCENE },
        { L"ケラー警部", L"……わかりました。", EXPR_IDLE, CHAR_LUCIEN, CHAR_KELLER, CHAR_KELLER, L"", L"", false, BG_CRIME_SCENE },
        { L"ナレーション", L"ケラー警部は書類の束をぽんと放り投げた。", EXPR_IDLE, CHAR_LUCIEN, CHAR_KELLER, CHAR_NONE, L"", L"", true, BG_CRIME_SCENE },
        { L"ケラー警部", L"我々がこれまでに調べた内容だ。読み終えたら返してもらおう。", EXPR_IDLE, CHAR_LUCIEN, CHAR_KELLER, CHAR_KELLER, L"", L"", false, BG_CRIME_SCENE },
        { L"ルシエン", L"はーい、わかりました～", EXPR_SMUG, CHAR_LUCIEN, CHAR_KELLER, CHAR_LUCIEN, L"", L"", false, BG_CRIME_SCENE },
        { L"ナレーション", L"ルシエンと僕は書類の束を受け取り、応接室へ移動した。", EXPR_IDLE, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_NONE, L"", L"", false, BG_STUDY },
        { L"ルシエン", L"とりあえず僕はここで情報に目を通しておくよ。助手君は屋敷の中を一通り回ってきてくれ。", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
        { L"僕", L"結局、体を使う仕事は僕の役目なんですね……", EXPR_IDLE, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"", L"", false, BG_STUDY },
        { L"ルシエン", L"ふふふ。頼んだよ～", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
        { L"システム案内", L"2129年6月21日 午後1時\n屋敷の各所を移動して手がかりと証言を集めることができます。", EXPR_IDLE, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_NONE, L"", L"", true, BG_STUDY }
    };
}

// ============================================================================
// 応接室の質問シーケンス
// ============================================================================

std::vector<ScriptLine> getReceptionTopicSequence(int index, bool& outHatchetLost) {
    outHatchetLost = false;
    if (index == 0) {
        return {
            { L"ルシエン", L"ふむ。ケラー警部もそれなりに熱心に調べたみたいだね。通報から半日しか経っていないのにもうこれだけ揃っている。", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"僕", L"なにせ伯爵が関わる事件ですからね。セレヌス殿下もきっと関心をお持ちでしょう。", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"", L"", false, BG_STUDY },
            { L"ルシエン", L"なにせセレヌス殿下の分家だからね……", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"ルシエン", L"とにかくケラー警部の調べによれば、アーサー閣下の死因は手斧による頸動脈破裂だそうだ。座ったまま背後から斬られたのを見ると、犯人の身長は最低でも160cmはあるだろうね。", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", true, BG_STUDY },
            { L"メモ追加", L"被害者は午前2時死亡。座った姿勢で手斧により右頸動脈付近を背後から斬られたと見られる。犯人は身長160cm以上と推定。", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_NONE, L"", L"memo_cause", true, BG_STUDY }
        };
    } else if (index == 1) {
        return {
            { L"ルシエン", L"助手君はケラー警部に会ったことなかったか？ もう働いて数ヶ月になるだろう？", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"僕", L"ケラー警部どころか、探偵が仕事をしている姿を見るのも初めてなんですが……", EXPR_IDLE, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"", L"", false, BG_STUDY },
            { L"ルシエン", L"ふふ、最近は随分と暇だったからな。", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"ルシエン", L"まあ、僕らに仕事がない方が世の中平和でいいことだろう？", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"ルシエン", L"ケラー警部はロニディア東警察署の3級警察官だ。凶悪犯罪担当だからこれからもよく顔を合わせるよ。", EXPR_IDLE, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"ルシエン", L"僕らの評判が上がるほど「帝国警察は何をしていたんだ」という声が大きくなるから、ケラー警部もやりにくいんだろう。", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"ルシエン", L"でも人柄は悪くないんだ。彼の立場も十分に理解できるよ。", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY }
        };
    } else if (index == 2) {
        return {
            { L"ルシエン", L"ああ、ヴィクトリア嬢に会ってきたのか。ここに彼女の供述書がある。わざわざ辛い記憶を掘り起こす必要もないだろう。落ち着くまで問い詰めるのはやめよう。", EXPR_IDLE, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"ルシエン", L"この供述書によると、朝、王立学校へ行く前に書斎へ立ち寄ったところ、アーサー閣下のご遺体を発見したそうだ。", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"僕", L"書斎には子どもが読むような本はありませんでしたよ……", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"", L"", false, BG_STUDY },
            { L"ルシエン", L"ふふ。大人の本をこっそり覗きに来たのかもしれないね。", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"僕", L"（行政と宗教の本しかなかった気がするけど……）", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"", L"", false, BG_STUDY },
            { L"メモ追加", L"ヴィクトリア嬢は事件当日に書斎を訪れ、アーサー閣下の遺体を発見した。訪問目的は不明。", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_NONE, L"", L"memo_victoria", true, BG_STUDY }
        };
    } else if (index == 3) {
        return {
            { L"僕", L"ベネディクト氏はどうしてニューアトラスへ行かれたんでしょうか？", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"", L"", false, BG_STUDY },
            { L"ルシエン", L"ふふふ。僕もちょうど今知ったところさ。", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"ルシエン", L"アーサー閣下の書類を整理していたら、偶然手紙を見つけてね。", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"僕", L"手紙ですか？", EXPR_SHOCKED, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"", L"", false, BG_STUDY },
            { L"ルシエン", L"ああ。閣下の支援を受けて、新大陸でかなり大規模な貿易事業を始めたらしい。", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"ルシエン", L"もうこの旧大陸には旨みのある商売もそう多くないからね。", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"僕", L"貴族の次男が油まみれの工場資本家になるのは、やはり望まなかったのでしょうね。", EXPR_IDLE, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"", L"", false, BG_STUDY },
            { L"ルシエン", L"とにかく新大陸は機会の土地だからね。だがその分、文明の届かない危険な場所も多い。", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"僕", L"だからヴィクトリア嬢をここに残したんですね。", EXPR_IDLE, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"", L"", false, BG_STUDY },
            { L"メモ追加", L"ベネディクト氏はアーサー閣下の支援を受け、新大陸で貿易事業を行っている。", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_NONE, L"", L"memo_benedict", true, BG_STUDY }
        };
    } else if (index == 4) {
        outHatchetLost = true;
        return {
            { L"僕", L"ヴァレリアさんはチェンバレンに殺害の動機が十分あると考えているようでしたが。", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"", L"", false, BG_STUDY },
            { L"ルシエン", L"うむ……チェンバレンと閣下の関係は有名だからね。", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"ルシエン", L"だが殺されたら真っ先に疑われる状況で、本当にそんな危険を冒すだろうか？", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"僕", L"確かにそうですね。結局、鉄道敷設権はセレヌス殿下が認可するものですから。", EXPR_IDLE, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"", L"", false, BG_STUDY },
            { L"ルシエン", L"この事件で一番得をするのはチェンバレンじゃない。それに閣下が再婚しなかった本当の理由は何だったんだろうな？", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"僕", L"（昼ドラの聴きすぎじゃないかな……）", EXPR_IDLE, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"", L"", false, BG_STUDY },
            { L"ルシエン", L"閣下の母方の方も調べてみる必要がありそうだ。助手君は引き続きここを頼むよ。", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"ケラー警部", L"なあああ――っ！ 貴様ら！ ここで何をしていますか！！！！", EXPR_SHOCKED, CHAR_LUCIEN, CHAR_KELLER, CHAR_KELLER, L"", L"", true, BG_STUDY },
            { L"僕", L"誰が閣下を殺害したのか話していました。", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_KELLER, CHAR_PROTAGONIST, L"", L"", false, BG_STUDY },
            { L"ケラー警部", L"そんな事はどうでもいい！！ さっさと証拠品を出してください！！！！", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_KELLER, CHAR_KELLER, L"", L"", false, BG_STUDY },
            { L"僕", L"えっ？？（この人、強盗か何か？）", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_KELLER, CHAR_PROTAGONIST, L"", L"", false, BG_STUDY },
            { L"ケラー警部", L"情報を共有するとは言ったが、こっそり証拠品を持ち去っていいと言った覚えはないぞっ！！！！！", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_KELLER, CHAR_KELLER, L"", L"", false, BG_STUDY },
            { L"僕", L"持ち去るも何も、取っていませんよ！", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_KELLER, CHAR_PROTAGONIST, L"", L"", false, BG_STUDY },
            { L"ケラー警部", L"……？ 手斧を持っていったんじゃないのか？", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_KELLER, CHAR_KELLER, L"", L"", false, BG_STUDY },
            { L"ルシエン", L"？？？ それを盗まれたんですか？", EXPR_SHOCKED, CHAR_LUCIEN, CHAR_KELLER, CHAR_LUCIEN, L"", L"", true, BG_STUDY },
            { L"ナレーション", L"ケラー警部の顔色が一瞬で青ざめ、冷や汗が噴き出し始めた……", EXPR_SHOCKED, CHAR_LUCIEN, CHAR_KELLER, CHAR_NONE, L"", L"", false, BG_STUDY },
            { L"ケラー警部", L"……？ ………？ …………？", EXPR_SHOCKED, CHAR_LUCIEN, CHAR_KELLER, CHAR_KELLER, L"", L"", false, BG_STUDY },
            { L"ケラー警部", L"あ。", EXPR_SHOCKED, CHAR_LUCIEN, CHAR_KELLER, CHAR_KELLER, L"", L"", true, BG_STUDY },
            { L"ナレーション", L"ケラー警部はくるりと背を向け、一目散に飛び出していった。", EXPR_IDLE, CHAR_LUCIEN, CHAR_KELLER, CHAR_NONE, L"", L"", true, BG_STUDY },
            { L"ケラー警部", L"証拠品管理をしていた2級警察どもは何をしていたんだっ！！！！ 早く手斧を探せっ！！！！！！！！", EXPR_SHOCKED, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_NONE, L"", L"", true, BG_STUDY },
            { L"ルシエン", L"手斧が一番重要な証拠品じゃなかったのか？ どう管理してたんだか……", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"僕", L"ヴァレリアさんの警察不信もわかる気がしますね。", EXPR_IDLE, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"", L"", false, BG_STUDY },
            { L"メモ追加", L"ケラー警部が凶器である手斧を紛失した。", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_NONE, L"", L"memo_hatchet_lost", true, BG_STUDY }
        };
    }
    return {};
}

// ============================================================================
// 庭園シーケンス
// ============================================================================

std::vector<ScriptLine> getGardenSequence() {
    return {
        { L"ナレーション", L"ぐすっ、ぐすっ……", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VICTORIA, CHAR_NONE, L"", L"", false, BG_WINDOW_ZOOM },
        { L"僕", L"（あそこで泣いているのは……）", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_VICTORIA, CHAR_PROTAGONIST, L"", L"", false, BG_WINDOW_ZOOM },
        { L"ナレーション", L"泣き声を辿ると、庭園の石像の陰で小さな子どもがうずくまって泣いていた。", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VICTORIA, CHAR_NONE, L"", L"", false, BG_WINDOW_ZOOM },
        { L"僕", L"あの……君は？", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VICTORIA, CHAR_PROTAGONIST, L"", L"", false, BG_WINDOW_ZOOM },
        { L"ナレーション", L"その子は僕を見てびくりと怯え、後ずさった。", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_VICTORIA, CHAR_NONE, L"", L"", true, BG_WINDOW_ZOOM },
        { L"ヴィクトリア", L"ひっ！ だ、誰ですか……？", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_VICTORIA, CHAR_VICTORIA, L"", L"", false, BG_WINDOW_ZOOM },
        { L"僕", L"僕はルシエン探偵事務所の助手だよ。今回の事件の犯人を探しているんだ。", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VICTORIA, CHAR_PROTAGONIST, L"", L"", false, BG_WINDOW_ZOOM },
        { L"ナレーション", L"少女の顔色が一瞬で暗く沈んだ。", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_VICTORIA, CHAR_NONE, L"", L"", false, BG_WINDOW_ZOOM },
        { L"僕", L"（そういえば、今朝最初にアーサー閣下の遺体を見つけたのはヴィクトリア嬢だったな……）", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_VICTORIA, CHAR_PROTAGONIST, L"", L"", false, BG_WINDOW_ZOOM },
        { L"僕", L"もしかしてヴィクトリア嬢ですか？", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VICTORIA, CHAR_PROTAGONIST, L"", L"", false, BG_WINDOW_ZOOM },
        { L"ヴィクトリア", L"はい、そうです……", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VICTORIA, CHAR_VICTORIA, L"", L"", false, BG_WINDOW_ZOOM },
        { L"僕", L"（相当なショックを受けているみたいだ……）", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_VICTORIA, CHAR_PROTAGONIST, L"", L"", false, BG_WINDOW_ZOOM },
        { L"僕", L"（警察も聞き取りはしているはずだし、無理に辛い記憶を掘り起こしても仕方ないな）", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_VICTORIA, CHAR_PROTAGONIST, L"", L"", false, BG_WINDOW_ZOOM },
        { L"僕", L"このたびのことは本当に残念です。全力で犯人を捕まえてみせます。", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VICTORIA, CHAR_PROTAGONIST, L"", L"", false, BG_WINDOW_ZOOM },
        { L"ヴィクトリア", L"……", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VICTORIA, CHAR_VICTORIA, L"", L"", false, BG_WINDOW_ZOOM },
        { L"ナレーション", L"ヴィクトリアは一瞬だけ目を合わせると、再び石像の陰にうずくまった。\n（応接室「ヴィクトリア嬢について」の質問が解放されました）", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VICTORIA, CHAR_NONE, L"", L"", true, BG_WINDOW_ZOOM }
    };
}

std::wstring getGardenRevisitText() {
    return L"ヴィクトリアは今も石像の陰に静かにうずくまっている。これ以上邪魔をせず、別の場所を見て回ろう。";
}

// ============================================================================
// 使用人部屋のシーケンス
// ============================================================================

std::vector<ScriptLine> getServantsGreetingSequence() {
    return {
        { L"ナレーション", L"使用人たちが忙しなく動き回っている。アーサー閣下の葬儀の準備らしい。", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_NONE, L"", L"", false, BG_MANSION_GATE },
        { L"ヴァレリア", L"ああ、ルシエン探偵の助手さんですね。ここは大変混み合っておりますので、別の場所へ行っていただいた方がよろしいでしょう。", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
        { L"僕", L"わかりました。失礼します。", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_PROTAGONIST, L"", L"", false, BG_MANSION_GATE },
        { L"ヴァレリア", L"ルシエン探偵の腕には大いに期待しております。帝国警察など信用できませんから……", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
        { L"ヴァレリア", L"いずれにせよ、お聞きになりたいことがあるなら他の使用人ではなく直接私にお尋ねください。ご覧の通り……皆、非常に忙しいのでね。", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE }
    };
}

std::vector<ScriptLine> getServantsTopicSequence(int index, bool& outUnlockChamberlain) {
    outUnlockChamberlain = false;
    if (index == 0) {
        return {
            { L"僕", L"今日の事件についてお伺いしたいのですが。", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_PROTAGONIST, L"", L"", false, BG_MANSION_GATE },
            { L"ヴァレリア", L"今日は恐ろしい悲劇が起きてしまいました。ケラー警部に犯人が捕まえられるのか疑問です……", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"僕", L"警察も僕らも最善を尽くしています。事件当時はどんな状況でしたか？", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_PROTAGONIST, L"", L"", false, BG_MANSION_GATE },
            { L"ヴァレリア", L"夜11時頃、アーサー閣下がご帰宅されました。そしていつものように書斎で遅くまで書類の整理をなさっていました。", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"僕", L"事件の起きた午前2時頃、皆さんは何をされていましたか？", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_PROTAGONIST, L"", L"", false, BG_MANSION_GATE },
            { L"ヴァレリア", L"私は就寝中でしたが、夜勤の警備兵と当直の使用人がおりました。事件のあと問い詰めてみたんですが……", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"ナレーション", L"ヴァレリアの顔がみるみる真っ赤に染まった。", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_NONE, L"", L"", true, BG_MANSION_GATE },
            { L"ヴァレリア", L"なんと奴らは爆睡していて、警備兵どもは1階ホールでポーカーをしていたのです！ なんて無能な連中なんでしょう！", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"ヴァレリア", L"私の意見を言わせていただければ奴らが共犯です！！ 全員地下室へ引きずり込んで拷問すれば犯人も白状しますよ！", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"僕", L"お、落ち着いてください！！！", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_PROTAGONIST, L"", L"", false, BG_MANSION_GATE },
            { L"ヴァレリア", L"30年前ならこんな連中はとっくに地下牢行きだったのに！", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"僕", L"（帝国警察が逮捕権を取り上げてくれて本当に良かったな……）", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_PROTAGONIST, L"", L"", false, BG_MANSION_GATE },
            { L"メモ追加", L"事件当時、夜間勤務の使用人は全員寝ており、警備兵たちは1階ホールでポーカーをしていた。", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_NONE, L"", L"memo_alibi", true, BG_MANSION_GATE }
        };
    } else if (index == 1) {
        return {
            { L"僕", L"ヴァレリアさんはなぜ帝国警察をそれほど信用されないのですか？", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_PROTAGONIST, L"", L"", false, BG_MANSION_GATE },
            { L"ヴァレリア", L"帝国警察が創設されてもう30年になります。地方領主から逮捕権も捜査権も奪ったのなら、相応の有能さくらい見せるべきではありませんか？", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"ヴァレリア", L"皇帝の名を掲げる連中がどうしてあれほど無能なのか理解できません。", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"僕", L"過去に何かあったのですか？", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_PROTAGONIST, L"", L"", false, BG_MANSION_GATE },
            { L"ヴァレリア", L"サービトンは陛下の支援を受け産業化に成功しました。帝国中から多くの移民が集まり、その分治安も揺らいだのです。", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"ヴァレリア", L"ですが帝国警察は通報しても来もしないか、形だけ覗いて帰るばかり。見かねた私たちが自警団を作って泥棒を捕まえたら、どうしたと思います？", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"ヴァレリア", L"逮捕権の不法行使だと言って私たちを告発したのです！", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", true, BG_MANSION_GATE },
            { L"ヴァレリア", L"能力もないのに権威ばかり振りかざす愚か者どもです！ 帝国警察など絶対に信用できません！", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"ケラー警部", L"なあああ――っ！ 今なんと言いましたか！！ 当時は組織発足当初で人手も足りな――", EXPR_SHOCKED, CHAR_VALERIA, CHAR_KELLER, CHAR_KELLER, L"", L"", true, BG_MANSION_GATE },
            { L"ヴァレリア", L"お黙りなさい！", EXPR_SHOCKED, CHAR_VALERIA, CHAR_KELLER, CHAR_VALERIA, L"", L"", true, BG_MANSION_GATE },
            { L"ケラー警部", L"……", EXPR_SHOCKED, CHAR_VALERIA, CHAR_KELLER, CHAR_KELLER, L"", L"", false, BG_MANSION_GATE },
            { L"僕", L"……", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_PROTAGONIST, L"", L"", false, BG_MANSION_GATE }
        };
    } else if (index == 2) {
        return {
            { L"僕", L"事件の通報はヴァレリアさんがなさったのですか？", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_PROTAGONIST, L"", L"", false, BG_MANSION_GATE },
            { L"ヴァレリア", L"はい、そうです。今朝7時頃に書斎から悲鳴が聞こえ、駆けつけると閣下が床に倒れ、ヴィクトリアお嬢様が座り込んで泣いていらっしゃいました。", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"ヴァレリア", L"すぐに警察へ通報はしましたが……信用できるはずもないでしょう？ 使用人の一人を走らせ、ルシエン探偵に依頼を出したのです。", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"僕", L"発見当時の書斎はどのような状態でしたか？", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_PROTAGONIST, L"", L"", false, BG_MANSION_GATE },
            { L"ヴァレリア", L"2階の書斎に入った途端、血生臭いにおいが立ち込めていました。絨毯は血に濡れ、壁にも血飛沫が飛んでいました。", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"ヴァレリア", L"書斎はめちゃくちゃでした。本もすべて散乱していて……先ほど助手さんもご覧になった通りです。", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"メモ追加", L"事件は今朝7時頃に通報された。発見当時、閣下は2階書斎で倒れており、揉み合いの痕跡があった。", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_NONE, L"", L"memo_crime_scene_state", true, BG_MANSION_GATE }
        };
    } else if (index == 3) {
        outUnlockChamberlain = true;
        return {
            { L"僕", L"アーサー閣下は普段どんなお方でしたか？", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_PROTAGONIST, L"", L"", false, BG_MANSION_GATE },
            { L"ヴァレリア", L"サービトンの名君であり社交界の有名人でした。産業化で数十倍に膨れ上がった行政業務に日々追われていらっしゃいました。", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"ヴァレリア", L"奥様が子を残さず亡くなられて10年以上経ちますが……深く愛されていたため、再婚なさらなかったのです。", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"僕", L"（そんな模範的な貴族の人生を送っていた方が殺害されるなんて……）", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_PROTAGONIST, L"", L"", false, BG_MANSION_GATE },
            { L"僕", L"最近、誰かと争ったり揉めたりされたことはありませんでしたか？", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_PROTAGONIST, L"", L"", false, BG_MANSION_GATE },
            { L"ヴァレリア", L"あっ！ あああ！！！！！", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", true, BG_MANSION_GATE },
            { L"僕", L"（な、なんだ急に！？）", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_PROTAGONIST, L"", L"", false, BG_MANSION_GATE },
            { L"ヴァレリア", L"あいつだ！！！ あいつのことをすっかり忘れていました！", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"僕", L"いったい誰のことですか；；", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_PROTAGONIST, L"", L"", false, BG_MANSION_GATE },
            { L"ヴァレリア", L"チェンバレン！！ チェンバレンの奴です！", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"chamberlain", L"", true, BG_MANSION_GATE },
            { L"僕", L"チェンバレン？", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_PROTAGONIST, L"", L"", false, BG_MANSION_GATE },
            { L"ヴァレリア", L"アンドリュー・チェンバレン、サービトン企業連合会の会長です！ あの男が閣下に危害を加えたのです！", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"僕", L"いや、まだ証拠もありませんよ……", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_PROTAGONIST, L"", L"", false, BG_MANSION_GATE },
            { L"ヴァレリア", L"証拠など要りません！ あの男の邪悪な魂胆を知らないとでも言うのですか！", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"ヴァレリア", L"サービトンで成り上がった資本家どもをまとめ上げ、この地の統治権を揺るがそうとしている男です！", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"ヴァレリア", L"もともとサービトン内の産業権は陛下が授けられた特許であり、伯爵たるアーサー閣下のものだったのです！", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"ヴァレリア", L"それが産業化で富が増えた途端、チェンバレンのような連中が入り込み私腹を肥やし始めたのです。", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"ヴァレリア", L"賄賂と工作で無理やり免責条項を作らせ、許可もなく工場を建て、私たちの資産を資本力で奪い取りました。", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"ヴァレリア", L"そして今度の新しい鉄道敷設権にまで手を伸ばし、閣下が阻止しようとなさったら……！！", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"ヴァレリア", L"あの忌々しい男め……！！！", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", true, BG_MANSION_GATE },
            { L"メモ追加", L"アーサー閣下はアンドリュー・チェンバレンがサービトンの統治権を揺るがそうとしていると主張していた。鉄道敷設権をめぐる対立が推定される。\n（応接室「アンドリュー・チェンバレンについて」の質問が解放されました）", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_NONE, L"", L"memo_chamberlain_conflict", true, BG_MANSION_GATE }
        };
    }
    return {};
}

// ============================================================================
// 書斎の調査テキスト
// ============================================================================

std::wstring getStudyExamineDialogue(int index) {
    if (index == 0) return L"真鍮の勲章を付けた威厳あるサービトン伯爵アーサーの大型肖像画。";
    if (index == 1) return L"アーサー閣下の遺体が倒れていた場所。午前2時に殺害された後病院へ搬送され、背後の頸動脈が手斧で深く斬られていた。";
    if (index == 2) return L"朝7時にヴィクトリア嬢が開けた重厚なオークの扉。無理に侵入された痕跡はない。";
    if (index == 3) return L"屋敷の庭園を見下ろす大きなアーチ型の窓。外では今も雨が降っている。";
    return L"書斎には誰もいない。暖炉の上にはアーサー閣下の肖像画が掛けられている。";
}

// ============================================================================
// 午後5時 AI推理セッション
// ============================================================================

std::vector<ScriptLine> getAfternoonDeductionIntroSequence() {
    return {
        { L"ナレーション", L"2129年6月21日 午後5時\n警察たちが忙しなく手斧を探し回っている。誰も動くなと厳命されたため、僕とルシエンは応接室で待っている。", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_NONE, L"", L"", false, BG_STUDY },
        { L"ルシエン", L"これじゃしばらく捜査は無理だな。待っている間に今までの情報を整理してみるか？", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
        { L"ルシエン", L"助手君は推理をするのは初めてだろう？ 僕も誰かと一緒にやるのは初めてかもしれないな。", EXPR_IDLE, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
        { L"ルシエン", L"一緒に推理してみようじゃないか。", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", true, BG_STUDY }
    };
}

std::vector<ScriptLine> getDeductionTopicLeadInSequence(int step) {
    if (step == 1) {
        return {
            { L"ルシエン", L"ヴィクトリア嬢は書斎でアーサー閣下のご遺体を最初に発見した方だよな。", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"僕", L"はい、そうです。", EXPR_IDLE, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"", L"", false, BG_STUDY }
        };
    } else if (step == 2) {
        return {
            { L"ルシエン", L"ケラー警部もまったく……どうしてあんな大事な証拠を紛失したんだろうな？", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"僕", L"もともとちょっとドジなところがある方なんですか？", EXPR_IDLE, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"", L"", false, BG_STUDY },
            { L"ルシエン", L"いや……普段はそんなタイプじゃないんだ。むしろかなり有能なんだよ。", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"僕", L"だとしたら、手斧を盗んだ人物は……", EXPR_SHOCKED, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"", L"", false, BG_STUDY }
        };
    }
    return {};
}

std::wstring getDeductionTopicPromptText(int step) {
    if (step == 0) {
        return L"まずは事件の発端から確認しよう。書斎がめちゃくちゃだったのは激しい揉み合いがあった証拠だ。\n"
               L"だがケラー警部の検視記録と照らし合わせると……明らかにおかしな点がないか？";
    } else if (step == 1) {
        return L"7時から8時の間に、まだ小学生低学年のヴィクトリア嬢が堅苦しい行政と宗教の本ばかりの書斎へ行った本当の理由は何だったんだろう？";
    } else if (step == 2) {
        return L"そうだ。あの厳重な警察の目を盗んで手斧を奪い去った者は、どんな人物だと思う？";
    }
    return L"";
}

std::wstring getDeductionHintText(int step) {
    if (step == 0) return L"ふむ、そう考えるのも無理はないが少し外れているな。アーサー閣下の死亡時の姿勢と傷の位置をもう一度思い出してみろ。揉み合う隙なんてあったか？";
    if (step == 1) return L"そうだな……書斎には子ども向けの童話なんて一冊もなかった。だがさっき僕が閣下の書類の中で見つけた「あれ」を思い出してみてくれ。";
    if (step == 2) return L"見知らぬ部外者が警官だらけの屋敷から証拠品だけをうまく抜き取れるだろうか？ 屋敷の動線を知り尽くした者でなければ不可能だ。";
    return L"";
}

std::vector<ScriptLine> getDeductionPassSequence(int step, const std::wstring& aiFeedback) {
    std::vector<ScriptLine> seq;
    if (step == 0) {
        if (!aiFeedback.empty()) seq.push_back({ L"ルシエン", aiFeedback, EXPR_OBJECTION, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", true, BG_STUDY });
        seq.push_back({ L"ルシエン", L"ビンゴ！ まさにそれだ！ 椅子に座ったまま背後から一撃で即死したのに、一体誰とどうやって激しい揉み合いができるんだ？", EXPR_OBJECTION, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", aiFeedback.empty(), BG_STUDY });
        seq.push_back({ L"ルシエン", L"つまりあの荒れ具合は、強盗に見せかけた芝居か、殺害後に必死に何かを探して漁った痕跡だということさ！", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY });
        seq.push_back({ L"メモ追加", L"書斎の乱雑な状態は揉み合いの跡ではなく、事後の偽装か何かを探して荒らした痕跡である。", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_NONE, L"", L"memo_deduction_1", true, BG_STUDY });
    } else if (step == 1) {
        if (!aiFeedback.empty()) seq.push_back({ L"ルシエン", aiFeedback, EXPR_OBJECTION, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", true, BG_STUDY });
        seq.push_back({ L"ルシエン", L"素晴らしい！ 鋭い洞察だ。新大陸へ旅立った父親がどれだけ恋しかったか。毎朝、屋敷の郵便が集まる伯爵の机へと走ったんだろう。", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", aiFeedback.empty(), BG_STUDY });
        seq.push_back({ L"ルシエン", L"お父さんの手紙を楽しみに扉を開けたら、伯父さんの変わり果てた姿を目にしてしまったんだ……ヴィクトリア嬢は本当に気の毒だな。", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY });
        seq.push_back({ L"メモ追加", L"ヴィクトリア嬢が書斎に行った理由は、新大陸の父（ベネディクト）から届いた手紙を確認するためだった。", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_NONE, L"", L"memo_deduction_2", true, BG_STUDY });
    } else if (step == 2) {
        if (!aiFeedback.empty()) seq.push_back({ L"ルシエン", aiFeedback, EXPR_OBJECTION, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", true, BG_STUDY });
        seq.push_back({ L"ルシエン", L"正解だ！ 警官だらけの屋敷で証拠品を持ち去れるのは、どちらか一人しかいない。", EXPR_OBJECTION, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", aiFeedback.empty(), BG_STUDY });
        seq.push_back({ L"ルシエン", L"屋敷の隠し通路や巡回ルートを把握した「内部の人間」か、警察に手を回せるほどの巨大な黒幕だ。", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY });
        seq.push_back({ L"ルシエン", L"手斧に決定的な痕跡が残っていたから、必死に回収したのさ！", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY });
        seq.push_back({ L"メモ追加", L"手斧を盗んだ者は屋敷の内部事情を知り尽くした人物か、警察を動かせる権力者である。", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_NONE, L"", L"memo_deduction_3", true, BG_STUDY });
    }
    return seq;
}

// ============================================================================
// 1日目エピローグ
// ============================================================================

std::vector<ScriptLine> getDay1EpilogueSequence() {
    return {
        { L"ルシエン", L"今日得られた情報はここまでみたいだな。もう少し調べたいこともあるんだが……", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
        { L"ナレーション", L"ルシエンと僕は静かにケラー警部を見つめた。", EXPR_THINKING, CHAR_LUCIEN, CHAR_KELLER, CHAR_NONE, L"", L"", false, BG_STUDY },
        { L"ケラー警部", L"………………", EXPR_SHOCKED, CHAR_LUCIEN, CHAR_KELLER, CHAR_KELLER, L"", L"", false, BG_STUDY },
        { L"ケラー警部", L"………………", EXPR_SHOCKED, CHAR_LUCIEN, CHAR_KELLER, CHAR_KELLER, L"", L"", false, BG_STUDY },
        { L"ケラー警部", L"……………… 申し訳ないことになった。", EXPR_SHOCKED, CHAR_LUCIEN, CHAR_KELLER, CHAR_KELLER, L"", L"", false, BG_STUDY },
        { L"ケラー警部", L"日も暮れた、もう帰っていいぞ。我々は手斧を見つけ出すまで帰れそうもない。", EXPR_THINKING, CHAR_LUCIEN, CHAR_KELLER, CHAR_KELLER, L"", L"", false, BG_STUDY },
        { L"ルシエン", L"僕らは容疑者リストから外れたってことですか？", EXPR_SMUG, CHAR_LUCIEN, CHAR_KELLER, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
        { L"ケラー警部", L"そういうわけじゃないが……もう帰れ。時間がかかりそうだからな。", EXPR_THINKING, CHAR_LUCIEN, CHAR_KELLER, CHAR_KELLER, L"", L"", false, BG_STUDY },
        { L"ルシエン", L"さすがケラー警部、融通が利きますね？", EXPR_SMUG, CHAR_LUCIEN, CHAR_KELLER, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
        { L"ケラー警部", L"……", EXPR_THINKING, CHAR_LUCIEN, CHAR_KELLER, CHAR_KELLER, L"", L"", false, BG_STUDY },
        { L"ナレーション", L"ルシエンと僕は屋敷を後にした。", EXPR_IDLE, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_NONE, L"", L"", false, BG_MANSION_GATE },
        { L"ルシエン", L"おそらく手斧が見つかるまで、屋敷への出入りは難しいだろうね。", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_MANSION_GATE },
        { L"僕", L"屋敷が一番大事な場所なのに……", EXPR_IDLE, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"", L"", false, BG_MANSION_GATE },
        { L"ルシエン", L"でも一番大事な場所に一番決定的な手がかりがあるとは限らないさ。案外、思わぬところから意外な手がかりが出るものだよ。", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_MANSION_GATE },
        { L"僕", L"犯行の背景や動機を持つ人物を外から洗い出す方向で進むということですか？", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"", L"", false, BG_MANSION_GATE },
        { L"ルシエン", L"そういうこと。助手君も今日は上がって、明日は早めに出社してくれ。", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_MANSION_GATE },
        { L"僕", L"わかりました。", EXPR_IDLE, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"", L"", false, BG_MANSION_GATE },
        { L"システム案内", L"[ 2129年6月21日水曜日 - 1日目捜査終了 / Day 1 Complete ]", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_NONE, L"", L"", true, BG_MANSION_GATE }
    };
}

std::wstring getDeductionFailDialogue(int step, const std::wstring& aiFeedback) {
    if (!aiFeedback.empty()) return aiFeedback;
    return getDeductionHintText(step);
}

} // namespace story_ja
