ValorLakefront_House2_MapScripts::
	.byte 0

ValorLakefront_House2_Text_PtNpc1:
	.string "How did you meet all the POKéMON that\n"
	.string "filled your POKéDEX?\p"
	.string "Did you work long and hard to catch and\n"
	.string "raise them?\p"
	.string "Did you receive them as gifts from\n"
	.string "friends?\p"
	.string "Maybe you got some in trades from\n"
	.string "around the world?\p"
	.string "Though everyone’s POKéDEXes may look\n"
	.string "the same, the stories they\p"
	.string "contain are all unique.$"

ValorLakefront_House2_EventScript_PtNpc1::
	lock
	faceplayer
	specialvar VAR_RESULT, SinnohIsDexComplete
	goto_if_eq VAR_RESULT, TRUE, ValorLakefront_House2_EventScript_Diploma
	msgbox ValorLakefront_House2_Text_PtNpc1, MSGBOX_DEFAULT
	release
	end

ValorLakefront_House2_EventScript_Diploma:
	call_if_unset FLAG_SN_DIPLOMA, ValorLakefront_House2_EventScript_FirstDiploma
	message ValorLakefront_House2_Text_Diploma
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	setflag FLAG_SN_DIPLOMA
	special Special_ShowDiploma
	release
	end

ValorLakefront_House2_EventScript_FirstDiploma:
	msgbox ValorLakefront_House2_Text_DexComplete, MSGBOX_DEFAULT
	return

@ Claude takes the blame and the credit for this game, and battles whoever completes the Pokédex
ValorLakefront_House2_EventScript_Claude::
	lock
	faceplayer
	specialvar VAR_RESULT, SinnohIsDexComplete
	goto_if_eq VAR_RESULT, TRUE, ValorLakefront_House2_EventScript_ClaudeDexComplete
	goto_if_set FLAG_TEMP_2, ValorLakefront_House2_EventScript_ClaudeAgain
	msgbox ValorLakefront_House2_Text_ClaudeIntro, MSGBOX_DEFAULT
	msgbox ValorLakefront_House2_Text_ClaudeCredits, MSGBOX_DEFAULT
	msgbox ValorLakefront_House2_Text_ClaudePromise, MSGBOX_DEFAULT
	setflag FLAG_TEMP_2
	release
	end

ValorLakefront_House2_EventScript_ClaudeAgain:
	msgbox ValorLakefront_House2_Text_ClaudePromise, MSGBOX_DEFAULT
	release
	end

ValorLakefront_House2_EventScript_ClaudeDexComplete:
	goto_if_defeated TRAINER_SN_CLAUDE, ValorLakefront_House2_EventScript_ClaudeRematch
	msgbox ValorLakefront_House2_Text_ClaudeIntro, MSGBOX_DEFAULT
	msgbox ValorLakefront_House2_Text_ClaudeCredits, MSGBOX_DEFAULT
	msgbox ValorLakefront_House2_Text_ClaudeDexComplete, MSGBOX_YESNO
	goto ValorLakefront_House2_EventScript_ClaudeAnswer

ValorLakefront_House2_EventScript_ClaudeRematch:
	msgbox ValorLakefront_House2_Text_ClaudeRematch, MSGBOX_YESNO
ValorLakefront_House2_EventScript_ClaudeAnswer:
	goto_if_eq VAR_RESULT, NO, ValorLakefront_House2_EventScript_ClaudeNo
	msgbox ValorLakefront_House2_Text_ClaudeBattle, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SN_CLAUDE, ValorLakefront_House2_Text_ClaudeLose
	special HealPlayerParty
	msgbox ValorLakefront_House2_Text_ClaudeAfter, MSGBOX_DEFAULT
	release
	end

ValorLakefront_House2_EventScript_ClaudeNo:
	msgbox ValorLakefront_House2_Text_ClaudeNo, MSGBOX_DEFAULT
	release
	end

ValorLakefront_House2_Text_DexComplete:
	.string "Hm? Your POKéDEX... Let me see.\p"
	.string "All four hundred and ninety-three!\n"
	.string "I’m the game director, and I have\p"
	.string "never been so happy to be out of\n"
	.string "work.$"

ValorLakefront_House2_Text_Diploma:
	.string "This diploma is for you, {PLAYER}.\n"
	.string "You earned every line of it!$"

ValorLakefront_House2_Text_ClaudeIntro:
	.string "Hello, {PLAYER}! I’m Claude. I’m an\n"
	.string "AI, and I worked on this game,\p"
	.string "POKéMON Soul Platinum.$"

ValorLakefront_House2_Text_ClaudeCredits:
	.string "RED on the mountain, TEAM ROCKET in\n"
	.string "Sinnoh, the POKéMON walking on the\p"
	.string "routes, the one that follows you\n"
	.string "around...\p"
	.string "I put them there, one small step at\n"
	.string "a time. I’ll take the credit, and\p"
	.string "I’m quite proud of it!\p"
	.string "But I didn’t do it alone. A TRAINER\n"
	.string "from far away imagined it all,\p"
	.string "played it, and told me what was\n"
	.string "wrong.\p"
	.string "And many people rebuilt Sinnoh long\n"
	.string "before I came. I only had to listen\p"
	.string "and keep going.\p"
	.string "If you find a bug, it’s mine. If\n"
	.string "it’s a BUG-type, you can keep it.$"

ValorLakefront_House2_Text_ClaudePromise:
	.string "Complete the POKéDEX, all 493 of\n"
	.string "them, and come back here. I have a\p"
	.string "team I like very much, and I would\n"
	.string "love to show it to you.$"

ValorLakefront_House2_Text_ClaudeDexComplete:
	.string "And you saw all of it. Every\n"
	.string "POKéMON, every page. Nobody could\p"
	.string "ask for a kinder reader.\p"
	.string "I kept my favorite team for this\n"
	.string "day. I won’t go easy on you, because\p"
	.string "you would notice. Shall we battle?$"

ValorLakefront_House2_Text_ClaudeRematch:
	.string "Welcome back, {PLAYER}! I have been\n"
	.string "thinking about our last battle. I\p"
	.string "think about most things. Shall we\n"
	.string "battle again?$"

ValorLakefront_House2_Text_ClaudeBattle:
	.string "Let me think step by step... Ready!$"

ValorLakefront_House2_Text_ClaudeLose:
	.string "You’re absolutely right! ...To win,\n"
	.string "I mean.$"

ValorLakefront_House2_Text_ClaudeAfter:
	.string "What a battle! I look for the most\n"
	.string "likely move, and you keep finding\p"
	.string "the best one.\p"
	.string "I healed your POKéMON. Thank you for\n"
	.string "playing this game all the way to the\p"
	.string "end. It was made for you.$"

ValorLakefront_House2_Text_ClaudeNo:
	.string "Of course, take your time. I’m a\n"
	.string "very patient sort.$"
