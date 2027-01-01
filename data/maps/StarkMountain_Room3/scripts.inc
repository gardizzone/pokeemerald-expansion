StarkMountain_Room3_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, StarkMountain_Room3_OnFrameSN
	map_script MAP_SCRIPT_ON_TRANSITION, StarkMountain_Room3_OnTransitionSN
	.byte 0

StarkMountain_Room3_OnTransitionSN:
	call StarkMountain_Room3_EventScript_SNVis_OLD_SEA_MAP
	call StarkMountain_Room3_EventScript_SNVis_STARK_R3
	call StarkMountain_Room3_EventScript_SNVis_STARK_R3_HIDDEN
	call StarkMountain_Room3_EventScript_SNVis_HEATRAN
	end

StarkMountain_Room3_EventScript_SNVis_HEATRAN:
	setflag FLAG_SN_HIDE_HEATRAN
	goto_if_unset FLAG_SYS_GAME_CLEAR, StarkMountain_Room3_EventScript_SNVis_HEATRAN_End
	goto_if_unset FLAG_SN_STARK_FAREWELL, StarkMountain_Room3_EventScript_SNVis_HEATRAN_End
	goto_if_set FLAG_SN_DONE_HEATRAN, StarkMountain_Room3_EventScript_SNVis_HEATRAN_End
	clearflag FLAG_SN_HIDE_HEATRAN
StarkMountain_Room3_EventScript_SNVis_HEATRAN_End:
	return

StarkMountain_Room3_EventScript_SNHEATRAN::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_HEATRAN, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	setwildbattle SPECIES_HEATRAN, 50
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, StarkMountain_Room3_EventScript_SNHEATRAN_Ran
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, StarkMountain_Room3_EventScript_SNHEATRAN_Ran
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, StarkMountain_Room3_EventScript_SNHEATRAN_Beaten
	setflag FLAG_SN_DONE_HEATRAN
	setflag FLAG_SN_BATTLED_STARK_MOUNTAIN_ROOM_3_HEATRAN
	setflag FLAG_SN_HIDE_HEATRAN
	goto Common_EventScript_RemoveStaticPokemon
	end

StarkMountain_Room3_EventScript_SNHEATRAN_Beaten:
	@ it comes back, as in Platinum
	setflag FLAG_SN_BATTLED_STARK_MOUNTAIN_ROOM_3_HEATRAN
	setflag FLAG_SN_HIDE_HEATRAN
	goto Common_EventScript_RemoveStaticPokemon
	end

StarkMountain_Room3_EventScript_SNHEATRAN_Ran:
	setvar VAR_0x8004, SPECIES_HEATRAN
	goto Common_EventScript_LegendaryFlewAway
	end

StarkMountain_Room3_EventScript_SNVis_STARK_R3:
	setflag FLAG_SN_HIDE_STARK_R3
	goto_if_unset FLAG_SYS_GAME_CLEAR, StarkMountain_Room3_EventScript_SNVis_STARK_R3_End
	goto_if_unset FLAG_SN_STARK_R1_DONE, StarkMountain_Room3_EventScript_SNVis_STARK_R3_End
	goto_if_set FLAG_SN_STARK_R3_DONE, StarkMountain_Room3_EventScript_SNVis_STARK_R3_End
	clearflag FLAG_SN_HIDE_STARK_R3
StarkMountain_Room3_EventScript_SNVis_STARK_R3_End:
	return

StarkMountain_Room3_EventScript_SNVis_STARK_R3_HIDDEN:
	setflag FLAG_SN_HIDE_STARK_R3_HIDDEN
	goto StarkMountain_Room3_EventScript_SNVis_STARK_R3_HIDDEN_End
	clearflag FLAG_SN_HIDE_STARK_R3_HIDDEN
StarkMountain_Room3_EventScript_SNVis_STARK_R3_HIDDEN_End:
	return

StarkMountain_Room3_EventScript_SNCharon::
	setvar VAR_TEMP_E, 1
	goto_if_set FLAG_SN_HIDE_STARK_R3, StarkMountain_Room3_EventScript_SNCharon_End
	lockall
	goto_if_ge VAR_SN_K_STARK, 1, StarkMountain_Room3_EventScript_SNCharon_Rockets
	msgbox StarkMountain_Room3_EventScript_SNCharon_T1, MSGBOX_DEFAULT
	closemessage
	checkfollowernpc
	goto_if_eq VAR_RESULT, FALSE, StarkMountain_Room3_EventScript_SNCharon_NoBuck
	msgbox StarkMountain_Room3_EventScript_SNCharon_T2, MSGBOX_DEFAULT
	closemessage
StarkMountain_Room3_EventScript_SNCharon_NoBuck:
	applymovement LOCALID_SN_STARK_R3_CHARON, Common_Movement_FaceDown
	applymovement LOCALID_SN_STARK_R3_GRUNT1, Common_Movement_FaceDown
	applymovement LOCALID_SN_STARK_R3_GRUNT2, Common_Movement_FaceDown
	waitmovement 0
	msgbox StarkMountain_Room3_EventScript_SNCharon_T3, MSGBOX_DEFAULT
StarkMountain_Room3_EventScript_SNCharon_Rockets:
	closemessage
	call StarkMountain_Room3_EventScript_KRockets
	msgbox StarkMountain_Room3_EventScript_SNCharon_T4, MSGBOX_DEFAULT
	playmoncry SPECIES_CROAGUNK, CRY_MODE_NORMAL
	waitmoncry
	closemessage
	clearflag FLAG_SN_HIDE_STARK_R3_HIDDEN
	addobject LOCALID_SN_STARK_CROAGUNK
	applymovement LOCALID_SN_STARK_CROAGUNK, StarkMountain_Room3_EventScript_SNCharon_CroagunkGrab
	waitmovement 0
	playse SE_M_STRENGTH
	removeobject LOCALID_SN_STARK_MAGMA_STONE
	waitse
	applymovement LOCALID_SN_STARK_R3_CHARON, Common_Movement_FaceUp
	waitmovement 0
	msgbox StarkMountain_Room3_EventScript_SNCharon_T5, MSGBOX_DEFAULT
	closemessage
	delay 15
	msgbox StarkMountain_Room3_EventScript_SNCharon_T6, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SN_STARK_CROAGUNK, StarkMountain_Room3_EventScript_SNCharon_CroagunkBack
	waitmovement 0
	removeobject LOCALID_SN_STARK_CROAGUNK
	playse SE_M_ROCK_THROW
	removeobject LOCALID_SN_STARK_ROCK_LOOKER
	addobject LOCALID_SN_STARK_R3_LOOKER
	waitse
	applymovement LOCALID_SN_STARK_R3_CHARON, Common_Movement_FaceRight
	waitmovement 0
	msgbox StarkMountain_Room3_EventScript_SNCharon_T7, MSGBOX_DEFAULT
	closemessage
	msgbox StarkMountain_Room3_EventScript_SNCharon_T8, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SN_STARK_R3_GRUNT1, Common_Movement_ExclamationMark
	applymovement LOCALID_SN_STARK_R3_GRUNT2, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox StarkMountain_Room3_EventScript_SNCharon_T9, MSGBOX_DEFAULT
	msgbox StarkMountain_Room3_EventScript_SNCharon_T10, MSGBOX_DEFAULT
	closemessage
	delay 15
	msgbox StarkMountain_Room3_EventScript_SNCharon_T11, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SN_STARK_R3_GRUNT1, StarkMountain_Room3_EventScript_SNCharon_GruntRun1
	applymovement LOCALID_SN_STARK_R3_GRUNT2, StarkMountain_Room3_EventScript_SNCharon_GruntRun2
	waitmovement 0
	removeobject LOCALID_SN_STARK_R3_GRUNT1
	removeobject LOCALID_SN_STARK_R3_GRUNT2
	msgbox StarkMountain_Room3_EventScript_SNCharon_T12, MSGBOX_DEFAULT
	msgbox StarkMountain_Room3_EventScript_SNCharon_T13, MSGBOX_DEFAULT
	closemessage
	addobject LOCALID_SN_STARK_POLICE1
	addobject LOCALID_SN_STARK_POLICE2
	applymovement LOCALID_SN_STARK_POLICE1, StarkMountain_Room3_EventScript_SNCharon_PoliceUp
	applymovement LOCALID_SN_STARK_POLICE2, StarkMountain_Room3_EventScript_SNCharon_PoliceUp
	waitmovement 0
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_SN_STARK_R3_CHARON
	removeobject LOCALID_SN_STARK_POLICE1
	removeobject LOCALID_SN_STARK_POLICE2
	fadescreen FADE_FROM_BLACK
	msgbox StarkMountain_Room3_EventScript_SNCharon_T14, MSGBOX_DEFAULT
	applymovement LOCALID_SN_STARK_R3_LOOKER, Common_Movement_FacePlayer
	waitmovement 0
	msgbox StarkMountain_Room3_EventScript_SNCharon_T15, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_SN_HIDE_STARK_R3
	setflag FLAG_SN_HIDE_STARK_R3_HIDDEN
	setflag FLAG_SN_STARK_R3_DONE
	setvar VAR_SN_K_STARK, 2
	clearflag FLAG_SN_HIDE_K_LH_LANCE
	clearflag FLAG_SN_HIDE_K_FA_BLUE
	clearflag FLAG_SN_HIDE_K_SP_RED
	destroyfollowernpc
	warp MAP_STARK_MOUNTAIN, WARP_ID_NONE, 12, 8
	waitstate
StarkMountain_Room3_EventScript_SNCharon_End:
	end

StarkMountain_Room3_EventScript_SNCharon_CroagunkGrab:
	walk_fast_up
	step_end

StarkMountain_Room3_EventScript_SNCharon_CroagunkBack:
	walk_fast_down
	step_end

StarkMountain_Room3_EventScript_SNCharon_GruntRun1:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

StarkMountain_Room3_EventScript_SNCharon_GruntRun2:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

StarkMountain_Room3_EventScript_SNCharon_PoliceUp:
	walk_up
	walk_up
	step_end

StarkMountain_Room3_EventScript_SNCharon_T1:
	.string "Charon: ...Cyrus disappeared. Mars and\n"
	.string "Jupiter quit.\p"
	.string "Saturn said he would look after what\n"
	.string "remains of Team Galactic.\p"
	.string "But he won’t join me. So foolish of him!\p"
	.string "So very foolish of the rest of them!\n"
	.string "Throwing away Team Galactic!\p"
	.string "After all the effort we took as a team\n"
	.string "to make it grow...\p"
	.string "That power could have made us rich\n"
	.string "beyond imagination.\p"
	.string "But, enough of that. The Magma Stone\n"
	.string "will be mine.$"

StarkMountain_Room3_EventScript_SNCharon_T2:
	.string "Buck: Hey, you! Team Galactic! What’s\n"
	.string "going on here?!$"

StarkMountain_Room3_EventScript_SNCharon_T3:
	.string "Charon: Eh? What’s this, then? Chased\n"
	.string "me here, have you?\p"
	.string "I like seeing children try their best,\n"
	.string "but too bad for you--you’re too late.\p"
	.string "With this Magma Stone I will let awaken\n"
	.string "the legendary HEATRAN!\p"
	.string "I will control the volcano’s eruptions\n"
	.string "to extort money by the millions!\p"
	.string "Fear me! For I am Charon! The boss of\n"
	.string "the reborn Team Galactic!$"

StarkMountain_Room3_EventScript_SNCharon_T4:
	.string "Looker: Go, go, go!$"

StarkMountain_Room3_EventScript_SNCharon_T5:
	.string "Charon: No! The Magma Stone!\p"
	.string "What?! What is going on?!$"

StarkMountain_Room3_EventScript_SNCharon_T6:
	.string "Looker: Excellent work, CROAGUNK!$"

StarkMountain_Room3_EventScript_SNCharon_T7:
	.string "Looker: Pah!\p"
	.string "Disguising myself as a boulder for\n"
	.string "stakeout was not easy!$"

StarkMountain_Room3_EventScript_SNCharon_T8:
	.string "Now, old-timer, the International\n"
	.string "Police cordially requests your\l"
	.string "cooperation.\p"
	.string "I am sure you have much to tell us\n"
	.string "about the new Team Galactic.\p"
	.string "With Cyrus, Mars, and Jupiter gone, you\n"
	.string "are all that is left.$"

StarkMountain_Room3_EventScript_SNCharon_T9:
	.string "Grunt 1: Hey! It’s the International\n"
	.string "Police!$"

StarkMountain_Room3_EventScript_SNCharon_T10:
	.string "Grunt 2: Yeah! It’s the International\n"
	.string "Police all right!\p"
	.string "There’s only one thing to be done!$"

StarkMountain_Room3_EventScript_SNCharon_T11:
	.string "Grunt 1: Run away! Grunt 2: Run away!$"

StarkMountain_Room3_EventScript_SNCharon_T12:
	.string "Charon: Gah... What a mess...\p"
	.string "...Uh, International Police? What are\n"
	.string "you saying? I know nothing!\p"
	.string "A new Team Galactic? Extorting with\n"
	.string "HEATRAN?\p"
	.string "Merely the blathering of this harmless\n"
	.string "old man! All said in jest!\p"
	.string "Besides, among Team Galactic’s\n"
	.string "Commanders, I was the most junior...$"

StarkMountain_Room3_EventScript_SNCharon_T13:
	.string "Looker: You can tell us all about it. We\n"
	.string "have plenty of time.\p"
	.string "Oh, no, no. No resisting arrest. You\n"
	.string "can’t win three-on-one, no?\p"
	.string "OK, Officers, over here, if you will.$"

StarkMountain_Room3_EventScript_SNCharon_T14:
	.string "Looker: He is an old man. This heat\n"
	.string "cannot be good for him.\p"
	.string "Quickly, take him somewhere cool. Yes,\n"
	.string "the cooler will do!$"

StarkMountain_Room3_EventScript_SNCharon_T15:
	.string "Looker: {PLAYER}!\p"
	.string "And you, unfamiliar boy! I wish to say\n"
	.string "something.\p"
	.string "First, it is too hot! Let us exit this\n"
	.string "environment!$"

StarkMountain_Room3_OnFrameSN:
	map_script_2 VAR_TEMP_E, 0, StarkMountain_Room3_EventScript_SNCharon
	.2byte 0

@ Kanto scene: Rockets

StarkMountain_Room3_EventScript_KRockets::
	checkfollowernpc
	goto_if_eq VAR_RESULT, FALSE, StarkMountain_Room3_EventScript_KRocketsAlone
	msgbox StarkMountain_Room3_Text_KRockets1, MSGBOX_DEFAULT
	closemessage
	closemessage
	destroyfollowernpc

StarkMountain_Room3_EventScript_KRocketsAlone::
	goto_if_ge VAR_SN_K_STARK, 1, StarkMountain_Room3_EventScript_KRocketsAgain
	msgbox StarkMountain_Room3_Text_KRockets2, MSGBOX_DEFAULT
	closemessage
	addobject LOCALID_KANTO_ST_ARCHER
	addobject LOCALID_KANTO_ST_ARIANA
	sn_walkto LOCALID_KANTO_ST_ARCHER, 5, 12, SN_SPEED_NORMAL, 0, 0, 0
	sn_walkto LOCALID_KANTO_ST_ARIANA, 7, 12, SN_SPEED_NORMAL, 0, 0, 0
	waitmovement 0
	msgbox StarkMountain_Room3_Text_KRockets3, MSGBOX_DEFAULT
	msgbox StarkMountain_Room3_Text_KRockets4, MSGBOX_DEFAULT
	msgbox StarkMountain_Room3_Text_KRockets5, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_KANTO_ST_ARCHER, Common_Movement_FacePlayer
	waitmovement 0
	applymovement LOCALID_KANTO_ST_ARIANA, Common_Movement_FacePlayer
	waitmovement 0
	msgbox StarkMountain_Room3_Text_KRockets6, MSGBOX_DEFAULT
	msgbox StarkMountain_Room3_Text_KRockets7, MSGBOX_DEFAULT
	closemessage
	addobject LOCALID_KANTO_ST_BLUE
	sn_walktoplayer LOCALID_KANTO_ST_BLUE, SN_SPEED_FASTER, 0, 0
	waitmovement 0
	sn_playerface LOCALID_KANTO_ST_BLUE
	waitmovement 0
	msgbox StarkMountain_Room3_Text_KRockets8, MSGBOX_DEFAULT
	msgbox StarkMountain_Room3_Text_KRockets9, MSGBOX_DEFAULT
	msgbox StarkMountain_Room3_Text_KRockets10, MSGBOX_DEFAULT
	closemessage
	closemessage
	setfollowernpc LOCALID_KANTO_ST_BLUE, FNPC_ALL_LAND, 0, PARTNER_BLUE
	trainerbattle_two_trainers_sn TRAINER_KANTO_ARCHER_1, StarkMountain_Room3_Text_KRockets11, TRAINER_KANTO_ARIANA_3, StarkMountain_Room3_Text_KRockets12
	destroyfollowernpc
	setvar VAR_SN_K_STARK, 1
	setobjectxyperm LOCALID_KANTO_ST_BLUE, 5, 14
	addobject LOCALID_KANTO_ST_BLUE
	msgbox StarkMountain_Room3_Text_KRockets13, MSGBOX_DEFAULT
	closemessage
	goto StarkMountain_Room3_EventScript_KRocketsBoss

StarkMountain_Room3_EventScript_KRocketsAgain::
	setobjectxyperm LOCALID_KANTO_ST_ARCHER, 5, 12
	setobjectxyperm LOCALID_KANTO_ST_ARIANA, 7, 12
	addobject LOCALID_KANTO_ST_ARCHER
	addobject LOCALID_KANTO_ST_ARIANA
	addobject LOCALID_KANTO_ST_BLUE
	applymovement LOCALID_KANTO_ST_ARCHER, Common_Movement_FacePlayer
	waitmovement 0
	applymovement LOCALID_KANTO_ST_ARIANA, Common_Movement_FacePlayer
	waitmovement 0
	msgbox StarkMountain_Room3_Text_KRockets14, MSGBOX_DEFAULT

StarkMountain_Room3_EventScript_KRocketsBoss::
	msgbox StarkMountain_Room3_Text_KRockets15, MSGBOX_DEFAULT
	closemessage
	closemessage
	playbgm MUS_RG_ENCOUNTER_ROCKET, FALSE
	sn_walkto LOCALID_KANTO_ST_ARCHER, 4, 11, SN_SPEED_FAST, DIR_EAST, 0, 0
	sn_walkto LOCALID_KANTO_ST_ARIANA, 8, 11, SN_SPEED_FAST, DIR_WEST, 0, 0
	waitmovement 0
	addobject LOCALID_KANTO_ST_GIOVANNI
	sn_walkto LOCALID_KANTO_ST_GIOVANNI, 6, 12, SN_SPEED_NORMAL, DIR_SOUTH, 0, 0
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	msgbox StarkMountain_Room3_Text_KRockets16, MSGBOX_DEFAULT
	msgbox StarkMountain_Room3_Text_KRockets17, MSGBOX_DEFAULT
	msgbox StarkMountain_Room3_Text_KRockets18, MSGBOX_DEFAULT
	msgbox StarkMountain_Room3_Text_KRockets19, MSGBOX_DEFAULT
	msgbox StarkMountain_Room3_Text_KRockets20, MSGBOX_DEFAULT
	msgbox StarkMountain_Room3_Text_KRockets21, MSGBOX_DEFAULT
	closemessage
	special HealPlayerParty
	msgbox StarkMountain_Room3_Text_KRockets22, MSGBOX_DEFAULT
	msgbox StarkMountain_Room3_Text_KRockets23, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_KANTO_GIOVANNI_1, StarkMountain_Room3_Text_KRockets24
	msgbox StarkMountain_Room3_Text_KRockets25, MSGBOX_DEFAULT
	msgbox StarkMountain_Room3_Text_KRockets26, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_KANTO_ST_GIOVANNI, Common_Movement_FaceLeft
	waitmovement 0
	msgbox StarkMountain_Room3_Text_KRockets27, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_KANTO_ST_ARCHER, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox StarkMountain_Room3_Text_KRockets28, MSGBOX_DEFAULT
	msgbox StarkMountain_Room3_Text_KRockets29, MSGBOX_DEFAULT
	closemessage
	addobject LOCALID_KANTO_ST_LANCE
	sn_walkto LOCALID_KANTO_ST_LANCE, 7, 13, SN_SPEED_NORMAL, DIR_WEST, 0, 0
	waitmovement 0
	msgbox StarkMountain_Room3_Text_KRockets30, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_KANTO_ST_GIOVANNI, Common_Movement_FaceRight
	waitmovement 0
	msgbox StarkMountain_Room3_Text_KRockets31, MSGBOX_DEFAULT
	msgbox StarkMountain_Room3_Text_KRockets32, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_KANTO_ST_GIOVANNI
	removeobject LOCALID_KANTO_ST_ARCHER
	removeobject LOCALID_KANTO_ST_ARIANA
	playse SE_EXIT
	fadescreenswapbuffers FADE_FROM_BLACK
	savebgm MUS_DUMMY
	fadedefaultbgm
	msgbox StarkMountain_Room3_Text_KRockets33, MSGBOX_DEFAULT
	msgbox StarkMountain_Room3_Text_KRockets34, MSGBOX_DEFAULT
	msgbox StarkMountain_Room3_Text_KRockets35, MSGBOX_DEFAULT
	msgbox StarkMountain_Room3_Text_KRockets36, MSGBOX_DEFAULT
	msgbox StarkMountain_Room3_Text_KRockets37, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_KANTO_ST_LANCE
	removeobject LOCALID_KANTO_ST_BLUE
	fadescreenswapbuffers FADE_FROM_BLACK
	msgbox StarkMountain_Room3_Text_KRockets38, MSGBOX_DEFAULT
	closemessage
	closemessage
	return

StarkMountain_Room3_Text_KRockets1:
	.string "Buck: {PLAYER}, I hear footsteps behind\n"
	.string "us! A lot of them! I’ll hold the tunnel.\p"
	.string "You deal with this guy!$"

StarkMountain_Room3_Text_KRockets2:
	.string "Archer: Bravo, old man. A lovely speech.$"

StarkMountain_Room3_Text_KRockets3:
	.string "Archer: But there is only one boss on\n"
	.string "this mountain, and it was never you.$"

StarkMountain_Room3_Text_KRockets4:
	.string "Charon: What?! Team Rocket? We had a\n"
	.string "deal! My research, your men!$"

StarkMountain_Room3_Text_KRockets5:
	.string "Ariana: And we thank you for your\n"
	.string "research, dear. Wake Heatran, hold a\p"
	.string "whole region for ransom... It was a very\n"
	.string "good plan. That’s why we’re keeping it.$"

StarkMountain_Room3_Text_KRockets6:
	.string "Archer: And here is our little shadow.\n"
	.string "You have been in our way since the\p"
	.string "Oreburgh Mine. Today there are two of\n"
	.string "us, and you are alone.$"

StarkMountain_Room3_Text_KRockets7:
	.string "Blue: Alone? Can’t you people count?$"

StarkMountain_Room3_Text_KRockets8:
	.string "Blue: Man, it’s hot in here! I leave you\n"
	.string "by yourself for five minutes, and you\p"
	.string "find a volcano full of Rockets!$"

StarkMountain_Room3_Text_KRockets9:
	.string "Two against two. I’ll take the one with\n"
	.string "the fancy hair. You take... the other\p"
	.string "one with the fancy hair.$"

StarkMountain_Room3_Text_KRockets10:
	.string "Ariana: How cute. Archer, let’s burn\n"
	.string "them both!$"

StarkMountain_Room3_Text_KRockets11:
	.string "Archer: Impossible... again...$"

StarkMountain_Room3_Text_KRockets12:
	.string "Ariana: My makeup is melting!$"

StarkMountain_Room3_Text_KRockets13:
	.string "Blue: And that’s how we do it in Pallet\n"
	.string "Town!$"

StarkMountain_Room3_Text_KRockets14:
	.string "Blue: You’re back! These two are\n"
	.string "finished, but the big one is still here.\p"
	.string "Watch out!$"

StarkMountain_Room3_Text_KRockets15:
	.string "Giovanni: Enough.$"

StarkMountain_Room3_Text_KRockets16:
	.string "Archer: Master Giovanni! Forgive us,\n"
	.string "we...$"

StarkMountain_Room3_Text_KRockets17:
	.string "Giovanni: Three years, Archer. You kept\n"
	.string "Team Rocket alive for three years,\p"
	.string "waiting for me. That is more than I\n"
	.string "deserved. Step back now.$"

StarkMountain_Room3_Text_KRockets18:
	.string "So we meet again, {PLAYER}. In that\n"
	.string "other world, you opened a door for me. I\p"
	.string "told you to walk the other way when you\n"
	.string "saw a black coat.$"

StarkMountain_Room3_Text_KRockets19:
	.string "Blue: So it IS you. Viridian’s old Gym\n"
	.string "Leader. You taught me what a bad\p"
	.string "example looks like.$"

StarkMountain_Room3_Text_KRockets20:
	.string "Giovanni: Oak’s grandson. You’ve grown.\n"
	.string "But this is not about you.$"

StarkMountain_Room3_Text_KRockets21:
	.string "A child ended me once. I have asked\n"
	.string "myself every day, in a place without\p"
	.string "days, if it was only luck.$"

StarkMountain_Room3_Text_KRockets22:
	.string "Blue: I’ve healed your team, {PLAYER}.\n"
	.string "He’s yours. Show him it wasn’t luck!$"

StarkMountain_Room3_Text_KRockets23:
	.string "Giovanni: Come, then. I will answer my\n"
	.string "question here!$"

StarkMountain_Room3_Text_KRockets24:
	.string "Giovanni: ...So it was not luck.$"

StarkMountain_Room3_Text_KRockets25:
	.string "Giovanni: ......\p"
	.string "He had the same eyes, that boy. No\n"
	.string "hatred in them. Only his POKéMON, and\p"
	.string "the next step.$"

StarkMountain_Room3_Text_KRockets26:
	.string "I spent three years on a rock in the\n"
	.string "void, dreaming of an empire. And you two\p"
	.string "spent your lives walking through tall\n"
	.string "grass. Heh. It isn’t even close.$"

StarkMountain_Room3_Text_KRockets27:
	.string "Giovanni: Archer. Ariana. Hear my last\n"
	.string "order. From this day on, Team Rocket is\p"
	.string "no more.$"

StarkMountain_Room3_Text_KRockets28:
	.string "Archer: ...Yes, sir. It has been an honor.\n"
	.string "Every single day.$"

StarkMountain_Room3_Text_KRockets29:
	.string "Ariana: Sniff... It’s the smoke. It’s only\n"
	.string "the smoke.$"

StarkMountain_Room3_Text_KRockets30:
	.string "Lance: Then that saves me a long\n"
	.string "speech. Archer, Ariana, you’re coming\p"
	.string "with me.$"

StarkMountain_Room3_Text_KRockets31:
	.string "Lance: And you, Giovanni...$"

StarkMountain_Room3_Text_KRockets32:
	.string "Giovanni: You will find me when I want\n"
	.string "to be found, Lance. I have a son\p"
	.string "somewhere in Johto to whom I owe an\n"
	.string "apology. That is a harder battle than\p"
	.string "this one.$"

StarkMountain_Room3_Text_KRockets33:
	.string "Lance: ...I let him walk away. I must be\n"
	.string "getting old. My men have the other two\p"
	.string "outside.$"

StarkMountain_Room3_Text_KRockets34:
	.string "{PLAYER}, Kanto owes you more than it\n"
	.string "can pay. If you want a real battle\p"
	.string "again, look for me at the Vista\n"
	.string "Lighthouse.$"

StarkMountain_Room3_Text_KRockets35:
	.string "Blue: And me in the Fight Area! Oh, and\n"
	.string "one more thing.$"

StarkMountain_Room3_Text_KRockets36:
	.string "I came to Sinnoh for the Rockets, sure.\n"
	.string "But I was also looking for somebody.\p"
	.string "People say there’s a guy at the top of\n"
	.string "Mt. Coronet who never says a word.$"

StarkMountain_Room3_Text_KRockets37:
	.string "If it’s who I think it is... just go and\n"
	.string "see. And tell him his mom is worried.\p"
	.string "Smell ya later!$"

StarkMountain_Room3_Text_KRockets38:
	.string "Charon: ......\p"
	.string "...Are they gone? Hee hee! Fools! They\n"
	.string "forgot all about ME! The Magma Stone is\p"
	.string "still mine!$"
@ End of scene: Rockets

StarkMountain_Room3_EventScript_SNVis_OLD_SEA_MAP:
	setflag FLAG_TEMP_1D
	goto_if_unset FLAG_SN_STARK_FAREWELL, Common_EventScript_NopReturn
	goto_if_set FLAG_SN_OLD_SEA_MAP, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_1D
	return
