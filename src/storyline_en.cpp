#include "storyline.h"

namespace story_en {

// ============================================================================
// Casebook Database (Profiles & Evidence - English)
// ============================================================================

void initStoryDatabase(std::vector<CharacterProfile>& profiles, std::vector<EvidenceItem>& evidences) {
    profiles = {
        { L"protagonist", L"Me", L"Field Assistant, Lucien Agency", L"Field assistant at Lucien's detective agency (the player). Runs the legwork to gather clues and testimonies.", true },
        { L"lucien", L"Lucien", L"Genius Armchair Detective", L"A brilliant armchair detective. Reflects from her chair and deduces contradictions from the clues her assistant brings back.", true },
        { L"arthur", L"Lord Arthur (Arthur Blackwood)", L"[Victim] Earl of Surbiton", L"Earl of Surbiton and a titan of the railway industry. Murdered in his study at 2:00 AM.", false },
        { L"william", L"William", L"[Client] Servant of House Surbiton", L"A servant of the Surbiton household who came to Lucien's office asking to uncover the truth behind Lord Arthur's murder.", false },
        { L"victoria", L"Victoria", L"[Suspect 1] Lord Arthur's Niece", L"Lord Arthur's niece and daughter of Lord Benedict. She discovered the body when she opened the study door that morning.", false },
        { L"chamberlain", L"Dr. Chamberlain (Andrew Chamberlain)", L"[Suspect 2] Chairman, Surbiton Guild", L"Chief engineer of the Surbiton Railway and chairman of the Corporate Guild. Clashed bitterly with Lord Arthur over next-gen steam patents and railway concessions.", false },
        { L"benedict", L"Lord Benedict", L"Lord Arthur's Brother · Merchant", L"Lord Arthur's younger brother and Victoria's father. Currently running a trading venture in New Atlas across the sea with Lord Arthur's backing.", false },
        { L"keller", L"Inspector Keller", L"Imperial Police Detective (Rank 3)", L"Oversees the crime scene for the Imperial Police. Wary of Lucien stealing the credit, yet agrees to share information.", false },
        { L"valeria", L"Valeria", L"Head Maid of House Surbiton", L"Strict and imposing. Deeply distrustful of the Imperial Police, she strongly pushed to hire a private detective.", false }
    };

    evidences = {
        { L"newspaper", L"Today's Morning Paper", L"[Newspaper]", L"Wednesday, June 21, 2129 — Praecipui. At around 2:00 AM today, Lord Arthur was murdered by an unidentified assailant inside his study.", false },
        { L"crime_scene_tape", L"Masking Tape Outline", L"[Scene Clue]", L"Inside the Surbiton study. Masking tape marks where Lord Arthur's body lay. Police removed the body to Duke Serenus Hospital this morning.", false },
        { L"portrait", L"Portrait of Lord Arthur", L"[Study Clue]", L"A grand portrait hanging above the fireplace, depicting the dignified Earl of Surbiton wearing his brass medal.", false },
        { L"memo_cause", L"[Memo] Cause of Death & Build", L"[Drawing Room]", L"Victim died at 2:00 AM. Struck from behind with a hatchet on the right carotid artery while seated. Culprit is estimated to be at least 160 cm tall.", false },
        { L"memo_victoria", L"[Memo] Victoria's Study Visit", L"[Drawing Room]", L"Lady Victoria visited the study on the morning of the murder and discovered Lord Arthur's body. Her reason for visiting is unknown.", false },
        { L"memo_benedict", L"[Memo] Benedict's New World Venture", L"[Drawing Room]", L"Mr. Benedict is conducting a trading business in the New World with Lord Arthur's financial support.", false },
        { L"memo_hatchet_lost", L"[Memo] Missing Hatchet", L"[Incident]", L"Inspector Keller has lost the murder weapon—the hatchet.", false },
        { L"memo_alibi", L"[Memo] Night Staff Alibi", L"[Servants' Quarters]", L"At the time of the murder, the night-shift servants were all asleep, and the guards were playing poker in the hall.", false },
        { L"memo_crime_scene_state", L"[Memo] Report Time & Study State", L"[Servants' Quarters]", L"The incident was reported around 7:00 AM. Lord Arthur was found collapsed in the second-floor study. There were signs of a struggle.", false },
        { L"memo_chamberlain_conflict", L"[Memo] Conflict with Chamberlain", L"[Servants' Quarters]", L"Lord Arthur claimed Andrew Chamberlain sought to undermine Surbiton's rule. There was likely a dispute over the railway concession.", false },
        { L"memo_deduction_1", L"[Memo] Truth of the Messy Study", L"[Deduction]", L"The mess in the study was not from a struggle, but staged afterward—or left by someone frantically searching for something.", false },
        { L"memo_deduction_2", L"[Memo] Why Victoria Visited", L"[Deduction]", L"Lady Victoria went to the study to check for a letter from her father (Benedict) in the New World.", false },
        { L"memo_deduction_3", L"[Memo] Who Stole the Hatchet", L"[Deduction]", L"Whoever stole the hatchet either knows the manor inside and out, or holds enough power to pull strings inside the police.", false }
    };
}

// ============================================================================
// Opening Script (59 lines — 1:1 with story_ko)
// ============================================================================

std::vector<ScriptLine> getOpeningScript() {
    return {
        { L"Narration", L"Lonidia, 2129.\nA light rain falls over the city as I push open the door of a small storefront office on Silvius Street.", EXPR_IDLE, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_NONE, L"", L"", false, BG_OFFICE },
        { L"Narration", L"*Jingle*", EXPR_IDLE, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_NONE, L"", L"", true, BG_OFFICE },
        { L"Lucien", L"Ah, you're finally here! Assistant, have you seen this morning's paper?", EXPR_IDLE, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_OFFICE },
        { L"Narration", L"Lucien handed me the newspaper as I sat down across the table.", EXPR_IDLE, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_NONE, L"", L"", false, BG_OFFICE },
        { L"Lucien", L"Looks like there's been a murder in Surbiton...", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_OFFICE },
        { L"Newspaper", L"I pick up the paper and read the article.\nWednesday, June 21, 2129 — Praecipui.\nAt around 2:00 AM today, Lord Arthur was murdered by an unidentified assailant in his own study. The Imperial Police are currently working to identify a suspect, however...", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"arthur", L"newspaper", true, BG_OFFICE },
        { L"Me", L"Lord Arthur...? Lord Arthur is the Earl of Surbiton, isn't he?", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"", L"", false, BG_OFFICE },
        { L"Lucien", L"Indeed... quite a mess...\n    —Though something even bigger just happened....", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_OFFICE },
        { L"Me", L"Huh? What do you mean??", EXPR_SHOCKED, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"", L"", false, BG_OFFICE },
        { L"Lucien", L"Actually... a servant from Surbiton just stopped by this very office. He asked us to solve the case.", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"william", L"", true, BG_OFFICE },
        { L"Me", L"What? *This* case??", EXPR_SHOCKED, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"", L"", false, BG_OFFICE },
        { L"Lucien", L"That's right! First, let's head over to Surbiton.", EXPR_OBJECTION, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", true, BG_OFFICE },
        { L"Narration", L"Wednesday morning, June 21, 2129. Front gate of Surbiton Manor.", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_WILLIAM, CHAR_NONE, L"", L"", false, BG_MANSION_GATE },
        { L"Me", L"Good morning. We're from the Lucien Detective Agency.", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_WILLIAM, CHAR_PROTAGONIST, L"", L"", false, BG_MANSION_GATE },
        { L"William", L"Good morning. I am William, a servant of House Surbiton. Allow me to show you to the scene first.", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_WILLIAM, CHAR_WILLIAM, L"", L"", false, BG_MANSION_GATE },
        { L"Narration", L"We enter Surbiton Manor.\nLord Arthur's study. Masking tape marks the spot where the body lay.", EXPR_THINKING, CHAR_LUCIEN, CHAR_WILLIAM, CHAR_NONE, L"", L"crime_scene_tape", true, BG_CRIME_SCENE },
        { L"Lucien", L"Mr. William. When was the body removed?", EXPR_THINKING, CHAR_LUCIEN, CHAR_WILLIAM, CHAR_LUCIEN, L"", L"", false, BG_CRIME_SCENE },
        { L"William", L"The police took it away this morning. It currently rests at Duke Serenus Hospital.", EXPR_THINKING, CHAR_LUCIEN, CHAR_WILLIAM, CHAR_WILLIAM, L"", L"", false, BG_CRIME_SCENE },
        { L"Lucien", L"How are the funeral arrangements coming along?", EXPR_THINKING, CHAR_LUCIEN, CHAR_WILLIAM, CHAR_LUCIEN, L"", L"", false, BG_CRIME_SCENE },
        { L"William", L"The funeral is scheduled for next Saturday.", EXPR_IDLE, CHAR_LUCIEN, CHAR_WILLIAM, CHAR_WILLIAM, L"", L"", false, BG_CRIME_SCENE },
        { L"Lucien", L"...I see. Now then, Assistant, let's look around the crime scene.", EXPR_IDLE, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_CRIME_SCENE },
        { L"Narration", L"We step deeper inside the study.\nAbove the fireplace hangs a portrait of Lord Arthur.", EXPR_THINKING, CHAR_LUCIEN, CHAR_WILLIAM, CHAR_NONE, L"", L"portrait", true, BG_PORTRAIT_ZOOM },
        { L"Me", L"Mr. William. Who was the first to find Lord Arthur's body?", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_WILLIAM, CHAR_PROTAGONIST, L"", L"", false, BG_CRIME_SCENE },
        { L"William", L"It was Lady Victoria. She opened the study door this morning and found him.", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_WILLIAM, CHAR_WILLIAM, L"victoria", L"", true, BG_CRIME_SCENE },
        { L"Me", L"How is Lady Victoria related to the victim?", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_WILLIAM, CHAR_PROTAGONIST, L"", L"", false, BG_CRIME_SCENE },
        { L"William", L"She is Lord Arthur's niece—the daughter of his younger brother, Lord Benedict.", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_WILLIAM, CHAR_WILLIAM, L"benedict", L"", false, BG_CRIME_SCENE },
        { L"Lucien", L"Where is Lord Benedict, that he left his daughter here?", EXPR_THINKING, CHAR_LUCIEN, CHAR_WILLIAM, CHAR_LUCIEN, L"", L"", false, BG_CRIME_SCENE },
        { L"William", L"Lord Benedict departed Surbiton last week for New Atlas in the New World. It is hardly a fitting environment for a child.", EXPR_IDLE, CHAR_LUCIEN, CHAR_WILLIAM, CHAR_WILLIAM, L"", L"", false, BG_CRIME_SCENE },
        { L"Narration", L"Just then, the study door swings open and a man marches in.", EXPR_SHOCKED, CHAR_LUCIEN, CHAR_KELLER, CHAR_NONE, L"", L"", true, BG_CRIME_SCENE },
        { L"Inspector Keller", L"WHAAAAT---! Mr. William! You went and hired a private detective after all---! Do you trust the Imperial Police that little---?!", EXPR_SHOCKED, CHAR_WILLIAM, CHAR_KELLER, CHAR_KELLER, L"keller", L"", true, BG_CRIME_SCENE },
        { L"Lucien", L"Ack...! Of all people, Inspector Keller...?", EXPR_SHOCKED, CHAR_LUCIEN, CHAR_KELLER, CHAR_LUCIEN, L"", L"", false, BG_CRIME_SCENE },
        { L"Inspector Keller", L"And of all detectives, *Lucien*...! Are you planning to skim the evidence we bled to collect and swoop off with the culprit again----?!", EXPR_SHOCKED, CHAR_LUCIEN, CHAR_KELLER, CHAR_KELLER, L"", L"", false, BG_CRIME_SCENE },
        { L"Lucien", L"Oh, come now~ Wouldn't it be nice if we worked together for once~?", EXPR_SMUG, CHAR_LUCIEN, CHAR_KELLER, CHAR_LUCIEN, L"", L"", false, BG_CRIME_SCENE },
        { L"Inspector Keller", L"NEVER!!!!!!! Every time a private sleuth steals credit from the Imperial Police, our authority and honor sink straight through the floor!!!!", EXPR_SHOCKED, CHAR_LUCIEN, CHAR_KELLER, CHAR_KELLER, L"", L"", false, BG_CRIME_SCENE },
        { L"Valeria", L"Silence, all of you!", EXPR_SHOCKED, CHAR_VALERIA, CHAR_KELLER, CHAR_VALERIA, L"valeria", L"", true, BG_CRIME_SCENE },
        { L"Narration", L"The sudden bark of authority drops a chill over the study.", EXPR_SHOCKED, CHAR_VALERIA, CHAR_KELLER, CHAR_NONE, L"", L"", false, BG_CRIME_SCENE },
        { L"Valeria", L"What is the meaning of this racket with the master lying dead!!", EXPR_SHOCKED, CHAR_VALERIA, CHAR_KELLER, CHAR_VALERIA, L"", L"", false, BG_CRIME_SCENE },
        { L"Inspector Keller", L"Gah...! Madam Valeria...", EXPR_SHOCKED, CHAR_VALERIA, CHAR_KELLER, CHAR_KELLER, L"", L"", false, BG_CRIME_SCENE },
        { L"Me", L"(Why does the air turn suffocating every time someone new walks in..)", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_KELLER, CHAR_PROTAGONIST, L"", L"", false, BG_CRIME_SCENE },
        { L"Valeria", L"If your lot had solved cases properly in the first place, we would never have needed a private detective. Kindly focus on finding the killer, Inspector Keller!!", EXPR_SHOCKED, CHAR_VALERIA, CHAR_KELLER, CHAR_VALERIA, L"", L"", false, BG_CRIME_SCENE },
        { L"Narration", L"Madam Valeria slams the door shut on her way out.", EXPR_IDLE, CHAR_LUCIEN, CHAR_KELLER, CHAR_NONE, L"", L"", true, BG_CRIME_SCENE },
        { L"William", L"...That was Valeria, head maid of House Surbiton. She was the one who insisted most strongly on hiring you.", EXPR_IDLE, CHAR_LUCIEN, CHAR_WILLIAM, CHAR_WILLIAM, L"", L"", false, BG_CRIME_SCENE },
        { L"Inspector Keller", L"...Wait. How does Madam Valeria even know who you are, Lucien?", EXPR_THINKING, CHAR_LUCIEN, CHAR_KELLER, CHAR_KELLER, L"", L"", false, BG_CRIME_SCENE },
        { L"Lucien", L"Well, we *are* pretty famous, you know~", EXPR_SMUG, CHAR_LUCIEN, CHAR_KELLER, CHAR_LUCIEN, L"", L"", false, BG_CRIME_SCENE },
        { L"Inspector Keller", L"Hmph. Fine, do your worst.", EXPR_THINKING, CHAR_LUCIEN, CHAR_KELLER, CHAR_KELLER, L"", L"", false, BG_CRIME_SCENE },
        { L"Lucien", L"Inspector Keller, instead of fighting, how about we share information? All we need is our fee, after all...", EXPR_SMUG, CHAR_LUCIEN, CHAR_KELLER, CHAR_LUCIEN, L"", L"", false, BG_CRIME_SCENE },
        { L"Lucien", L"Besides, word that an Earl's house distrusted His Majesty's police enough to hire a private eye wouldn't look great in Surbiton, would it?", EXPR_SMUG, CHAR_LUCIEN, CHAR_KELLER, CHAR_LUCIEN, L"", L"", false, BG_CRIME_SCENE },
        { L"Lucien", L"So let's play nice together~", EXPR_SMUG, CHAR_LUCIEN, CHAR_KELLER, CHAR_LUCIEN, L"", L"", false, BG_CRIME_SCENE },
        { L"Inspector Keller", L"...Hmph. I won't write a single word of credit for you in my report, so do as you please.", EXPR_THINKING, CHAR_LUCIEN, CHAR_KELLER, CHAR_KELLER, L"", L"", false, BG_CRIME_SCENE },
        { L"Lucien", L"That's totally fine by me—let's join forces this time~", EXPR_SMUG, CHAR_LUCIEN, CHAR_KELLER, CHAR_LUCIEN, L"", L"", false, BG_CRIME_SCENE },
        { L"Inspector Keller", L"...Very well.", EXPR_IDLE, CHAR_LUCIEN, CHAR_KELLER, CHAR_KELLER, L"", L"", false, BG_CRIME_SCENE },
        { L"Narration", L"Inspector Keller tosses a thick stack of files our way.", EXPR_IDLE, CHAR_LUCIEN, CHAR_KELLER, CHAR_NONE, L"", L"", true, BG_CRIME_SCENE },
        { L"Inspector Keller", L"Everything we've gathered so far. Return it when you're done.", EXPR_IDLE, CHAR_LUCIEN, CHAR_KELLER, CHAR_KELLER, L"", L"", false, BG_CRIME_SCENE },
        { L"Lucien", L"Sure thing~", EXPR_SMUG, CHAR_LUCIEN, CHAR_KELLER, CHAR_LUCIEN, L"", L"", false, BG_CRIME_SCENE },
        { L"Narration", L"Lucien and I take the stack of case files and head to the drawing room.", EXPR_IDLE, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_NONE, L"", L"", false, BG_STUDY },
        { L"Lucien", L"I'll comb through these reports right here. Assistant, go take a look around the manor.", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
        { L"Me", L"So the legwork falls to me again...", EXPR_IDLE, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"", L"", false, BG_STUDY },
        { L"Lucien", L"Heh heh. I'm counting on you~", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
        { L"System Notice", L"June 21, 2129 — 1:00 PM\nMove freely around the manor to collect clues and testimonies.", EXPR_IDLE, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_NONE, L"", L"", true, BG_STUDY }
    };
}

// ============================================================================
// Drawing Room Topic Sequences
// ============================================================================

std::vector<ScriptLine> getReceptionTopicSequence(int index, bool& outHatchetLost) {
    outHatchetLost = false;
    if (index == 0) {
        return {
            { L"Lucien", L"Hmm. Inspector Keller actually did solid work. Barely half a day since the report, and he's already compiled this much.", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"Me", L"An Earl is involved, after all. His Grace Serenus must be keeping a close eye on this.", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"", L"", false, BG_STUDY },
            { L"Lucien", L"They *are* a branch house of His Grace Serenus...", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"Lucien", L"Anyway, according to Keller's notes, Lord Arthur died from a ruptured carotid artery inflicted by a hatchet. Since he was struck from behind while seated, the killer must be at least 160 cm tall.", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", true, BG_STUDY },
            { L"Memo Added", L"Victim died at 2:00 AM. Struck from behind with a hatchet on the right carotid artery while seated. Culprit is estimated to be at least 160 cm tall.", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_NONE, L"", L"memo_cause", true, BG_STUDY }
        };
    } else if (index == 1) {
        return {
            { L"Lucien", L"Have you never met Inspector Keller, Assistant? You've been working here for months now.", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"Me", L"Forget Keller—this is the first time I've even seen *you* work...", EXPR_IDLE, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"", L"", false, BG_STUDY },
            { L"Lucien", L"Heh, things have been quiet lately, so fair enough.", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"Lucien", L"Still, no cases usually means peace and quiet, doesn't it?", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"Lucien", L"Keller is a Rank 3 detective at the East Lonidia Precinct. Violent crimes unit, so we'll be bumping into him a lot.", EXPR_IDLE, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"Lucien", L"The higher our fame rises, the louder people ask what the Imperial Police were doing—so it's no wonder he finds us awkward.", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"Lucien", L"He's not a bad guy, though. I can understand where he's coming from.", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY }
        };
    } else if (index == 2) {
        return {
            { L"Lucien", L"Oh, you met Lady Victoria? Here's her statement. No need to dredge up awful memories—let's not press her until she's recovered.", EXPR_IDLE, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"Lucien", L"According to this, she stopped by the study before heading to the Royal School this morning and discovered Lord Arthur's body.", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"Me", L"There didn't look like any books a child would read in that study...", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"", L"", false, BG_STUDY },
            { L"Lucien", L"Heh. Maybe she snuck in to peek at something meant for grown-ups.", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"Me", L"(I only saw books on administration and religion..)", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"", L"", false, BG_STUDY },
            { L"Memo Added", L"Lady Victoria visited the study on the morning of the murder and discovered Lord Arthur's body. Her reason for visiting is unknown.", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_NONE, L"", L"memo_victoria", true, BG_STUDY }
        };
    } else if (index == 3) {
        return {
            { L"Me", L"Why did Mr. Benedict go to New Atlas?", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"", L"", false, BG_STUDY },
            { L"Lucien", L"Heh heh heh. I just found out myself.", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"Lucien", L"I spotted a letter while sorting through Lord Arthur's papers.", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"Me", L"A letter?", EXPR_SHOCKED, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"", L"", false, BG_STUDY },
            { L"Lucien", L"Yeah. With Lord Arthur's funding, he's launched a pretty ambitious trading venture in the New World.", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"Lucien", L"There aren't many easy fortunes left to carve out in the Old World anymore.", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"Me", L"A noble's second son wouldn't want to become a grease-stained factory owner, I suppose.", EXPR_IDLE, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"", L"", false, BG_STUDY },
            { L"Lucien", L"The New World is a land of opportunity—and untamed risks just the same.", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"Me", L"So that's why he left Lady Victoria behind here.", EXPR_IDLE, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"", L"", false, BG_STUDY },
            { L"Memo Added", L"Mr. Benedict is conducting a trading business in the New World with Lord Arthur's financial support.", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_NONE, L"", L"memo_benedict", true, BG_STUDY }
        };
    } else if (index == 4) {
        outHatchetLost = true;
        return {
            { L"Me", L"Valeria seems convinced Chamberlain had plenty of motive to kill Lord Arthur.", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"", L"", false, BG_STUDY },
            { L"Lucien", L"Hmm... their rivalry is certainly famous.", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"Lucien", L"Still, knowing he'd be suspect number one, would Chamberlain really take a risk that obvious?", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"Me", L"True enough. His Grace Serenus has the final say on the railway concession anyway.", EXPR_IDLE, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"", L"", false, BG_STUDY },
            { L"Lucien", L"Chamberlain isn't the one who stands to gain the most here. And really, why did Lord Arthur never remarry?", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"Me", L"(Has she been listening to too many radio dramas..)", EXPR_IDLE, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"", L"", false, BG_STUDY },
            { L"Lucien", L"We should look into Lord Arthur's maternal relatives too. Keep investigating here, Assistant.", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"Inspector Keller", L"WHAAAAT--! You two! What do you think you're doing in here!!!!", EXPR_SHOCKED, CHAR_LUCIEN, CHAR_KELLER, CHAR_KELLER, L"", L"", true, BG_STUDY },
            { L"Me", L"We were discussing who might have killed His Lordship.", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_KELLER, CHAR_PROTAGONIST, L"", L"", false, BG_STUDY },
            { L"Inspector Keller", L"Forget that!! Hand over the evidence right this instant!!!!", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_KELLER, CHAR_KELLER, L"", L"", false, BG_STUDY },
            { L"Me", L"Huh?? (Is this guy a mugger?)", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_KELLER, CHAR_PROTAGONIST, L"", L"", false, BG_STUDY },
            { L"Inspector Keller", L"I said we'd share *information*, not let you quietly pocket physical evidence!!!!!", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_KELLER, CHAR_KELLER, L"", L"", false, BG_STUDY },
            { L"Me", L"We didn't steal anything!", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_KELLER, CHAR_PROTAGONIST, L"", L"", false, BG_STUDY },
            { L"Inspector Keller", L"...? You didn't take the hatchet?", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_KELLER, CHAR_KELLER, L"", L"", false, BG_STUDY },
            { L"Lucien", L"??? Wait—it was *stolen*?", EXPR_SHOCKED, CHAR_LUCIEN, CHAR_KELLER, CHAR_LUCIEN, L"", L"", true, BG_STUDY },
            { L"Narration", L"All the color drains from Inspector Keller's face as cold sweat beads down his brow...", EXPR_SHOCKED, CHAR_LUCIEN, CHAR_KELLER, CHAR_NONE, L"", L"", false, BG_STUDY },
            { L"Inspector Keller", L"...? ....? ........?", EXPR_SHOCKED, CHAR_LUCIEN, CHAR_KELLER, CHAR_KELLER, L"", L"", false, BG_STUDY },
            { L"Inspector Keller", L"Oh.", EXPR_SHOCKED, CHAR_LUCIEN, CHAR_KELLER, CHAR_KELLER, L"", L"", true, BG_STUDY },
            { L"Narration", L"Keller spins around and bolts straight out of the room.", EXPR_IDLE, CHAR_LUCIEN, CHAR_KELLER, CHAR_NONE, L"", L"", true, BG_STUDY },
            { L"Inspector Keller", L"What were the Rank 2 officers guarding the evidence doing!!!! Find that hatchet NOW!!!!!!!!", EXPR_SHOCKED, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_NONE, L"", L"", true, BG_STUDY },
            { L"Lucien", L"Wasn't the hatchet the most crucial piece of evidence? How on earth did they lose it..", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"Me", L"Now I understand why Valeria doesn't trust the police.", EXPR_IDLE, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"", L"", false, BG_STUDY },
            { L"Memo Added", L"Inspector Keller has lost the murder weapon—the hatchet.", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_NONE, L"", L"memo_hatchet_lost", true, BG_STUDY }
        };
    }
    return {};
}

// ============================================================================
// Garden Sequence
// ============================================================================

std::vector<ScriptLine> getGardenSequence() {
    return {
        { L"Narration", L"Sniff... sniff...", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VICTORIA, CHAR_NONE, L"", L"", false, BG_WINDOW_ZOOM },
        { L"Me", L"(Who's crying over there..)", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_VICTORIA, CHAR_PROTAGONIST, L"", L"", false, BG_WINDOW_ZOOM },
        { L"Narration", L"Following the sound, I find a young girl curled up behind a garden statue, weeping.", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VICTORIA, CHAR_NONE, L"", L"", false, BG_WINDOW_ZOOM },
        { L"Me", L"Excuse me... who are you?", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VICTORIA, CHAR_PROTAGONIST, L"", L"", false, BG_WINDOW_ZOOM },
        { L"Narration", L"The girl startles at my voice and shrinks back.", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_VICTORIA, CHAR_NONE, L"", L"", true, BG_WINDOW_ZOOM },
        { L"Victoria", L"Eek! Wh-who are you...?", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_VICTORIA, CHAR_VICTORIA, L"", L"", false, BG_WINDOW_ZOOM },
        { L"Me", L"I'm an assistant from the Lucien Detective Agency. I'm trying to find out who did this.", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VICTORIA, CHAR_PROTAGONIST, L"", L"", false, BG_WINDOW_ZOOM },
        { L"Narration", L"Her face darkens in an instant.", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_VICTORIA, CHAR_NONE, L"", L"", false, BG_WINDOW_ZOOM },
        { L"Me", L"(Now that I think of it, Lady Victoria was the first to find Lord Arthur's body..)", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_VICTORIA, CHAR_PROTAGONIST, L"", L"", false, BG_WINDOW_ZOOM },
        { L"Me", L"Are you Lady Victoria?", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VICTORIA, CHAR_PROTAGONIST, L"", L"", false, BG_WINDOW_ZOOM },
        { L"Victoria", L"Yes, that's me...", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VICTORIA, CHAR_VICTORIA, L"", L"", false, BG_WINDOW_ZOOM },
        { L"Me", L"(She must still be in terrible shock..)", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_VICTORIA, CHAR_PROTAGONIST, L"", L"", false, BG_WINDOW_ZOOM },
        { L"Me", L"(The police already questioned her. There's no point forcing her to relive it.)", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_VICTORIA, CHAR_PROTAGONIST, L"", L"", false, BG_WINDOW_ZOOM },
        { L"Me", L"I am very sorry for what happened. We will do everything we can to catch the culprit.", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VICTORIA, CHAR_PROTAGONIST, L"", L"", false, BG_WINDOW_ZOOM },
        { L"Victoria", L"...", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VICTORIA, CHAR_VICTORIA, L"", L"", false, BG_WINDOW_ZOOM },
        { L"Narration", L"Victoria meets my eyes for a brief moment, then curls back up behind the statue.\n(Unlocked Drawing Room topic: 'About Lady Victoria')", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VICTORIA, CHAR_NONE, L"", L"", true, BG_WINDOW_ZOOM }
    };
}

std::wstring getGardenRevisitText() {
    return L"Victoria is still curled up quietly behind the statue. Better not disturb her—let's check elsewhere.";
}

// ============================================================================
// Servants' Quarters Sequences
// ============================================================================

std::vector<ScriptLine> getServantsGreetingSequence() {
    return {
        { L"Narration", L"The servants hurry back and forth, seemingly preparing for Lord Arthur's funeral.", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_NONE, L"", L"", false, BG_MANSION_GATE },
        { L"Valeria", L"Ah, Detective Lucien's assistant. We are terribly busy here—it would be best if you looked elsewhere.", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
        { L"Me", L"Understood. My apologies.", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_PROTAGONIST, L"", L"", false, BG_MANSION_GATE },
        { L"Valeria", L"I have placed great hopes in Detective Lucien's skill. The Imperial Police can hardly be trusted...", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
        { L"Valeria", L"In any case, if you have questions, ask *me* directly rather than the other servants. As you can see, they have their hands full.", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE }
    };
}

std::vector<ScriptLine> getServantsTopicSequence(int index, bool& outUnlockChamberlain) {
    outUnlockChamberlain = false;
    if (index == 0) {
        return {
            { L"Me", L"I'd like to ask about what happened today.", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_PROTAGONIST, L"", L"", false, BG_MANSION_GATE },
            { L"Valeria", L"A dreadful tragedy befell us today. I seriously doubt Inspector Keller can catch Lord Arthur's killer...", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"Me", L"Both the police and we are doing our best. What happened around the time of the murder?", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_PROTAGONIST, L"", L"", false, BG_MANSION_GATE },
            { L"Valeria", L"Lord Arthur returned around 11:00 PM. As usual, he worked late sorting papers in his study.", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"Me", L"What was everyone doing around 2:00 AM, when the murder occurred?", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_PROTAGONIST, L"", L"", false, BG_MANSION_GATE },
            { L"Valeria", L"I was asleep, and we had separate guards and attendants assigned to the night shift. When I confronted them this morning...", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"Narration", L"Valeria's face suddenly flushes crimson with rage.", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_NONE, L"", L"", true, BG_MANSION_GATE },
            { L"Valeria", L"Those fools were dead asleep, and the guards were playing POKER together in the ground-floor hall! What utter incompetence!", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"Valeria", L"If you ask me, they're accomplices!! Drag the lot of them to the cellar and torture them—we'd have a confession in minutes!", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"Me", L"Wh-whoa...! Please calm down!!!", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_PROTAGONIST, L"", L"", false, BG_MANSION_GATE },
            { L"Valeria", L"Thirty years ago, men like that would have been thrown straight into the dungeon!", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"Me", L"(I'm starting to feel very grateful the Imperial Police took over arrest authority...)", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_PROTAGONIST, L"", L"", false, BG_MANSION_GATE },
            { L"Memo Added", L"At the time of the murder, the night-shift servants were all asleep, and the guards were playing poker in the hall.", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_NONE, L"", L"memo_alibi", true, BG_MANSION_GATE }
        };
    } else if (index == 1) {
        return {
            { L"Me", L"Why do you distrust the Imperial Police so much, Valeria?", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_PROTAGONIST, L"", L"", false, BG_MANSION_GATE },
            { L"Valeria", L"Thirty years since the Imperial Police were founded—if you strip local lords of arrest and investigative rights, you ought to show *some* competence!", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"Valeria", L"How can men who wear the Emperor's emblem be so hopelessly useless?", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"Me", L"Did something happen in the past?", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_PROTAGONIST, L"", L"", false, BG_MANSION_GATE },
            { L"Valeria", L"With His Majesty's backing, Surbiton industrialized rapidly. Migrants poured in from across the Empire, and public order unraveled.", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"Valeria", L"Yet when we reported crimes, the police wouldn't even show up—just made a token appearance and vanished. So we formed our own watch and arrested local thieves. Do you know what they did?", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"Valeria", L"They *prosecuted* us for unlawful exercise of arrest!", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", true, BG_MANSION_GATE },
            { L"Valeria", L"Spineless fools obsessed with authority while possessing zero ability! I will never trust the Imperial Police!", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"Inspector Keller", L"WHAAAAT---! What are you saying?! Back then the force was brand new and hopelessly understaff—", EXPR_SHOCKED, CHAR_VALERIA, CHAR_KELLER, CHAR_KELLER, L"", L"", true, BG_MANSION_GATE },
            { L"Valeria", L"Shut your mouth!", EXPR_SHOCKED, CHAR_VALERIA, CHAR_KELLER, CHAR_VALERIA, L"", L"", true, BG_MANSION_GATE },
            { L"Inspector Keller", L"...", EXPR_SHOCKED, CHAR_VALERIA, CHAR_KELLER, CHAR_KELLER, L"", L"", false, BG_MANSION_GATE },
            { L"Me", L"...", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_PROTAGONIST, L"", L"", false, BG_MANSION_GATE }
        };
    } else if (index == 2) {
        return {
            { L"Me", L"Were you the one who reported the murder?", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_PROTAGONIST, L"", L"", false, BG_MANSION_GATE },
            { L"Valeria", L"Yes. Around 7:00 AM, a scream echoed from the study. When I rushed in, Lord Arthur was on the floor and Lady Victoria sat sobbing beside him.", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"Valeria", L"I notified the police at once, of course—but how could I rely on them? I immediately dispatched a servant to retain Detective Lucien.", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"Me", L"What did the study look like when you first entered?", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_PROTAGONIST, L"", L"", false, BG_MANSION_GATE },
            { L"Valeria", L"The stench of blood hit me the moment I crossed the threshold. Blood soaked the carpet and spattered across the walls.", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"Valeria", L"The study was a complete wreck. Books scattered everywhere—just as you saw yourself earlier.", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"Memo Added", L"The incident was reported around 7:00 AM. Lord Arthur was found collapsed in the second-floor study. There were signs of a struggle.", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_NONE, L"", L"memo_crime_scene_state", true, BG_MANSION_GATE }
        };
    } else if (index == 3) {
        outUnlockChamberlain = true;
        return {
            { L"Me", L"What kind of man was Lord Arthur?", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_PROTAGONIST, L"", L"", false, BG_MANSION_GATE },
            { L"Valeria", L"A respected nobleman of Surbiton and a pillar of high society. After industrialization multiplied the administrative workload tenfold, he worked tirelessly.", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"Valeria", L"Though his wife passed childless over ten years ago... he loved her so deeply that he never remarried.", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"Me", L"(To think a nobleman living such a textbook life would be murdered.)", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_PROTAGONIST, L"", L"", false, BG_MANSION_GATE },
            { L"Me", L"Had Lord Arthur quarreled with anyone recently?", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_PROTAGONIST, L"", L"", false, BG_MANSION_GATE },
            { L"Valeria", L"Oh! OH!!!!!", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", true, BG_MANSION_GATE },
            { L"Me", L"(Wh-what's going on all of a sudden?)", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_PROTAGONIST, L"", L"", false, BG_MANSION_GATE },
            { L"Valeria", L"THAT MAN!!! How could I forget about *him*?!", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"Me", L"Who on earth are you talking about;;", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_PROTAGONIST, L"", L"", false, BG_MANSION_GATE },
            { L"Valeria", L"Chamberlain!! That wretch Chamberlain!", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"chamberlain", L"", true, BG_MANSION_GATE },
            { L"Me", L"Chamberlain?", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_PROTAGONIST, L"", L"", false, BG_MANSION_GATE },
            { L"Valeria", L"Andrew Chamberlain, chairman of the Surbiton Corporate Guild! That snake finally dared strike at Lord Arthur!", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"Me", L"Whoa, we don't have any proof yet..", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_PROTAGONIST, L"", L"", false, BG_MANSION_GATE },
            { L"Valeria", L"We need no proof! Everyone knows his wicked ambition!", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"Valeria", L"He rallies the nouveau-riche industrialists of Surbiton to undermine the Earl's rule!", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"Valeria", L"Every industrial charter in Surbiton was granted by the Emperor to Lord Arthur as Earl!", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"Valeria", L"Yet once wealth exploded here, parasites like Chamberlain crept in to line their own pockets.", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"Valeria", L"With bribes and lobbying they forced exemptions, built factories without our permission, and swallowed our assets whole!", EXPR_IDLE, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"Valeria", L"And when they tried grabbing the new railway concession too, Lord Arthur stood in their way..!!", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", false, BG_MANSION_GATE },
            { L"Valeria", L"That bastard...!!!", EXPR_SHOCKED, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_VALERIA, L"", L"", true, BG_MANSION_GATE },
            { L"Memo Added", L"Lord Arthur claimed Andrew Chamberlain sought to undermine Surbiton's rule. There was likely a dispute over the railway concession.\n(Unlocked Drawing Room topic: 'About Andrew Chamberlain')", EXPR_THINKING, CHAR_PROTAGONIST, CHAR_VALERIA, CHAR_NONE, L"", L"memo_chamberlain_conflict", true, BG_MANSION_GATE }
        };
    }
    return {};
}

// ============================================================================
// Study Examine Lines
// ============================================================================

std::wstring getStudyExamineDialogue(int index) {
    if (index == 0) return L"A large, dignified portrait of Arthur, Earl of Surbiton, wearing a brass medal.";
    if (index == 1) return L"Where Lord Arthur's body lay. Killed at 2:00 AM and later moved to the hospital; his carotid artery was deeply slashed from behind with a hatchet.";
    if (index == 2) return L"The heavy oak door Lady Victoria opened at 7:00 AM. There are no signs of forced entry.";
    if (index == 3) return L"A tall arched window overlooking the manor garden. Rain is still falling outside.";
    return L"The study is empty. Above the fireplace hangs a portrait of Lord Arthur.";
}

// ============================================================================
// 5:00 PM AI Deduction Session
// ============================================================================

std::vector<ScriptLine> getAfternoonDeductionIntroSequence() {
    return {
        { L"Narration", L"June 21, 2129 — 5:00 PM\nPolice bustle about searching for the missing hatchet. Ordered to stay put, Lucien and I wait in the drawing room.", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_NONE, L"", L"", false, BG_STUDY },
        { L"Lucien", L"We won't be able to investigate for a while. Care to piece together what we know while we wait?", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
        { L"Lucien", L"This is your first time deducing a case, right? Come to think of it, my first time doing it with a partner, too.", EXPR_IDLE, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
        { L"Lucien", L"Let's solve this together.", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", true, BG_STUDY }
    };
}

std::vector<ScriptLine> getDeductionTopicLeadInSequence(int step) {
    if (step == 1) {
        return {
            { L"Lucien", L"Lady Victoria was the first person to find Lord Arthur dead in the study.", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"Me", L"Yes, that's right.", EXPR_IDLE, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"", L"", false, BG_STUDY }
        };
    } else if (step == 2) {
        return {
            { L"Lucien", L"Honestly, Inspector Keller... how did he lose such a vital piece of evidence?", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"Me", L"Is he normally the clumsy type?", EXPR_IDLE, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"", L"", false, BG_STUDY },
            { L"Lucien", L"No... not usually.. He's actually pretty competent.", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
            { L"Me", L"Then the person who stole the hatchet...", EXPR_SHOCKED, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"", L"", false, BG_STUDY }
        };
    }
    return {};
}

std::wstring getDeductionTopicPromptText(int step) {
    if (step == 0) {
        return L"Let's start from the beginning. The wrecked study supposedly proves a fierce struggle took place.\n"
               L"Yet compared against Inspector Keller's autopsy report... doesn't something feel off?";
    } else if (step == 1) {
        return L"Between 7 and 8 AM, why did a young grade-schooler like Lady Victoria go into a study filled only with dry administration and religion books?";
    } else if (step == 2) {
        return L"Right. What kind of person could slip past that tight police guard and steal the hatchet?";
    }
    return L"";
}

std::wstring getDeductionHintText(int step) {
    if (step == 0) return L"Hmm, I see what you're getting at, but not quite. Think back to Lord Arthur's posture and wound. Could he even have put up a fight?";
    if (step == 1) return L"Well... there wasn't a single storybook in that study. Try recalling *what* I found among Lord Arthur's papers earlier.";
    if (step == 2) return L"Could a total stranger sneak past constables swarming the manor just to grab the weapon? Not unless they know the place like the back of their hand.";
    return L"";
}

std::vector<ScriptLine> getDeductionPassSequence(int step, const std::wstring& aiFeedback) {
    std::vector<ScriptLine> seq;
    if (step == 0) {
        if (!aiFeedback.empty()) seq.push_back({ L"Lucien", aiFeedback, EXPR_OBJECTION, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", true, BG_STUDY });
        seq.push_back({ L"Lucien", L"Bingo! Exactly! Struck dead instantly from behind while seated in his chair—who on earth could he have wrestled with?", EXPR_OBJECTION, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", aiFeedback.empty(), BG_STUDY });
        seq.push_back({ L"Lucien", L"Which means that mess was either staged to look like a robbery, or left behind by someone desperately searching for something!", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY });
        seq.push_back({ L"Memo Added", L"The mess in the study was not from a struggle, but staged afterward—or left by someone frantically searching for something.", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_NONE, L"", L"memo_deduction_1", true, BG_STUDY });
    } else if (step == 1) {
        if (!aiFeedback.empty()) seq.push_back({ L"Lucien", aiFeedback, EXPR_OBJECTION, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", true, BG_STUDY });
        seq.push_back({ L"Lucien", L"Brilliant! Sharp insight. Think how much she missed her father off in the New World. She must have run to the Earl's desk where the morning mail collects.", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", aiFeedback.empty(), BG_STUDY });
        seq.push_back({ L"Lucien", L"Hoping for a letter from Dad, she opened the door and walked straight into her uncle's corpse... Poor Lady Victoria.", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY });
        seq.push_back({ L"Memo Added", L"Lady Victoria went to the study to check for a letter from her father (Benedict) in the New World.", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_NONE, L"", L"memo_deduction_2", true, BG_STUDY });
    } else if (step == 2) {
        if (!aiFeedback.empty()) seq.push_back({ L"Lucien", aiFeedback, EXPR_OBJECTION, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", true, BG_STUDY });
        seq.push_back({ L"Lucien", L"Dead on! Only two kinds of people could snatch evidence out from under a house full of policemen.", EXPR_OBJECTION, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", aiFeedback.empty(), BG_STUDY });
        seq.push_back({ L"Lucien", L"An 'insider' who knows every secret passage and patrol route—or someone powerful enough to pull strings inside the police.", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY });
        seq.push_back({ L"Lucien", L"The hatchet must carry a decisive trace of them, so they risked everything to get it back!", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY });
        seq.push_back({ L"Memo Added", L"Whoever stole the hatchet either knows the manor inside and out, or holds enough power to pull strings inside the police.", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_NONE, L"", L"memo_deduction_3", true, BG_STUDY });
    }
    return seq;
}

// ============================================================================
// Day 1 Epilogue
// ============================================================================

std::vector<ScriptLine> getDay1EpilogueSequence() {
    return {
        { L"Lucien", L"That seems to be all we can learn here today. There's still more I'd like to check, though...", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
        { L"Narration", L"Lucien and I turn silently to look at Inspector Keller.", EXPR_THINKING, CHAR_LUCIEN, CHAR_KELLER, CHAR_NONE, L"", L"", false, BG_STUDY },
        { L"Inspector Keller", L"............", EXPR_SHOCKED, CHAR_LUCIEN, CHAR_KELLER, CHAR_KELLER, L"", L"", false, BG_STUDY },
        { L"Inspector Keller", L"............", EXPR_SHOCKED, CHAR_LUCIEN, CHAR_KELLER, CHAR_KELLER, L"", L"", false, BG_STUDY },
        { L"Inspector Keller", L"............ My apologies.", EXPR_SHOCKED, CHAR_LUCIEN, CHAR_KELLER, CHAR_KELLER, L"", L"", false, BG_STUDY },
        { L"Inspector Keller", L"It's getting late—you may head home. We won't be leaving until we find that hatchet.", EXPR_THINKING, CHAR_LUCIEN, CHAR_KELLER, CHAR_KELLER, L"", L"", false, BG_STUDY },
        { L"Lucien", L"So we're cleared as suspects, then?", EXPR_SMUG, CHAR_LUCIEN, CHAR_KELLER, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
        { L"Inspector Keller", L"Not quite... just go home. This is going to take a while.", EXPR_THINKING, CHAR_LUCIEN, CHAR_KELLER, CHAR_KELLER, L"", L"", false, BG_STUDY },
        { L"Lucien", L"Knew you were flexible deep down, Inspector~", EXPR_SMUG, CHAR_LUCIEN, CHAR_KELLER, CHAR_LUCIEN, L"", L"", false, BG_STUDY },
        { L"Inspector Keller", L"......", EXPR_THINKING, CHAR_LUCIEN, CHAR_KELLER, CHAR_KELLER, L"", L"", false, BG_STUDY },
        { L"Narration", L"Lucien and I stepped outside the manor.", EXPR_IDLE, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_NONE, L"", L"", false, BG_MANSION_GATE },
        { L"Lucien", L"Coming and going from the manor is probably off-limits until they find that hatchet.", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_MANSION_GATE },
        { L"Me", L"Even though the manor is the most important scene...", EXPR_IDLE, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"", L"", false, BG_MANSION_GATE },
        { L"Lucien", L"The most important scene doesn't always hold the decisive clue. Sometimes the truth turns up somewhere completely unexpected.", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_MANSION_GATE },
        { L"Me", L"So we pivot to tracking people with the background and motive to commit the crime?", EXPR_THINKING, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"", L"", false, BG_MANSION_GATE },
        { L"Lucien", L"Exactly. Head home and get some rest—come in early tomorrow, Assistant.", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_LUCIEN, L"", L"", false, BG_MANSION_GATE },
        { L"Me", L"Understood.", EXPR_IDLE, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_PROTAGONIST, L"", L"", false, BG_MANSION_GATE },
        { L"System Notice", L"[ Wednesday, June 21, 2129 — End of Day 1 Investigation / Day 1 Complete ]", EXPR_SMUG, CHAR_LUCIEN, CHAR_PROTAGONIST, CHAR_NONE, L"", L"", true, BG_MANSION_GATE }
    };
}

std::wstring getDeductionFailDialogue(int step, const std::wstring& aiFeedback) {
    if (!aiFeedback.empty()) return aiFeedback;
    return getDeductionHintText(step);
}

} // namespace story_en
