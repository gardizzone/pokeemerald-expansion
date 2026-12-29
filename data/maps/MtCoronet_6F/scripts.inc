MtCoronet_6F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, MtCoronet_6F_OnTransitionSN
	.byte 0

MtCoronet_6F_EventScript_Grunt::
	trainerbattle_single TRAINER_GRUNT_SPACE_CENTER_2, MtCoronet_6F_Text_GruntIntro, MtCoronet_6F_Text_GruntDefeat
	msgbox MtCoronet_6F_Text_GruntPost, MSGBOX_AUTOCLOSE
	end

MtCoronet_6F_Text_GruntIntro:
	.string "You’ve worked so hard to get here. You\n"
	.string "should be proud of yourself!\p"
	.string "And now, I’ll send you packing home\n"
	.string "with only that happy thought!$"

MtCoronet_6F_Text_GruntDefeat:
	.string "Wh-- How dare you! That’s how you\n"
	.string "respond to my generosity?$"

MtCoronet_6F_Text_GruntPost:
	.string "We couldn’t stop you... We’ll be\n"
	.string "discarded as useless...\p"
	.string "Our boss is ruthless that way...$"

MtCoronet_6F_EventScript_SNGate::
	goto_if_ge VAR_SINNOH_STORY, 32, MtCoronet_6F_EventScript_SNGateOpen
MtCoronet_6F_EventScript_SNGateShut:
	lockall
	msgbox MtCoronet_6F_Text_SNGate, MSGBOX_DEFAULT
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, MtCoronet_6F_Movement_SNGate
	waitmovement 0
	releaseall
MtCoronet_6F_EventScript_SNGateOpen:
	end

MtCoronet_6F_Movement_SNGate:
	walk_down
	step_end

MtCoronet_6F_Text_SNGate:
	.string "A strange force fills the passage…\p"
	.string "It won't let anyone near SPEAR PILLAR\n"
	.string "for now.$"

MtCoronet_6F_OnTransitionSN:
	call MtCoronet_6F_EventScript_SNGrunts
	end

@ Team Galactic is here only while Cyrus is at Spear Pillar.
MtCoronet_6F_EventScript_SNGrunts:
	setflag FLAG_TEMP_1F
	goto_if_ne VAR_SINNOH_STORY, 32, MtCoronet_6F_EventScript_SNGruntsEnd
	clearflag FLAG_TEMP_1F
MtCoronet_6F_EventScript_SNGruntsEnd:
	return
