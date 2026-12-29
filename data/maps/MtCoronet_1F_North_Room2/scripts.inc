MtCoronet_1F_North_Room2_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, MtCoronet_1F_North_Room2_OnTransitionSN
	.byte 0

MtCoronet_1F_North_Room2_OnTransitionSN:
	call MtCoronet_1F_North_Room2_EventScript_SNGateVisible
	end

MtCoronet_1F_North_Room2_EventScript_SNGateVisible:
	setflag FLAG_TEMP_1E
	goto_if_ge VAR_SINNOH_STORY, 32, MtCoronet_1F_North_Room2_EventScript_SNGateVisibleEnd
	goto_if_set FLAG_BADGE07_GET, MtCoronet_1F_North_Room2_EventScript_SNGateVisibleEnd
	goto_if_not_defeated TRAINER_BENJAMIN_4, MtCoronet_1F_North_Room2_EventScript_SNGateVisibleShut
	goto_if_defeated TRAINER_BENJAMIN_3, MtCoronet_1F_North_Room2_EventScript_SNGateVisibleEnd
MtCoronet_1F_North_Room2_EventScript_SNGateVisibleShut:
	clearflag FLAG_TEMP_1E
MtCoronet_1F_North_Room2_EventScript_SNGateVisibleEnd:
	return

MtCoronet_1F_North_Room2_EventScript_SNGateNpc::
	msgbox MtCoronet_1F_North_Room2_Text_SNGate, MSGBOX_NPC
	end

MtCoronet_1F_North_Room2_EventScript_SNGate::
	goto_if_ge VAR_SINNOH_STORY, 32, MtCoronet_1F_North_Room2_EventScript_SNGateOpen
	goto_if_set FLAG_BADGE07_GET, MtCoronet_1F_North_Room2_EventScript_SNGateOpen
	goto_if_not_defeated TRAINER_BENJAMIN_4, MtCoronet_1F_North_Room2_EventScript_SNGateShut
	goto_if_defeated TRAINER_BENJAMIN_3, MtCoronet_1F_North_Room2_EventScript_SNGateOpen
MtCoronet_1F_North_Room2_EventScript_SNGateShut:
	lockall
	msgbox MtCoronet_1F_North_Room2_Text_SNGate, MSGBOX_DEFAULT
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, MtCoronet_1F_North_Room2_Movement_SNGate
	waitmovement 0
	releaseall
MtCoronet_1F_North_Room2_EventScript_SNGateOpen:
	end

MtCoronet_1F_North_Room2_Movement_SNGate:
	walk_up
	step_end

MtCoronet_1F_North_Room2_Text_SNGate:
	.string "Brrr! Don't go out there!\p"
	.string "A terrible blizzard is raging on\n"
	.string "ROUTE 216. You can't see your own feet!\p"
	.string "If you have anything left to do in\n"
	.string "CANALAVE CITY or at the lakes, do it\l"
	.string "now. I'll wait until it calms down.$"
