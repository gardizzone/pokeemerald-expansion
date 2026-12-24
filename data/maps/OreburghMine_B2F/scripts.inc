OreburghMine_B2F_MapScripts::
	.byte 0

OreburghMine_B2F_EventScript_Roark::
	lock
	faceplayer
	msgbox OreburghMine_B2F_Text_Roark, MSGBOX_DEFAULT
	closemessage
	playse SE_M_ROCK_THROW
	waitse
	msgbox OreburghMine_B2F_Text_SNRoark2, MSGBOX_DEFAULT
	closemessage
	sn_walkto LOCALID_MINE_ROARK, 27, 24, SN_SPEED_NORMAL, 0, 0, 0
	waitmovement LOCALID_MINE_ROARK
	removeobject LOCALID_MINE_ROARK
	setflag FLAG_HIDE_MINE_ROARK
	clearflag FLAG_HIDE_GYM_ROARK
	setvar VAR_SINNOH_STORY, 18
	release
	end

OreburghMine_B2F_Text_Roark:
	.string "ROARK: OK, stand back and watch this.\p"
	.string "Using the hidden move Rock Smash, a\n"
	.string "boulder blocking your way...$"
OreburghMine_B2F_Text_SNRoark2:
	.string "ROARK: Fallen boulders need to be\n"
	.string "smashed so they’re out of the way.\p"
	.string "If you could get the Badge from the\n"
	.string "Gym in town, you’d be able\p"
	.string "to do this too.\p"
	.string "Of course, you’d have to beat the Gym\n"
	.string "Leader first. That’d be me!$"

OreburghMine_B2F_EventScript_Mason::
	trainerbattle_single TRAINER_MARY, OreburghMine_B2F_Text_MasonIntro, OreburghMine_B2F_Text_MasonDefeat
	msgbox OreburghMine_B2F_Text_MasonPost, MSGBOX_AUTOCLOSE
	end

OreburghMine_B2F_Text_MasonIntro:
	.string "I'm gonna let you in on a secret... I\n"
	.string "snuck my POKéMON to work!$"

OreburghMine_B2F_Text_MasonDefeat:
	.string "Well, now aren't you something!$"

OreburghMine_B2F_Text_MasonPost:
	.string "OK, OK, time for work! I'll work up a\n"
	.string "thirst with my POKéMON!$"

OreburghMine_B2F_EventScript_Colin::
	trainerbattle_single TRAINER_ALIX, OreburghMine_B2F_Text_ColinIntro, OreburghMine_B2F_Text_ColinDefeat
	msgbox OreburghMine_B2F_Text_ColinPost, MSGBOX_AUTOCLOSE
	end

OreburghMine_B2F_Text_ColinIntro:
	.string "Fine, all righty then. Just a quick\n"
	.string "battle on my break!$"

OreburghMine_B2F_Text_ColinDefeat:
	.string "Wahaha! Mercy, I cry mercy!$"

OreburghMine_B2F_Text_ColinPost:
	.string "I'd better get on back to work...\p"
	.string "You know, I'd rather be traveling\n"
	.string "around with POKéMON the way you do.$"

OreburghMine_B2F_EventScript_Worker::
	msgbox OreburghMine_B2F_Text_Worker, MSGBOX_NPC
	end

OreburghMine_B2F_Text_Worker:
	.string "ROARK is always the first to start\n"
	.string "digging and the last to leave.\l"
	.string "He's a great boss!$"


OreburghMine_B2F_EventScript_Machop1::
	msgbox OreburghMine_B2F_Text_Machop1, MSGBOX_NPC
	end

OreburghMine_B2F_Text_Machop1:
	.string "MACHOP: Machop! Machoo!$"


OreburghMine_B2F_EventScript_Machop2::
	msgbox OreburghMine_B2F_Text_Machop2, MSGBOX_NPC
	end

OreburghMine_B2F_Text_Machop2:
	.string "MACHOP: Maaachop!$"


OreburghMine_B2F_EventScript_Machop3::
	msgbox OreburghMine_B2F_Text_Machop3, MSGBOX_NPC
	end

OreburghMine_B2F_Text_Machop3:
	.string "MACHOP: Mach! Machop!$"

OreburghMine_B2F_EventScript_PtNpc1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_MACHOP, CRY_MODE_NORMAL
	msgbox OreburghMine_B2F_Text_PtNpc1, MSGBOX_DEFAULT
	waitmoncry
	release
	end

OreburghMine_B2F_Text_PtNpc1:
	.string "MACHOP: Maaacho!$"

@ Kanto scene: Rocket

OreburghMine_B2F_EventScript_KRocket::
	lockall
	msgbox OreburghMine_B2F_Text_KRocket1, MSGBOX_DEFAULT
	msgbox OreburghMine_B2F_Text_KRocket2, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_KANTO_MINE_1, Common_Movement_ExclamationMark
	waitmovement 0
	sn_walktoplayer LOCALID_KANTO_MINE_1, SN_SPEED_FAST, 0, 0
	waitmovement 0
	sn_playerface LOCALID_KANTO_MINE_1
	waitmovement 0
	msgbox OreburghMine_B2F_Text_KRocket3, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_KANTO_GRUNT_MINE_1, OreburghMine_B2F_Text_KRocket4
	msgbox OreburghMine_B2F_Text_KRocket5, MSGBOX_DEFAULT
	closemessage
	sn_walktoplayer LOCALID_KANTO_MINE_2, SN_SPEED_FAST, 0, 0
	waitmovement 0
	sn_playerface LOCALID_KANTO_MINE_2
	waitmovement 0
	trainerbattle_no_intro TRAINER_KANTO_GRUNT_MINE_2, OreburghMine_B2F_Text_KRocket6
	msgbox OreburghMine_B2F_Text_KRocket7, MSGBOX_DEFAULT
	msgbox OreburghMine_B2F_Text_KRocket8, MSGBOX_DEFAULT
	setvar VAR_SN_K_MINE, 1
	closemessage
	sn_walkto LOCALID_KANTO_MINE_1, 26, 13, SN_SPEED_FAST, 0, 0, 0
	sn_walkto LOCALID_KANTO_MINE_2, 27, 13, SN_SPEED_FAST, 0, 0, 0
	waitmovement LOCALID_KANTO_MINE_2
	removeobject LOCALID_KANTO_MINE_2
	removeobject LOCALID_KANTO_MINE_1
	setflag FLAG_SN_HIDE_K_MINE_GRUNTS
	msgbox OreburghMine_B2F_Text_KRocket9, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_GREAT_BALL, 3
	closemessage
	releaseall
	end

OreburghMine_B2F_Text_KRocket1:
	.string "Grunt: Hurry up with those sacks! Coal,\n"
	.string "iron, evolution stones... The boss of\p"
	.string "this mine won’t miss a few.$"

OreburghMine_B2F_Text_KRocket2:
	.string "Grunt: Shh! Somebody’s here!$"

OreburghMine_B2F_Text_KRocket3:
	.string "Grunt: A kid? Listen, you didn’t see\n"
	.string "anything. We’re just miners! With, uh, a\p"
	.string "big red R on our shirts.\p"
	.string "...You’re not buying it? Fine! Then you\n"
	.string "get to be the first in Sinnoh to lose to\p"
	.string "Team Rocket!$"

OreburghMine_B2F_Text_KRocket4:
	.string "This never happened back in Kanto...$"

OreburghMine_B2F_Text_KRocket5:
	.string "Grunt: Out of my way, amateur! I’ll show\n"
	.string "this kid how it’s done.$"

OreburghMine_B2F_Text_KRocket6:
	.string "All that digging wore out my POKéMON!$"

OreburghMine_B2F_Text_KRocket7:
	.string "Grunt: Forget it! We’ve got enough. Our\n"
	.string "friends with the funny haircuts pay\p"
	.string "for every sack.$"

OreburghMine_B2F_Text_KRocket8:
	.string "Grunt: Don’t tell the kid about them,\n"
	.string "you fool! Run!$"

OreburghMine_B2F_Text_KRocket9:
	.string "They dropped something while running\n"
	.string "away!$"
@ End of scene: Rocket
