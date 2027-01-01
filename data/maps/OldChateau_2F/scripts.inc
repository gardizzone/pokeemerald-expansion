OldChateau_2F_MapScripts::
	.byte 0

OldChateau_2F_EventScript_TV::
	goto_if_set FLAG_SN_DONE_ROTOM, OldChateau_2F_EventScript_TVOnly
	gettimeofday
	goto_if_ne VAR_0x8000, TIME_NIGHT, OldChateau_2F_EventScript_TVOnly
	goto OldChateau_2F_EventScript_SNRotom
	end

OldChateau_2F_EventScript_TVOnly:
	msgbox OldChateau_2F_Text_TV, MSGBOX_SIGN
	end

OldChateau_2F_EventScript_GhostGirl::
	lock
	msgbox OldChateau_2F_Text_GhostGirl, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CHATEAU_GHOST_GIRL, Common_Movement_FaceDown
	waitmovement 0
	delay 16
	fadescreenswapbuffers FADE_TO_WHITE
	removeobject LOCALID_CHATEAU_GHOST_GIRL
	fadescreenswapbuffers FADE_FROM_WHITE
	release
	end

OldChateau_2F_Text_TV:
	.string "The TV has an oddly malevolent feel...\p"
	.string "It's as if it is staring...$"

OldChateau_2F_Text_GhostGirl:
	.string "...$"

OldChateau_2F_EventScript_SNRotom::
	lockall
	msgbox OldChateau_2F_Text_SNThumpTV, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OldChateau_2F_EventScript_SNRotom_End
	msgbox OldChateau_2F_Text_SNThumpedTV, MSGBOX_DEFAULT
	closemessage
	waitse
	playmoncry SPECIES_ROTOM, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	setwildbattle SPECIES_ROTOM, 20
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, OldChateau_2F_EventScript_SNRotom_Ran
	setflag FLAG_SN_DONE_ROTOM
OldChateau_2F_EventScript_SNRotom_End:
	releaseall
	end

OldChateau_2F_EventScript_SNRotom_Ran:
	msgbox OldChateau_2F_Text_SNRotomGone, MSGBOX_DEFAULT
	releaseall
	end

OldChateau_2F_Text_SNThumpTV:
	.string "Inside the TV...\n"
	.string "There appears to be a POKéMON...\p"
	.string "The POKéMON appears as if it will come\n"
	.string "out. Want to thump the TV?$"

OldChateau_2F_Text_SNThumpedTV:
	.string "{PLAYER} thumped the TV set!$"

OldChateau_2F_Text_SNRotomGone:
	.string "ROTOM disappeared into the TV set...$"
