GreatMarsh_MapScripts::
	.byte 0

GreatMarsh_Text_PtNpc1_0:
	.string "Go upstairs in the Observatory before\n"
	.string "you start your Safari Game.\p"
	.string "Check the marsh with the binoculars to\n"
	.string "see where the POKéMON you want\p"
	.string "happen to be. That’s how you win!$"

GreatMarsh_EventScript_PtNpc1::
	lock
	faceplayer
	msgbox GreatMarsh_Text_PtNpc1_0, MSGBOX_DEFAULT
	release
	end

GreatMarsh_Text_PtNpc2_0:
	.string "The POKéMON you see here are\n"
	.string "different from day to day. Don’t you\l"
	.string "think so?$"

GreatMarsh_EventScript_PtNpc2::
	lock
	faceplayer
	msgbox GreatMarsh_Text_PtNpc2_0, MSGBOX_DEFAULT
	release
	end

GreatMarsh_Text_PtNpc3_0:
	.string "Throwing food at POKéMON makes them\n"
	.string "more likely to bolt.\p"
	.string "But when they’re eating, it makes them\n"
	.string "easier to catch.\p"
	.string "If you throw mud at them, they get\n"
	.string "harder to catch...\p"
	.string "But they also get less likely to bolt\n"
	.string "out of anger.\p"
	.string "Urgh, what to do...?$"

GreatMarsh_EventScript_PtNpc3::
	lock
	faceplayer
	msgbox GreatMarsh_Text_PtNpc3_0, MSGBOX_DEFAULT
	release
	end

GreatMarsh_Text_PtNpc4_0:
	.string "When you’re walking on boggy parts,\n"
	.string "sometimes you get sucked down.\p"
	.string "POKéMON may appear while you’re\n"
	.string "struggling to get out, too.$"

GreatMarsh_EventScript_PtNpc4::
	lock
	faceplayer
	msgbox GreatMarsh_Text_PtNpc4_0, MSGBOX_DEFAULT
	release
	end

GreatMarsh_Text_PtNpc5_0:
	.string "Quick, quick, out in the sticks. To and\n"
	.string "fro we go, we’re quick~?\p"
	.string "If you’re thinking about going deep\n"
	.string "into the marsh, I recommend you take\p"
	.string "the Great Marsh Quick Trams.$"

GreatMarsh_EventScript_PtNpc5::
	lock
	faceplayer
	msgbox GreatMarsh_Text_PtNpc5_0, MSGBOX_DEFAULT
	release
	end

GreatMarsh_Text_PtNpc6:
	.string "Do those Shards turn into something\n"
	.string "good if you collect them?\p"
	.string "I’ll try finding more tomorrow.$"

GreatMarsh_EventScript_PtNpc6::
	msgbox GreatMarsh_Text_PtNpc6, MSGBOX_NPC
	end

@ Kanto scene: Rocket

GreatMarsh_EventScript_KRocket::
	lockall
	msgbox GreatMarsh_Text_KRocket1, MSGBOX_DEFAULT
	msgbox GreatMarsh_Text_KRocket2, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_CROAGUNK, CRY_MODE_NORMAL
	waitmoncry
	applymovement LOCALID_KANTO_MARSH_1, Common_Movement_ExclamationMark
	waitmovement 0
	sn_walktoplayer LOCALID_KANTO_MARSH_1, SN_SPEED_FAST, 0, 0
	waitmovement 0
	sn_playerface LOCALID_KANTO_MARSH_1
	waitmovement 0
	msgbox GreatMarsh_Text_KRocket3, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_KANTO_GRUNT_MARSH_1, GreatMarsh_Text_KRocket4
	sn_walktoplayer LOCALID_KANTO_MARSH_2, SN_SPEED_NORMAL, 0, 0
	waitmovement 0
	sn_playerface LOCALID_KANTO_MARSH_2
	waitmovement 0
	msgbox GreatMarsh_Text_KRocket5, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_KANTO_GRUNT_MARSH_2, GreatMarsh_Text_KRocket6
	msgbox GreatMarsh_Text_KRocket7, MSGBOX_DEFAULT
	setvar VAR_SN_K_MARSH, 1
	closemessage
	sn_walkto LOCALID_KANTO_MARSH_2, 38, 85, SN_SPEED_FASTER, 0, 0, 0
	waitmovement LOCALID_KANTO_MARSH_2
	removeobject LOCALID_KANTO_MARSH_2
	sn_walkto LOCALID_KANTO_MARSH_1, 38, 85, SN_SPEED_FASTER, 0, 0, 0
	waitmovement LOCALID_KANTO_MARSH_1
	removeobject LOCALID_KANTO_MARSH_1
	playmoncry SPECIES_CROAGUNK, CRY_MODE_NORMAL
	msgbox GreatMarsh_Text_KRocket8, MSGBOX_DEFAULT
	closemessage
	waitmoncry
	sn_walkto LOCALID_KANTO_MARSH_MON, 30, 82, SN_SPEED_FAST, 0, 0, 0
	waitmovement LOCALID_KANTO_MARSH_MON
	removeobject LOCALID_KANTO_MARSH_MON
	setflag FLAG_SN_HIDE_K_MARSH
	releaseall
	end

GreatMarsh_Text_KRocket1:
	.string "Grunt: Forget the Safari Balls. Nets!\n"
	.string "Nets are free, and there’s no limit of\p"
	.string "thirty.$"

GreatMarsh_Text_KRocket2:
	.string "Grunt: This one keeps poking me! Ow!$"

GreatMarsh_Text_KRocket3:
	.string "Grunt: A customer! Did you pay your\n"
	.string "five hundred at the gate? Ha! We\p"
	.string "didn’t!$"

GreatMarsh_Text_KRocket4:
	.string "I sank... in every way.$"

GreatMarsh_Text_KRocket5:
	.string "Grunt: Get your boots out of the mud,\n"
	.string "I’ve got this one!$"

GreatMarsh_Text_KRocket6:
	.string "My boots! They’re stuck!$"

GreatMarsh_Text_KRocket7:
	.string "Grunt: This job stinks! And so do we! We\n"
	.string "should have stayed with the crew at\p"
	.string "the Game Corner.$"

GreatMarsh_Text_KRocket8:
	.string "The Croagunk puffs out its cheeks at\n"
	.string "the poachers and hops into the reeds.$"
@ End of scene: Rocket
