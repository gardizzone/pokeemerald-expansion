@ Asked once in the games that were started before version 1.7.
Sinnoh_EventScript_ChooseMoveSplit::
	lockall
	msgbox Sinnoh_Text_ChooseMoveSplit, MSGBOX_DEFAULT
	dynmultichoice 0, 0, TRUE, 2, 0, DYN_MULTICHOICE_CB_NONE, gText_RowanIntro_SplitChoiceGen3, gText_RowanIntro_SplitChoiceGen4
	copyvar VAR_0x8004, VAR_RESULT
	callnative SinnohSetMoveSplit
	closemessage
	releaseall
	end

Sinnoh_Text_ChooseMoveSplit:
	.string "New in this version:\n"
	.string "the physical/special split.\p"
	.string "Whether a move is physical or special\n"
	.string "can depend on its type, as in the\l"
	.string "third generation, or on the move\l"
	.string "itself, as in the fourth.\p"
	.string "You may change it at any time in the\n"
	.string "OPTION menu. Which one do you want?$"
