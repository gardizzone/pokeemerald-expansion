LostTower_5F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, LostTower_5F_OnTransitionSN
	.byte 0

LostTower_5F_OnTransitionSN:
	call LostTower_5F_EventScript_BeastsVis
	goto_if_unset FLAG_BADGE03_GET, LostTower_5F_OnTransitionSN_End
	setflag FLAG_SN_USED_DEFOG_IN_ROUTE_209_LOST_TOWER_5F
LostTower_5F_OnTransitionSN_End:
	end

LostTower_5F_Text_PtNpc1_0:
	.string "Oh! The fog is gone and, with it, all\n"
	.string "doubt in my heart!\p"
	.string "This is my thanks. Don’t be shy! Take\n"
	.string "it!$"

LostTower_5F_Text_PtNpc1_1:
	.string "I can’t see! This fog obscures\n"
	.string "everything!\p"
	.string "I wish this fog could be blown away like\n"
	.string "the doubt in my heart!$"

LostTower_5F_Text_PtNpc1_2:
	.string "That Fantina... It’s hard to tell what\n"
	.string "she’s thinking.\p"
	.string "But she has a compassionate heart. You\n"
	.string "know, she’s a regular visitor.$"

LostTower_5F_EventScript_PtNpc1::
	lock
	faceplayer
	goto_if_unset FLAG_SN_USED_DEFOG_IN_ROUTE_209_LOST_TOWER_5F, LostTower_5F_EventScript_PtNpc1_ThisFogObscuresEverything
	goto_if_set FLAG_RECEIVED_SN_ROUTE_209_LOST_TOWER_5F_SPELL_TAG, LostTower_5F_EventScript_PtNpc1_FantinaIsARegularVisitor
	msgbox LostTower_5F_Text_PtNpc1_0, MSGBOX_DEFAULT
	giveitem ITEM_SPELL_TAG, 1
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_SN_ROUTE_209_LOST_TOWER_5F_SPELL_TAG
	goto LostTower_5F_EventScript_PtNpc1_FantinaIsARegularVisitor
	release
	end

LostTower_5F_EventScript_PtNpc1_ThisFogObscuresEverything:
	msgbox LostTower_5F_Text_PtNpc1_1, MSGBOX_DEFAULT
	release
	end

LostTower_5F_EventScript_PtNpc1_FantinaIsARegularVisitor:
	msgbox LostTower_5F_Text_PtNpc1_2, MSGBOX_DEFAULT
	release
	end

LostTower_5F_EventScript_PtNpc1_BagIsFull:
	goto Common_EventScript_ShowBagIsFull
	release
	end

LostTower_5F_Text_PtNpc2_0:
	.string "Let me make your journey out of this\n"
	.string "place less frightening. Take this.$"

LostTower_5F_Text_PtNpc2_1:
	.string "I can’t see! This fog obscures\n"
	.string "everything!\p"
	.string "I wish this fog could be blown away like\n"
	.string "the doubt in my heart!$"

LostTower_5F_Text_PtNpc2_2:
	.string "The Lost Tower is where the spirits of\n"
	.string "departed POKéMON are put to rest.\p"
	.string "Those that enjoyed long lives... Those\n"
	.string "whose times were short...\p"
	.string "All the departed POKéMON shall find\n"
	.string "solace here...$"

LostTower_5F_EventScript_PtNpc2::
	lock
	faceplayer
	goto_if_unset FLAG_SN_USED_DEFOG_IN_ROUTE_209_LOST_TOWER_5F, LostTower_5F_EventScript_PtNpc2_ThisFogObscuresEverything2
	goto_if_set FLAG_RECEIVED_SN_ROUTE_209_LOST_TOWER_5F_CLEANSE_TAG, LostTower_5F_EventScript_PtNpc2_PokemonFindSolaceHere
	msgbox LostTower_5F_Text_PtNpc2_0, MSGBOX_DEFAULT
	giveitem ITEM_CLEANSE_TAG, 1
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_SN_ROUTE_209_LOST_TOWER_5F_CLEANSE_TAG
	goto LostTower_5F_EventScript_PtNpc2_PokemonFindSolaceHere
	release
	end

LostTower_5F_EventScript_PtNpc2_ThisFogObscuresEverything2:
	msgbox LostTower_5F_Text_PtNpc2_1, MSGBOX_DEFAULT
	release
	end

LostTower_5F_EventScript_PtNpc2_PokemonFindSolaceHere:
	msgbox LostTower_5F_Text_PtNpc2_2, MSGBOX_DEFAULT
	release
	end

LostTower_5F_EventScript_PtNpc2_BagIsFull:
	goto Common_EventScript_ShowBagIsFull
	release
	end

@ Kanto scene: Proton

LostTower_5F_EventScript_KProton::
	lockall
	playmoncry SPECIES_GASTLY, CRY_MODE_NORMAL
	msgbox LostTower_5F_Text_KProton1, MSGBOX_DEFAULT
	closemessage
	waitmoncry
	playbgm MUS_RG_ENCOUNTER_ROCKET, FALSE
	applymovement LOCALID_KANTO_TOWER_PROTON, Common_Movement_ExclamationMark
	waitmovement 0
	sn_walktoplayer LOCALID_KANTO_TOWER_PROTON, SN_SPEED_NORMAL, 0, 0
	waitmovement 0
	sn_playerface LOCALID_KANTO_TOWER_PROTON
	waitmovement 0
	msgbox LostTower_5F_Text_KProton2, MSGBOX_DEFAULT
	msgbox LostTower_5F_Text_KProton3, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_KANTO_PROTON_1, LostTower_5F_Text_KProton4
	msgbox LostTower_5F_Text_KProton5, MSGBOX_DEFAULT
	msgbox LostTower_5F_Text_KProton6, MSGBOX_DEFAULT
	setvar VAR_SN_K_TOWER, 1
	closemessage
	sn_walkto LOCALID_KANTO_TOWER_PROTON, 5, 8, SN_SPEED_FAST, 0, 0, 0
	waitmovement LOCALID_KANTO_TOWER_PROTON
	removeobject LOCALID_KANTO_TOWER_PROTON
	playmoncry SPECIES_GASTLY, CRY_MODE_NORMAL
	msgbox LostTower_5F_Text_KProton7, MSGBOX_DEFAULT
	closemessage
	waitmoncry
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_KANTO_TOWER_GASTLY
	setflag FLAG_SN_HIDE_K_TOWER
	fadescreenswapbuffers FADE_FROM_BLACK
	releaseall
	end

LostTower_5F_Text_KProton1:
	.string "Proton: Come on, come on, into the sack.\n"
	.string "Nobody will miss a ghost.$"

LostTower_5F_Text_KProton2:
	.string "Proton: You! The brat from the\n"
	.string "windworks! Can’t a man rob a graveyard\p"
	.string "in peace?$"

LostTower_5F_Text_KProton3:
	.string "People lay their POKéMON to rest here,\n"
	.string "yes, yes, how sad. But where there are\p"
	.string "graves, there are Ghost POKéMON, and\n"
	.string "those are worth a fortune to us.$"

LostTower_5F_Text_KProton4:
	.string "I’m supposed to be the scary one!$"

LostTower_5F_Text_KProton5:
	.string "Proton: Tch! It’s cold up here anyway.$"

LostTower_5F_Text_KProton6:
	.string "Enjoy your victories while you can.\n"
	.string "Archer is in charge now, and he doesn’t\p"
	.string "waste time on kids. He’s looking for a\n"
	.string "hole in the world. Think about that\p"
	.string "when you go to bed!$"

LostTower_5F_Text_KProton7:
	.string "The Gastly circles around you happily\n"
	.string "and fades into the wall.$"
@ End of scene: Proton

@ Kanto scene: Beasts

LostTower_5F_EventScript_BeastsVis::
	setflag FLAG_TEMP_1C
	goto_if_unset FLAG_SYS_NATIONAL_DEX, LostTower_5F_EventScript_KBeasts_VisEnd
	goto_if_set FLAG_SN_BEASTS_AWAY, LostTower_5F_EventScript_KBeasts_VisEnd
	setvar VAR_TEMP_E, 2

LostTower_5F_EventScript_KBeasts_VisEnd::
	return

LostTower_5F_EventScript_KBeasts::
	lockall
	setvar VAR_TEMP_E, 0
	setflag FLAG_SN_BEASTS_AWAY
	playse SE_THUNDERSTORM
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 1
	setvar VAR_0x8006, 8
	setvar VAR_0x8007, 5
	special ShakeCamera
	waitstate
	clearflag FLAG_TEMP_1C
	addobject LOCALID_SN_BEAST_RAIKOU
	addobject LOCALID_SN_BEAST_ENTEI
	addobject LOCALID_SN_BEAST_SUICUNE
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_FaceDown
	waitmovement 0
	playmoncry SPECIES_RAIKOU, CRY_MODE_ENCOUNTER
	waitmoncry
	playmoncry SPECIES_ENTEI, CRY_MODE_ENCOUNTER
	waitmoncry
	playmoncry SPECIES_SUICUNE, CRY_MODE_ENCOUNTER
	waitmoncry
	msgbox LostTower_5F_Text_KBeasts1, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SN_BEAST_RAIKOU, LostTower_5F_Movement_BeastRun
	applymovement LOCALID_SN_BEAST_ENTEI, LostTower_5F_Movement_BeastRun
	applymovement LOCALID_SN_BEAST_SUICUNE, LostTower_5F_Movement_BeastRun
	playse SE_M_BATON_PASS
	waitmovement 0
	removeobject LOCALID_SN_BEAST_RAIKOU
	removeobject LOCALID_SN_BEAST_ENTEI
	removeobject LOCALID_SN_BEAST_SUICUNE
	setflag FLAG_TEMP_1C
	special SinnohReleaseBeasts
	msgbox LostTower_5F_Text_KBeasts2, MSGBOX_DEFAULT
	releaseall
	closemessage
	end

LostTower_5F_Movement_BeastRun::
	jump_2_right
	walk_faster_right
	walk_faster_right
	set_invisible
	step_end

LostTower_5F_Text_KBeasts1:
	.string "Three great beasts stand between the\n"
	.string "graves. They came to pay their\p"
	.string "respects, too.\p"
	.string "One after the other, they look at you.$"

LostTower_5F_Text_KBeasts2:
	.string "RAIKOU, ENTEI and SUICUNE ran off to\n"
	.string "roam all over Sinnoh!$"
@ End of scene: Beasts
