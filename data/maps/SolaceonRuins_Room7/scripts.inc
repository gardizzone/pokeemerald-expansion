SolaceonRuins_Room7_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SolaceonRuins_Room7_OnTransitionLegend
	.byte 0

SolaceonRuins_Room7_OnTransitionLegend:
	call SolaceonRuins_Room7_EventScript_OrbsVis
	end

SolaceonRuins_Room7_EventScript_PtSign1::
	msgbox SolaceonRuins_Room7_Text_PtSign1, MSGBOX_SIGN
	end

SolaceonRuins_Room7_Text_PtSign1:
	.string "FRIENDSHIP\p"
	.string "ALL LIVES TOUCH OTHER\p"
	.string "LIVES TO CREATE SOMETHING\p"
	.string "ANEW AND ALIVE$"

SolaceonRuins_Room7_EventScript_PtSign2::
	msgbox SolaceonRuins_Room7_Text_PtSign2, MSGBOX_SIGN
	end

SolaceonRuins_Room7_Text_PtSign2:
	.string "FRIENDSHIP\p"
	.string "ALL LIVES TOUCH OTHER\p"
	.string "LIVES TO CREATE SOMETHING\p"
	.string "ANEW AND ALIVE$"

SolaceonRuins_Room7_EventScript_PtSign3::
	msgbox SolaceonRuins_Room7_Text_PtSign3, MSGBOX_SIGN
	end

SolaceonRuins_Room7_Text_PtSign3:
	.string "FRIENDSHIP\p"
	.string "ALL LIVES TOUCH OTHER\p"
	.string "LIVES TO CREATE SOMETHING\p"
	.string "ANEW AND ALIVE$"

@ Kanto scene: Orbs

SolaceonRuins_Room7_EventScript_OrbsVis::
	setflag FLAG_TEMP_1C
	goto_if_unset FLAG_SYS_NATIONAL_DEX, SolaceonRuins_Room7_EventScript_KOrbs_VisEnd
	goto_if_set FLAG_SN_ORBS, SolaceonRuins_Room7_EventScript_KOrbs_VisEnd
	clearflag FLAG_TEMP_1C

SolaceonRuins_Room7_EventScript_KOrbs_VisEnd::
	return

SolaceonRuins_Room7_EventScript_KOrbs::
	lockall
	msgbox SolaceonRuins_Room7_Text_KOrbs1, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_RED_ORB
	goto_if_eq VAR_RESULT, FALSE, SolaceonRuins_Room7_EventScript_KOrbs_Full
	giveitem ITEM_BLUE_ORB
	goto_if_eq VAR_RESULT, FALSE, SolaceonRuins_Room7_EventScript_KOrbs_Full
	setflag FLAG_SN_ORBS
	removeobject LOCALID_SN_ORBS
	msgbox SolaceonRuins_Room7_Text_KOrbs2, MSGBOX_DEFAULT
	msgbox SolaceonRuins_Room7_Text_KOrbs3, MSGBOX_DEFAULT
	releaseall
	closemessage
	end

SolaceonRuins_Room7_EventScript_KOrbs_Full::
	msgbox SolaceonRuins_Room7_Text_KOrbs4, MSGBOX_DEFAULT
	releaseall
	closemessage
	end

SolaceonRuins_Room7_Text_KOrbs1:
	.string "Two orbs lie side by side on the floor,\n"
	.string "one red and one blue. There is a TEAM\p"
	.string "GALACTIC tag on them.$"

SolaceonRuins_Room7_Text_KOrbs2:
	.string "The tag says: Found in Hoenn. They call\n"
	.string "the masters of the land and of the sea.\p"
	.string "The RED ORB is warm. It pulls towards\n"
	.string "the desert of Route 228.\p"
	.string "The BLUE ORB is wet. It pulls towards\n"
	.string "the open sea of Route 223.$"

SolaceonRuins_Room7_Text_KOrbs3:
	.string "Under the tag, a last line: When both\n"
	.string "are calm, look at the sky above Spear\p"
	.string "Pillar.$"

SolaceonRuins_Room7_Text_KOrbs4:
	.string "Your BAG is full.$"
@ End of scene: Orbs
