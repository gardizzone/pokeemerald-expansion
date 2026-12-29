Route214_Access_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route214_Access_OnTransitionSN
	.byte 0

Route214_Access_EventScript_PtNpc1::
	msgbox Route214_Access_Text_PtNpc1, MSGBOX_NPC
	end

Route214_Access_Text_PtNpc1:
	.string "Are you going to take Route 214?\n"
	.string "You're serious, aren't you?\p"
	.string "It's too badly chewed up, and there's\n"
	.string "nothing to see there.\p"
	.string "Well, I guess there is that Ruin Maniac\n"
	.string "guy you could check out.\p"
	.string "That guy's been digging his way\n"
	.string "through the bedrock all by himself.$"

Route214_Access_OnTransitionSN:
	call Route214_Access_EventScript_SNGateVisible
	end

Route214_Access_EventScript_SNGateVisible:
	setflag FLAG_TEMP_1E
	goto_if_set FLAG_BADGE04_GET, Route214_Access_EventScript_SNGateVisibleEnd
Route214_Access_EventScript_SNGateVisibleShut:
	clearflag FLAG_TEMP_1E
Route214_Access_EventScript_SNGateVisibleEnd:
	return

Route214_Access_EventScript_SNGateNpc::
	msgbox Route214_Access_Text_SNGate, MSGBOX_NPC
	end

Route214_Access_EventScript_SNGate::
	goto_if_set FLAG_BADGE04_GET, Route214_Access_EventScript_SNGateOpen
Route214_Access_EventScript_SNGateShut:
	lockall
	msgbox Route214_Access_Text_SNGate, MSGBOX_DEFAULT
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, Route214_Access_Movement_SNGate
	waitmovement 0
	releaseall
Route214_Access_EventScript_SNGateOpen:
	end

Route214_Access_Movement_SNGate:
	walk_up
	step_end

Route214_Access_Text_SNGate:
	.string "Sorry, ROUTE 214 is closed to rookies.\p"
	.string "The TRAINERS out there show no mercy.\p"
	.string "Come back when you have earned the\n"
	.string "COBBLE BADGE from MAYLENE.$"
