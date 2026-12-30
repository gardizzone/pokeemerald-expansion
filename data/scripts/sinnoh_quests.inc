@ Side quests: the myths of Sinnoh. One tale in every town, collected for the gentleman in Jubilife City.
@ Each VAR_SN_Q_x: 0 not started, 1 accepted, 2 ready to report, 3 finished (Snowpoint: 4 = battle won, not yet rewarded)

Sinnoh_EventScript_Quest_TWINLEAF::
	lock
	faceplayer
	goto_if_ge VAR_SN_Q_TWINLEAF, 3, Sinnoh_EventScript_Quest_TWINLEAF_After
	goto_if_eq VAR_SN_Q_TWINLEAF, 2, Sinnoh_EventScript_Quest_TWINLEAF_Done
	goto_if_eq VAR_SN_Q_TWINLEAF, 1, Sinnoh_EventScript_Quest_TWINLEAF_Wait
	msgbox Sinnoh_Text_Quest_TWINLEAF_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Sinnoh_EventScript_Quest_No
	setvar VAR_SN_Q_TWINLEAF, 1
	msgbox Sinnoh_Text_Quest_TWINLEAF_Go, MSGBOX_DEFAULT
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_TWINLEAF_Wait::
	msgbox Sinnoh_Text_Quest_TWINLEAF_Wait, MSGBOX_DEFAULT
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_TWINLEAF_Spot::
	lockall
	playmoncry SPECIES_MESPRIT, CRY_MODE_WEAK
	msgbox Sinnoh_Text_Quest_TWINLEAF_Spot, MSGBOX_DEFAULT
	waitmoncry
	setvar VAR_SN_Q_TWINLEAF, 2
	closemessage
	releaseall
	end

Sinnoh_EventScript_Quest_TWINLEAF_Done::
	msgbox Sinnoh_Text_Quest_TWINLEAF_Done, MSGBOX_DEFAULT
	giveitem ITEM_SOOTHE_BELL, 1
	goto_if_eq VAR_RESULT, FALSE, Sinnoh_EventScript_Quest_End
	setvar VAR_SN_Q_TWINLEAF, 3
	bufferstring STR_VAR_2, Sinnoh_Text_QuestTitle_TWINLEAF
	call Sinnoh_EventScript_Quest_NewPage
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_TWINLEAF_After::
	msgbox Sinnoh_Text_Quest_TWINLEAF_After, MSGBOX_DEFAULT
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_SANDGEM::
	lock
	faceplayer
	goto_if_ge VAR_SN_Q_SANDGEM, 3, Sinnoh_EventScript_Quest_SANDGEM_After
	msgbox Sinnoh_Text_Quest_SANDGEM_Ask, MSGBOX_DEFAULT
	setvar VAR_SN_Q_SANDGEM, 1
	specialvar VAR_RESULT, GetLeadMonFriendshipScore
	goto_if_ge VAR_RESULT, FRIENDSHIP_150_TO_199, Sinnoh_EventScript_Quest_SANDGEM_Done
	msgbox Sinnoh_Text_Quest_SANDGEM_Wait, MSGBOX_DEFAULT
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_SANDGEM_Done::
	msgbox Sinnoh_Text_Quest_SANDGEM_Done, MSGBOX_DEFAULT
	giveitem ITEM_LUXURY_BALL, 5
	goto_if_eq VAR_RESULT, FALSE, Sinnoh_EventScript_Quest_End
	setvar VAR_SN_Q_SANDGEM, 3
	bufferstring STR_VAR_2, Sinnoh_Text_QuestTitle_SANDGEM
	call Sinnoh_EventScript_Quest_NewPage
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_SANDGEM_After::
	msgbox Sinnoh_Text_Quest_SANDGEM_After, MSGBOX_DEFAULT
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_JUBILIFE::
	lock
	faceplayer
	goto_if_ge VAR_SN_Q_JUBILIFE, 3, Sinnoh_EventScript_Quest_JUBILIFE_After
	goto_if_eq VAR_SN_Q_JUBILIFE, 2, Sinnoh_EventScript_Quest_JUBILIFE_Done
	msgbox Sinnoh_Text_Quest_JUBILIFE_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Sinnoh_EventScript_Quest_No
	msgbox Sinnoh_Text_Quest_JUBILIFE_Choose, MSGBOX_DEFAULT
	dynmultichoice 0, 0, TRUE, 3, 0, DYN_MULTICHOICE_CB_NONE, Sinnoh_Text_Quest_Story1, Sinnoh_Text_Quest_Story2, Sinnoh_Text_Quest_Story3
	addvar VAR_RESULT, 1
	copyvar VAR_SN_Q_STORY, VAR_RESULT
	setvar VAR_SN_Q_JUBILIFE, 2
	goto Sinnoh_EventScript_Quest_JUBILIFE_Done

Sinnoh_EventScript_Quest_JUBILIFE_Done::
	msgbox Sinnoh_Text_Quest_JUBILIFE_Done, MSGBOX_DEFAULT
	giveitem ITEM_GREAT_BALL, 10
	goto_if_eq VAR_RESULT, FALSE, Sinnoh_EventScript_Quest_End
	setvar VAR_SN_Q_JUBILIFE, 3
	bufferstring STR_VAR_2, Sinnoh_Text_QuestTitle_JUBILIFE
	call Sinnoh_EventScript_Quest_NewPage
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_JUBILIFE_After::
	msgbox Sinnoh_Text_Quest_JUBILIFE_After, MSGBOX_DEFAULT
	goto Sinnoh_EventScript_Quest_Progress

Sinnoh_EventScript_Quest_Progress::
	call Sinnoh_EventScript_Quest_Count
	goto_if_ge VAR_0x8005, 14, Sinnoh_EventScript_Quest_Prog_All
	buffernumberstring STR_VAR_1, VAR_0x8005
	msgbox Sinnoh_Text_Quest_Progress, MSGBOX_DEFAULT
	call_if_ge VAR_0x8005, 5, Sinnoh_EventScript_Quest_Prize5
	call_if_ge VAR_0x8005, 10, Sinnoh_EventScript_Quest_Prize10
	goto_if_lt VAR_SN_Q_TWINLEAF, 3, Sinnoh_EventScript_Quest_Hint_TWINLEAF
	goto_if_lt VAR_SN_Q_SANDGEM, 3, Sinnoh_EventScript_Quest_Hint_SANDGEM
	goto_if_lt VAR_SN_Q_OREBURGH, 3, Sinnoh_EventScript_Quest_Hint_OREBURGH
	goto_if_lt VAR_SN_Q_FLOAROMA, 3, Sinnoh_EventScript_Quest_Hint_FLOAROMA
	goto_if_lt VAR_SN_Q_ETERNA, 3, Sinnoh_EventScript_Quest_Hint_ETERNA
	goto_if_lt VAR_SN_Q_HEARTHOME, 3, Sinnoh_EventScript_Quest_Hint_HEARTHOME
	goto_if_lt VAR_SN_Q_SOLACEON, 3, Sinnoh_EventScript_Quest_Hint_SOLACEON
	goto_if_lt VAR_SN_Q_VEILSTONE, 3, Sinnoh_EventScript_Quest_Hint_VEILSTONE
	goto_if_lt VAR_SN_Q_PASTORIA, 3, Sinnoh_EventScript_Quest_Hint_PASTORIA
	goto_if_lt VAR_SN_Q_CELESTIC, 3, Sinnoh_EventScript_Quest_Hint_CELESTIC
	goto_if_lt VAR_SN_Q_CANALAVE, 3, Sinnoh_EventScript_Quest_Hint_CANALAVE
	goto_if_lt VAR_SN_Q_SNOWPOINT, 3, Sinnoh_EventScript_Quest_Hint_SNOWPOINT
	goto_if_lt VAR_SN_Q_SUNYSHORE, 3, Sinnoh_EventScript_Quest_Hint_SUNYSHORE
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_Hint_TWINLEAF::
	msgbox Sinnoh_Text_Quest_Hint_TWINLEAF, MSGBOX_DEFAULT
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_Hint_SANDGEM::
	msgbox Sinnoh_Text_Quest_Hint_SANDGEM, MSGBOX_DEFAULT
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_Hint_OREBURGH::
	msgbox Sinnoh_Text_Quest_Hint_OREBURGH, MSGBOX_DEFAULT
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_Hint_FLOAROMA::
	msgbox Sinnoh_Text_Quest_Hint_FLOAROMA, MSGBOX_DEFAULT
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_Hint_ETERNA::
	msgbox Sinnoh_Text_Quest_Hint_ETERNA, MSGBOX_DEFAULT
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_Hint_HEARTHOME::
	msgbox Sinnoh_Text_Quest_Hint_HEARTHOME, MSGBOX_DEFAULT
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_Hint_SOLACEON::
	msgbox Sinnoh_Text_Quest_Hint_SOLACEON, MSGBOX_DEFAULT
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_Hint_VEILSTONE::
	msgbox Sinnoh_Text_Quest_Hint_VEILSTONE, MSGBOX_DEFAULT
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_Hint_PASTORIA::
	msgbox Sinnoh_Text_Quest_Hint_PASTORIA, MSGBOX_DEFAULT
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_Hint_CELESTIC::
	msgbox Sinnoh_Text_Quest_Hint_CELESTIC, MSGBOX_DEFAULT
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_Hint_CANALAVE::
	msgbox Sinnoh_Text_Quest_Hint_CANALAVE, MSGBOX_DEFAULT
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_Hint_SNOWPOINT::
	msgbox Sinnoh_Text_Quest_Hint_SNOWPOINT, MSGBOX_DEFAULT
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_Hint_SUNYSHORE::
	msgbox Sinnoh_Text_Quest_Hint_SUNYSHORE, MSGBOX_DEFAULT
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_Prize5::
	goto_if_ge VAR_SN_Q_PRIZE, 1, Sinnoh_EventScript_Quest_Return
	msgbox Sinnoh_Text_Quest_Prize5, MSGBOX_DEFAULT
	giveitem ITEM_RARE_CANDY, 3
	goto_if_eq VAR_RESULT, FALSE, Sinnoh_EventScript_Quest_Return
	setvar VAR_SN_Q_PRIZE, 1
	return

Sinnoh_EventScript_Quest_Prize10::
	goto_if_ne VAR_SN_Q_PRIZE, 1, Sinnoh_EventScript_Quest_Return
	msgbox Sinnoh_Text_Quest_Prize10, MSGBOX_DEFAULT
	giveitem ITEM_PP_MAX, 1
	goto_if_eq VAR_RESULT, FALSE, Sinnoh_EventScript_Quest_Return
	setvar VAR_SN_Q_PRIZE, 2
	return

Sinnoh_EventScript_Quest_Return::
	return

Sinnoh_EventScript_Quest_Prog_All::
	call Sinnoh_EventScript_Quest_Prize5
	call Sinnoh_EventScript_Quest_Prize10
	goto_if_ge VAR_SN_Q_FINAL, 1, Sinnoh_EventScript_Quest_Prog_Final
	msgbox Sinnoh_Text_Quest_ProgAll, MSGBOX_DEFAULT
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_Prog_Final::
	msgbox Sinnoh_Text_Quest_ProgFinal, MSGBOX_DEFAULT
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_OREBURGH::
	lock
	faceplayer
	goto_if_ge VAR_SN_Q_OREBURGH, 3, Sinnoh_EventScript_Quest_OREBURGH_After
	goto_if_eq VAR_SN_Q_OREBURGH, 2, Sinnoh_EventScript_Quest_OREBURGH_Done
	goto_if_eq VAR_SN_Q_OREBURGH, 1, Sinnoh_EventScript_Quest_OREBURGH_Wait
	msgbox Sinnoh_Text_Quest_OREBURGH_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Sinnoh_EventScript_Quest_No
	setvar VAR_SN_Q_OREBURGH, 1
	msgbox Sinnoh_Text_Quest_OREBURGH_Go, MSGBOX_DEFAULT
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_OREBURGH_Wait::
	msgbox Sinnoh_Text_Quest_OREBURGH_Wait, MSGBOX_DEFAULT
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_OREBURGH_Spot::
	lockall
	playse SE_M_ROCK_THROW
	msgbox Sinnoh_Text_Quest_OREBURGH_Spot, MSGBOX_DEFAULT
	setvar VAR_SN_Q_OREBURGH, 2
	closemessage
	releaseall
	end

Sinnoh_EventScript_Quest_OREBURGH_Done::
	msgbox Sinnoh_Text_Quest_OREBURGH_Done, MSGBOX_DEFAULT
	giveitem ITEM_HARD_STONE, 1
	goto_if_eq VAR_RESULT, FALSE, Sinnoh_EventScript_Quest_End
	setvar VAR_SN_Q_OREBURGH, 3
	bufferstring STR_VAR_2, Sinnoh_Text_QuestTitle_OREBURGH
	call Sinnoh_EventScript_Quest_NewPage
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_OREBURGH_After::
	msgbox Sinnoh_Text_Quest_OREBURGH_After, MSGBOX_DEFAULT
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_FLOAROMA::
	lock
	faceplayer
	goto_if_ge VAR_SN_Q_FLOAROMA, 3, Sinnoh_EventScript_Quest_FLOAROMA_After
	goto_if_eq VAR_SN_Q_FLOAROMA, 2, Sinnoh_EventScript_Quest_FLOAROMA_Done
	goto_if_eq VAR_SN_Q_FLOAROMA, 1, Sinnoh_EventScript_Quest_FLOAROMA_Wait
	msgbox Sinnoh_Text_Quest_FLOAROMA_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Sinnoh_EventScript_Quest_No
	setvar VAR_SN_Q_FLOAROMA, 1
	msgbox Sinnoh_Text_Quest_FLOAROMA_Go, MSGBOX_DEFAULT
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_FLOAROMA_Wait::
	msgbox Sinnoh_Text_Quest_FLOAROMA_Wait, MSGBOX_DEFAULT
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_FLOAROMA_Spot::
	lockall
	playse SE_M_PETAL_DANCE
	msgbox Sinnoh_Text_Quest_FLOAROMA_Spot, MSGBOX_DEFAULT
	setvar VAR_SN_Q_FLOAROMA, 2
	closemessage
	releaseall
	end

Sinnoh_EventScript_Quest_FLOAROMA_Done::
	msgbox Sinnoh_Text_Quest_FLOAROMA_Done, MSGBOX_DEFAULT
	giveitem ITEM_MIRACLE_SEED, 1
	goto_if_eq VAR_RESULT, FALSE, Sinnoh_EventScript_Quest_End
	setvar VAR_SN_Q_FLOAROMA, 3
	bufferstring STR_VAR_2, Sinnoh_Text_QuestTitle_FLOAROMA
	call Sinnoh_EventScript_Quest_NewPage
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_FLOAROMA_After::
	msgbox Sinnoh_Text_Quest_FLOAROMA_After, MSGBOX_DEFAULT
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_ETERNA::
	lock
	faceplayer
	goto_if_ge VAR_SN_Q_ETERNA, 3, Sinnoh_EventScript_Quest_ETERNA_After
	msgbox Sinnoh_Text_Quest_ETERNA_Ask, MSGBOX_DEFAULT
	setvar VAR_SN_Q_ETERNA, 1
	dynmultichoice 0, 0, FALSE, 3, 0, DYN_MULTICHOICE_CB_NONE, Sinnoh_Text_Quest_Space, Sinnoh_Text_Quest_Time, Sinnoh_Text_Quest_Dreams
	goto_if_ne VAR_RESULT, 1, Sinnoh_EventScript_Quest_ETERNA_Wrong
	msgbox Sinnoh_Text_Quest_ETERNA_Ask2, MSGBOX_DEFAULT
	dynmultichoice 0, 0, FALSE, 3, 0, DYN_MULTICHOICE_CB_NONE, Sinnoh_Text_Quest_Dreams, Sinnoh_Text_Quest_Time, Sinnoh_Text_Quest_Space
	goto_if_ne VAR_RESULT, 2, Sinnoh_EventScript_Quest_ETERNA_Wrong
	goto Sinnoh_EventScript_Quest_ETERNA_Done

Sinnoh_EventScript_Quest_ETERNA_Wrong::
	msgbox Sinnoh_Text_Quest_ETERNA_Wrong, MSGBOX_DEFAULT
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_ETERNA_Done::
	msgbox Sinnoh_Text_Quest_ETERNA_Done, MSGBOX_DEFAULT
	giveitem ITEM_STAR_PIECE, 2
	goto_if_eq VAR_RESULT, FALSE, Sinnoh_EventScript_Quest_End
	setvar VAR_SN_Q_ETERNA, 3
	bufferstring STR_VAR_2, Sinnoh_Text_QuestTitle_ETERNA
	call Sinnoh_EventScript_Quest_NewPage
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_ETERNA_After::
	msgbox Sinnoh_Text_Quest_ETERNA_After, MSGBOX_DEFAULT
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_HEARTHOME::
	lock
	faceplayer
	goto_if_ge VAR_SN_Q_HEARTHOME, 3, Sinnoh_EventScript_Quest_HEARTHOME_After
	goto_if_eq VAR_SN_Q_HEARTHOME, 2, Sinnoh_EventScript_Quest_HEARTHOME_Done
	msgbox Sinnoh_Text_Quest_HEARTHOME_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Sinnoh_EventScript_Quest_No
	setvar VAR_SN_Q_HEARTHOME, 1
	closemessage
	trainerbattle_no_intro TRAINER_SN_QUEST_DANCER, Sinnoh_Text_Quest_HEARTHOME_Lose
	setvar VAR_SN_Q_HEARTHOME, 2
	goto Sinnoh_EventScript_Quest_HEARTHOME_Done

Sinnoh_EventScript_Quest_HEARTHOME_Done::
	msgbox Sinnoh_Text_Quest_HEARTHOME_Done, MSGBOX_DEFAULT
	giveitem ITEM_SCOPE_LENS, 1
	goto_if_eq VAR_RESULT, FALSE, Sinnoh_EventScript_Quest_End
	setvar VAR_SN_Q_HEARTHOME, 3
	bufferstring STR_VAR_2, Sinnoh_Text_QuestTitle_HEARTHOME
	call Sinnoh_EventScript_Quest_NewPage
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_HEARTHOME_After::
	msgbox Sinnoh_Text_Quest_HEARTHOME_After, MSGBOX_DEFAULT
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_SOLACEON::
	lock
	faceplayer
	goto_if_ge VAR_SN_Q_SOLACEON, 3, Sinnoh_EventScript_Quest_SOLACEON_After
	goto_if_eq VAR_SN_Q_SOLACEON, 2, Sinnoh_EventScript_Quest_SOLACEON_Answer
	goto_if_eq VAR_SN_Q_SOLACEON, 1, Sinnoh_EventScript_Quest_SOLACEON_Wait
	msgbox Sinnoh_Text_Quest_SOLACEON_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Sinnoh_EventScript_Quest_No
	setvar VAR_SN_Q_SOLACEON, 1
	msgbox Sinnoh_Text_Quest_SOLACEON_Go, MSGBOX_DEFAULT
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_SOLACEON_Wait::
	msgbox Sinnoh_Text_Quest_SOLACEON_Wait, MSGBOX_DEFAULT
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_SOLACEON_Spot::
	lockall
	playmoncry SPECIES_UNOWN, CRY_MODE_WEAK
	msgbox Sinnoh_Text_Quest_SOLACEON_Spot, MSGBOX_DEFAULT
	waitmoncry
	setvar VAR_SN_Q_SOLACEON, 2
	closemessage
	releaseall
	end

Sinnoh_EventScript_Quest_SOLACEON_Answer::
	msgbox Sinnoh_Text_Quest_SOLACEON_Answer, MSGBOX_DEFAULT
	dynmultichoice 0, 0, FALSE, 3, 0, DYN_MULTICHOICE_CB_NONE, Sinnoh_Text_Quest_Speak, Sinnoh_Text_Quest_Shout, Sinnoh_Text_Quest_Listen
	goto_if_eq VAR_RESULT, 2, Sinnoh_EventScript_Quest_SOLACEON_Done
	msgbox Sinnoh_Text_Quest_SOLACEON_Wrong, MSGBOX_DEFAULT
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_SOLACEON_Done::
	msgbox Sinnoh_Text_Quest_SOLACEON_Done, MSGBOX_DEFAULT
	giveitem ITEM_TWISTED_SPOON, 1
	goto_if_eq VAR_RESULT, FALSE, Sinnoh_EventScript_Quest_End
	setvar VAR_SN_Q_SOLACEON, 3
	bufferstring STR_VAR_2, Sinnoh_Text_QuestTitle_SOLACEON
	call Sinnoh_EventScript_Quest_NewPage
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_SOLACEON_After::
	msgbox Sinnoh_Text_Quest_SOLACEON_After, MSGBOX_DEFAULT
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_VEILSTONE::
	lock
	faceplayer
	goto_if_ge VAR_SN_Q_VEILSTONE, 3, Sinnoh_EventScript_Quest_VEILSTONE_After
	goto_if_eq VAR_SN_Q_VEILSTONE, 2, Sinnoh_EventScript_Quest_VEILSTONE_Done
	msgbox Sinnoh_Text_Quest_VEILSTONE_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Sinnoh_EventScript_Quest_No
	setvar VAR_SN_Q_VEILSTONE, 1
	closemessage
	trainerbattle_no_intro TRAINER_SN_QUEST_SWORDSMAN, Sinnoh_Text_Quest_VEILSTONE_Lose
	setvar VAR_SN_Q_VEILSTONE, 2
	goto Sinnoh_EventScript_Quest_VEILSTONE_Done

Sinnoh_EventScript_Quest_VEILSTONE_Done::
	msgbox Sinnoh_Text_Quest_VEILSTONE_Done, MSGBOX_DEFAULT
	giveitem ITEM_FOCUS_BAND, 1
	goto_if_eq VAR_RESULT, FALSE, Sinnoh_EventScript_Quest_End
	setvar VAR_SN_Q_VEILSTONE, 3
	bufferstring STR_VAR_2, Sinnoh_Text_QuestTitle_VEILSTONE
	call Sinnoh_EventScript_Quest_NewPage
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_VEILSTONE_After::
	msgbox Sinnoh_Text_Quest_VEILSTONE_After, MSGBOX_DEFAULT
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_PASTORIA::
	lock
	faceplayer
	goto_if_ge VAR_SN_Q_PASTORIA, 3, Sinnoh_EventScript_Quest_PASTORIA_After
	msgbox Sinnoh_Text_Quest_PASTORIA_Ask, MSGBOX_DEFAULT
	setvar VAR_SN_Q_PASTORIA, 1
	checkspecies SPECIES_SHELLOS
	goto_if_eq VAR_RESULT, TRUE, Sinnoh_EventScript_Quest_PASTORIA_Done
	checkspecies SPECIES_SHELLOS_EAST
	goto_if_eq VAR_RESULT, TRUE, Sinnoh_EventScript_Quest_PASTORIA_Done
	checkspecies SPECIES_GASTRODON
	goto_if_eq VAR_RESULT, TRUE, Sinnoh_EventScript_Quest_PASTORIA_Done
	checkspecies SPECIES_GASTRODON_EAST
	goto_if_eq VAR_RESULT, TRUE, Sinnoh_EventScript_Quest_PASTORIA_Done
	msgbox Sinnoh_Text_Quest_PASTORIA_Wait, MSGBOX_DEFAULT
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_PASTORIA_Done::
	msgbox Sinnoh_Text_Quest_PASTORIA_Done, MSGBOX_DEFAULT
	giveitem ITEM_MYSTIC_WATER, 1
	goto_if_eq VAR_RESULT, FALSE, Sinnoh_EventScript_Quest_End
	setvar VAR_SN_Q_PASTORIA, 3
	bufferstring STR_VAR_2, Sinnoh_Text_QuestTitle_PASTORIA
	call Sinnoh_EventScript_Quest_NewPage
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_PASTORIA_After::
	msgbox Sinnoh_Text_Quest_PASTORIA_After, MSGBOX_DEFAULT
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_CELESTIC::
	lock
	faceplayer
	goto_if_ge VAR_SN_Q_CELESTIC, 3, Sinnoh_EventScript_Quest_CELESTIC_After
	msgbox Sinnoh_Text_Quest_CELESTIC_Ask, MSGBOX_DEFAULT
	setvar VAR_SN_Q_CELESTIC, 1
	dynmultichoice 0, 0, FALSE, 3, 0, DYN_MULTICHOICE_CB_NONE, Sinnoh_Text_Quest_Emotion, Sinnoh_Text_Quest_Will, Sinnoh_Text_Quest_Knowledge
	goto_if_ne VAR_RESULT, 2, Sinnoh_EventScript_Quest_CELESTIC_Wrong
	msgbox Sinnoh_Text_Quest_CELESTIC_Ask2, MSGBOX_DEFAULT
	dynmultichoice 0, 0, FALSE, 3, 0, DYN_MULTICHOICE_CB_NONE, Sinnoh_Text_Quest_Will, Sinnoh_Text_Quest_Emotion, Sinnoh_Text_Quest_Knowledge
	goto_if_ne VAR_RESULT, 1, Sinnoh_EventScript_Quest_CELESTIC_Wrong
	goto Sinnoh_EventScript_Quest_CELESTIC_Done

Sinnoh_EventScript_Quest_CELESTIC_Wrong::
	msgbox Sinnoh_Text_Quest_CELESTIC_Wrong, MSGBOX_DEFAULT
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_CELESTIC_Done::
	msgbox Sinnoh_Text_Quest_CELESTIC_Done, MSGBOX_DEFAULT
	giveitem ITEM_LEFTOVERS, 1
	goto_if_eq VAR_RESULT, FALSE, Sinnoh_EventScript_Quest_End
	setvar VAR_SN_Q_CELESTIC, 3
	bufferstring STR_VAR_2, Sinnoh_Text_QuestTitle_CELESTIC
	call Sinnoh_EventScript_Quest_NewPage
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_CELESTIC_After::
	call Sinnoh_EventScript_Quest_Count
	goto_if_ge VAR_SN_Q_FINAL, 1, Sinnoh_EventScript_Quest_Final_After
	goto_if_ge VAR_0x8005, 14, Sinnoh_EventScript_Quest_Final
	msgbox Sinnoh_Text_Quest_CELESTIC_After, MSGBOX_DEFAULT
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_Final_S1::
	msgbox Sinnoh_Text_Quest_Final_S1, MSGBOX_DEFAULT
	return

Sinnoh_EventScript_Quest_Final_S2::
	msgbox Sinnoh_Text_Quest_Final_S2, MSGBOX_DEFAULT
	return

Sinnoh_EventScript_Quest_Final_S3::
	msgbox Sinnoh_Text_Quest_Final_S3, MSGBOX_DEFAULT
	return

Sinnoh_EventScript_Quest_Final::
	msgbox Sinnoh_Text_Quest_Final1, MSGBOX_DEFAULT
	closemessage
	playse SE_M_MOONLIGHT
	delay 40
	msgbox Sinnoh_Text_Quest_Final2, MSGBOX_DEFAULT
	call_if_eq VAR_SN_Q_STORY, 1, Sinnoh_EventScript_Quest_Final_S1
	call_if_eq VAR_SN_Q_STORY, 2, Sinnoh_EventScript_Quest_Final_S2
	call_if_eq VAR_SN_Q_STORY, 3, Sinnoh_EventScript_Quest_Final_S3
	msgbox Sinnoh_Text_Quest_Final3, MSGBOX_DEFAULT
	giveitem ITEM_MASTER_BALL
	goto_if_eq VAR_RESULT, FALSE, Sinnoh_EventScript_Quest_End
	setvar VAR_SN_Q_FINAL, 1
	msgbox Sinnoh_Text_Quest_Final4, MSGBOX_DEFAULT
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_Final_After::
	msgbox Sinnoh_Text_Quest_FinalAfter, MSGBOX_DEFAULT
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_CANALAVE::
	lock
	faceplayer
	goto_if_ge VAR_SN_Q_CANALAVE, 3, Sinnoh_EventScript_Quest_CANALAVE_After
	goto_if_eq VAR_SN_Q_CANALAVE, 2, Sinnoh_EventScript_Quest_CANALAVE_Done
	goto_if_eq VAR_SN_Q_CANALAVE, 1, Sinnoh_EventScript_Quest_CANALAVE_Wait
	msgbox Sinnoh_Text_Quest_CANALAVE_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Sinnoh_EventScript_Quest_No
	setvar VAR_SN_Q_CANALAVE, 1
	msgbox Sinnoh_Text_Quest_CANALAVE_Go, MSGBOX_DEFAULT
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_CANALAVE_Wait::
	msgbox Sinnoh_Text_Quest_CANALAVE_Wait, MSGBOX_DEFAULT
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_CANALAVE_Kid::
	lock
	faceplayer
	goto_if_ge VAR_SN_Q_CANALAVE, 3, Sinnoh_EventScript_Quest_CANALAVE_KidAfter
	goto_if_eq VAR_SN_Q_CANALAVE, 2, Sinnoh_EventScript_Quest_CANALAVE_KidGave
	goto_if_eq VAR_SN_Q_CANALAVE, 0, Sinnoh_EventScript_Quest_CANALAVE_KidIdle
	msgbox Sinnoh_Text_Quest_CANALAVE_Kid, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Sinnoh_EventScript_Quest_CANALAVE_KidNo
	playse SE_SELECT
	setvar VAR_SN_Q_CANALAVE, 2
	msgbox Sinnoh_Text_Quest_CANALAVE_KidYes, MSGBOX_DEFAULT
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_CANALAVE_KidNo::
	msgbox Sinnoh_Text_Quest_CANALAVE_KidNo, MSGBOX_DEFAULT
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_CANALAVE_KidIdle::
	msgbox Sinnoh_Text_Quest_CANALAVE_KidIdle, MSGBOX_DEFAULT
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_CANALAVE_KidGave::
	msgbox Sinnoh_Text_Quest_CANALAVE_KidGave, MSGBOX_DEFAULT
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_CANALAVE_KidAfter::
	msgbox Sinnoh_Text_Quest_CANALAVE_KidAfter, MSGBOX_DEFAULT
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_CANALAVE_Done::
	msgbox Sinnoh_Text_Quest_CANALAVE_Done, MSGBOX_DEFAULT
	giveitem ITEM_DUSK_STONE, 1
	goto_if_eq VAR_RESULT, FALSE, Sinnoh_EventScript_Quest_End
	setvar VAR_SN_Q_CANALAVE, 3
	bufferstring STR_VAR_2, Sinnoh_Text_QuestTitle_CANALAVE
	call Sinnoh_EventScript_Quest_NewPage
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_CANALAVE_After::
	msgbox Sinnoh_Text_Quest_CANALAVE_After, MSGBOX_DEFAULT
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_SNOWPOINT::
	lock
	faceplayer
	goto_if_eq VAR_SN_Q_SNOWPOINT, 3, Sinnoh_EventScript_Quest_SNOWPOINT_After
	goto_if_eq VAR_SN_Q_SNOWPOINT, 4, Sinnoh_EventScript_Quest_SNOWPOINT_Done
	goto_if_eq VAR_SN_Q_SNOWPOINT, 2, Sinnoh_EventScript_Quest_SNOWPOINT_Fight
	goto_if_eq VAR_SN_Q_SNOWPOINT, 1, Sinnoh_EventScript_Quest_SNOWPOINT_Wait
	msgbox Sinnoh_Text_Quest_SNOWPOINT_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Sinnoh_EventScript_Quest_No
	setvar VAR_SN_Q_SNOWPOINT, 1
	msgbox Sinnoh_Text_Quest_SNOWPOINT_Go, MSGBOX_DEFAULT
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_SNOWPOINT_Wait::
	msgbox Sinnoh_Text_Quest_SNOWPOINT_Wait, MSGBOX_DEFAULT
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_SNOWPOINT_Spot::
	lockall
	playse SE_M_EARTHQUAKE
	msgbox Sinnoh_Text_Quest_SNOWPOINT_Spot, MSGBOX_DEFAULT
	setvar VAR_SN_Q_SNOWPOINT, 2
	closemessage
	releaseall
	end

Sinnoh_EventScript_Quest_SNOWPOINT_Fight::
	msgbox Sinnoh_Text_Quest_SNOWPOINT_Fight, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Sinnoh_EventScript_Quest_No
	closemessage
	trainerbattle_no_intro TRAINER_SN_QUEST_SKIER, Sinnoh_Text_Quest_SNOWPOINT_Lose
	setvar VAR_SN_Q_SNOWPOINT, 4
	goto Sinnoh_EventScript_Quest_SNOWPOINT_Done

Sinnoh_EventScript_Quest_SNOWPOINT_Done::
	msgbox Sinnoh_Text_Quest_SNOWPOINT_Done, MSGBOX_DEFAULT
	giveitem ITEM_NEVER_MELT_ICE, 1
	goto_if_eq VAR_RESULT, FALSE, Sinnoh_EventScript_Quest_End
	setvar VAR_SN_Q_SNOWPOINT, 3
	bufferstring STR_VAR_2, Sinnoh_Text_QuestTitle_SNOWPOINT
	call Sinnoh_EventScript_Quest_NewPage
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_SNOWPOINT_After::
	msgbox Sinnoh_Text_Quest_SNOWPOINT_After, MSGBOX_DEFAULT
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_SUNYSHORE::
	lock
	faceplayer
	goto_if_ge VAR_SN_Q_SUNYSHORE, 3, Sinnoh_EventScript_Quest_SUNYSHORE_After
	goto_if_eq VAR_SN_Q_SUNYSHORE, 2, Sinnoh_EventScript_Quest_SUNYSHORE_Done
	goto_if_eq VAR_SN_Q_SUNYSHORE, 1, Sinnoh_EventScript_Quest_SUNYSHORE_Wait
	msgbox Sinnoh_Text_Quest_SUNYSHORE_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Sinnoh_EventScript_Quest_No
	setvar VAR_SN_Q_SUNYSHORE, 1
	msgbox Sinnoh_Text_Quest_SUNYSHORE_Go, MSGBOX_DEFAULT
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_SUNYSHORE_Wait::
	msgbox Sinnoh_Text_Quest_SUNYSHORE_Wait, MSGBOX_DEFAULT
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_SUNYSHORE_Spot::
	lockall
	playse SE_THUNDERSTORM_STOP
	msgbox Sinnoh_Text_Quest_SUNYSHORE_Spot, MSGBOX_DEFAULT
	setvar VAR_SN_Q_SUNYSHORE, 2
	closemessage
	releaseall
	end

Sinnoh_EventScript_Quest_SUNYSHORE_Done::
	msgbox Sinnoh_Text_Quest_SUNYSHORE_Done, MSGBOX_DEFAULT
	giveitem ITEM_SUN_STONE, 1
	goto_if_eq VAR_RESULT, FALSE, Sinnoh_EventScript_Quest_End
	setvar VAR_SN_Q_SUNYSHORE, 3
	bufferstring STR_VAR_2, Sinnoh_Text_QuestTitle_SUNYSHORE
	call Sinnoh_EventScript_Quest_NewPage
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_SUNYSHORE_After::
	msgbox Sinnoh_Text_Quest_SUNYSHORE_After, MSGBOX_DEFAULT
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_No::
	msgbox Sinnoh_Text_Quest_No, MSGBOX_DEFAULT
	goto Sinnoh_EventScript_Quest_End

Sinnoh_EventScript_Quest_End::
	closemessage
	release
	end

Sinnoh_EventScript_Quest_Count::
	setvar VAR_0x8005, 0
	call_if_eq VAR_SN_Q_TWINLEAF, 3, Sinnoh_EventScript_Quest_CountOne
	call_if_eq VAR_SN_Q_SANDGEM, 3, Sinnoh_EventScript_Quest_CountOne
	call_if_eq VAR_SN_Q_JUBILIFE, 3, Sinnoh_EventScript_Quest_CountOne
	call_if_eq VAR_SN_Q_OREBURGH, 3, Sinnoh_EventScript_Quest_CountOne
	call_if_eq VAR_SN_Q_FLOAROMA, 3, Sinnoh_EventScript_Quest_CountOne
	call_if_eq VAR_SN_Q_ETERNA, 3, Sinnoh_EventScript_Quest_CountOne
	call_if_eq VAR_SN_Q_HEARTHOME, 3, Sinnoh_EventScript_Quest_CountOne
	call_if_eq VAR_SN_Q_SOLACEON, 3, Sinnoh_EventScript_Quest_CountOne
	call_if_eq VAR_SN_Q_VEILSTONE, 3, Sinnoh_EventScript_Quest_CountOne
	call_if_eq VAR_SN_Q_PASTORIA, 3, Sinnoh_EventScript_Quest_CountOne
	call_if_eq VAR_SN_Q_CELESTIC, 3, Sinnoh_EventScript_Quest_CountOne
	call_if_eq VAR_SN_Q_CANALAVE, 3, Sinnoh_EventScript_Quest_CountOne
	call_if_eq VAR_SN_Q_SNOWPOINT, 3, Sinnoh_EventScript_Quest_CountOne
	call_if_eq VAR_SN_Q_SUNYSHORE, 3, Sinnoh_EventScript_Quest_CountOne
	return

Sinnoh_EventScript_Quest_CountOne::
	addvar VAR_0x8005, 1
	return

Sinnoh_EventScript_Quest_NewPage::
	call Sinnoh_EventScript_Quest_Count
	buffernumberstring STR_VAR_1, VAR_0x8005
	playfanfare MUS_OBTAIN_ITEM
	message Sinnoh_Text_Quest_NewPage
	waitmessage
	waitfanfare
	waitbuttonpress
	return

Sinnoh_Text_Quest_TWINLEAF_Ask:
	.string "When I was small, my grandfather\n"
	.string "took me to Lake Verity at night.\p"
	.string "“Hush,” he said. “The lake has a\n"
	.string "heartbeat. Somebody sleeps down\p"
	.string "there, and dreams what we feel.”\p"
	.string "My knees are too old for that path\n"
	.string "now. Would you go to the shore and\p"
	.string "listen for me?$"

Sinnoh_Text_Quest_TWINLEAF_Go:
	.string "Lake Verity is just west of Route\n"
	.string "201. Walk to the shore, stand still\p"
	.string "and listen.$"

Sinnoh_Text_Quest_TWINLEAF_Wait:
	.string "Have you been to the shore of Lake\n"
	.string "Verity? Stand still there, and\p"
	.string "listen.$"

Sinnoh_Text_Quest_TWINLEAF_Spot:
	.string "The water is as smooth as glass.\p"
	.string "...For one breath you feel happy,\n"
	.string "sad, angry and calm, all at once.\p"
	.string "Far below, something seems to turn\n"
	.string "over in its sleep.$"

Sinnoh_Text_Quest_TWINLEAF_Done:
	.string "Everything at once, you say? Joy,\n"
	.string "sorrow, anger...\p"
	.string "Ha! Then he was right, the old\n"
	.string "rascal! They say the one in the lake\p"
	.string "taught people to feel.\p"
	.string "Before that, we could lose a friend\n"
	.string "and not even weep. Take this. Its\p"
	.string "sound always reminds me of him.$"

Sinnoh_Text_Quest_TWINLEAF_After:
	.string "When you are sad, remember: somebody\n"
	.string "in Lake Verity is sad with you.$"

Sinnoh_Text_Quest_SANDGEM_Ask:
	.string "My mother told me that long ago\n"
	.string "people and POKéMON sat at one table\p"
	.string "and shared one bowl.\p"
	.string "Nobody was the owner, and nobody was\n"
	.string "owned. Are there still Trainers like\p"
	.string "that, I wonder?$"

Sinnoh_Text_Quest_SANDGEM_Wait:
	.string "The POKéMON that walks in front of\n"
	.string "your team... It likes you, but it\p"
	.string "does not yet eat from your hand.\p"
	.string "Travel with it a little longer. Then\n"
	.string "come back and show me.$"

Sinnoh_Text_Quest_SANDGEM_Done:
	.string "Look at that! Your POKéMON looked at\n"
	.string "you before it looked at me.\p"
	.string "You two would have shared the bowl.\n"
	.string "My mother would have set a place for\p"
	.string "you both!$"

Sinnoh_Text_Quest_SANDGEM_After:
	.string "One table, one bowl. I set an extra\n"
	.string "place every evening. You never know.$"

Sinnoh_Text_Quest_JUBILIFE_Ask:
	.string "Good day! I am writing a book: the\n"
	.string "MYTHS OF SINNOH, told by the people\p"
	.string "who still remember them.\p"
	.string "Every town keeps one old tale.\n"
	.string "Fourteen in all, I believe. But\p"
	.string "people do not open up to an old man\n"
	.string "with a pen.\p"
	.string "They would talk to a Trainer,\n"
	.string "though! Would you collect the tales\p"
	.string "for me?$"

Sinnoh_Text_Quest_JUBILIFE_Choose:
	.string "Splendid! Then we start with you.\n"
	.string "Which story did they tell you at\p"
	.string "home, when you could not sleep?$"

Sinnoh_Text_Quest_Story1:
	.string "The three in the lakes$"
Sinnoh_Text_Quest_Story2:
	.string "The giant and the land$"
Sinnoh_Text_Quest_Story3:
	.string "Time and space$"

Sinnoh_Text_Quest_JUBILIFE_Done:
	.string "Ah, that one! I heard it from my\n"
	.string "grandmother, with other names and\p"
	.string "the same ending.\p"
	.string "That is your first page. Whoever\n"
	.string "tells you a tale will want something\p"
	.string "small in return. That is how it\n"
	.string "always was!$"

Sinnoh_Text_Quest_JUBILIFE_After:
	.string "How is our book coming along?$"

Sinnoh_Text_Quest_Progress:
	.string "You have {STR_VAR_1} of the 14\n"
	.string "pages.$"

Sinnoh_Text_Quest_Hint_TWINLEAF:
	.string "Let me see my notes...\p"
	.string "An old man in Twinleaf Town talks\n"
	.string "about the lake.$"

Sinnoh_Text_Quest_Hint_SANDGEM:
	.string "Let me see my notes...\p"
	.string "A lady in Sandgem Town speaks of a\n"
	.string "table for people and POKéMON.$"

Sinnoh_Text_Quest_Hint_OREBURGH:
	.string "Let me see my notes...\p"
	.string "A miner in Oreburgh City carries a\n"
	.string "stone he will not sell.$"

Sinnoh_Text_Quest_Hint_FLOAROMA:
	.string "Let me see my notes...\p"
	.string "A little girl stands among the\n"
	.string "flowers of Floaroma Town.$"

Sinnoh_Text_Quest_Hint_ETERNA:
	.string "Let me see my notes...\p"
	.string "A treasure hunter in Eterna City\n"
	.string "argues with a statue.$"

Sinnoh_Text_Quest_Hint_HEARTHOME:
	.string "Let me see my notes...\p"
	.string "A lady in Hearthome City says she\n"
	.string "once had another shape.$"

Sinnoh_Text_Quest_Hint_SOLACEON:
	.string "Let me see my notes...\p"
	.string "A child in Solaceon Town is afraid\n"
	.string "of letters.$"

Sinnoh_Text_Quest_Hint_VEILSTONE:
	.string "Let me see my notes...\p"
	.string "A swordsman in Veilstone City looks\n"
	.string "for someone to defeat him.$"

Sinnoh_Text_Quest_Hint_PASTORIA:
	.string "Let me see my notes...\p"
	.string "An old man in Pastoria City\n"
	.string "remembers the sea.$"

Sinnoh_Text_Quest_Hint_CELESTIC:
	.string "Let me see my notes...\p"
	.string "A grandmother in Celestic Town knows\n"
	.string "the three gifts.$"

Sinnoh_Text_Quest_Hint_CANALAVE:
	.string "Let me see my notes...\p"
	.string "In the Canalave Library, a book is\n"
	.string "missing a page.$"

Sinnoh_Text_Quest_Hint_SNOWPOINT:
	.string "Let me see my notes...\p"
	.string "A skier in Snowpoint City follows\n"
	.string "very large footprints.$"

Sinnoh_Text_Quest_Hint_SUNYSHORE:
	.string "Let me see my notes...\p"
	.string "An old man in Sunyshore City waits\n"
	.string "for the morning.$"

Sinnoh_Text_Quest_Prize5:
	.string "The book is taking shape! My\n"
	.string "publisher sent an advance. It is\p"
	.string "only fair that we share it.$"

Sinnoh_Text_Quest_Prize10:
	.string "Look how thick it is! This is no\n"
	.string "longer a booklet, it is a real book!\p"
	.string "Here, you have earned this.$"

Sinnoh_Text_Quest_ProgAll:
	.string "All fourteen pages! But a book needs\n"
	.string "a beginning, and nobody could tell\p"
	.string "me how it all began.\p"
	.string "The grandmother in Celestic Town\n"
	.string "must know. Read her the pages,\p"
	.string "please!$"

Sinnoh_Text_Quest_ProgFinal:
	.string "The book is finished! On the first\n"
	.string "page it says: “For {PLAYER}, who\p"
	.string "listened.”$"

Sinnoh_Text_Quest_OREBURGH_Ask:
	.string "See this pebble? It is the first\n"
	.string "stone ever dug out of our mine. It\p"
	.string "passed from miner to miner.\p"
	.string "There is a tale that the mountain\n"
	.string "lent it to us, and that it wants it\p"
	.string "back when we have grown rich enough.\p"
	.string "Last week the tunnels creaked all\n"
	.string "night. Would you take it back inside\p"
	.string "for me?$"

Sinnoh_Text_Quest_OREBURGH_Go:
	.string "{PLAYER} received the old pebble.\p"
	.string "Oreburgh Mine, first level. Leave it\n"
	.string "near the back wall, where the\p"
	.string "digging began.$"

Sinnoh_Text_Quest_OREBURGH_Wait:
	.string "The pebble goes to the back of the\n"
	.string "first level of Oreburgh Mine. Do not\p"
	.string "drop it on the way!$"

Sinnoh_Text_Quest_OREBURGH_Spot:
	.string "{PLAYER} put the old pebble down by\n"
	.string "the wall.\p"
	.string "...The creaking of the tunnel stops.\p"
	.string "For a moment, the whole mine is as\n"
	.string "quiet as a held breath.$"

Sinnoh_Text_Quest_OREBURGH_Done:
	.string "The creaking stopped? You heard it\n"
	.string "stop?\p"
	.string "Then the debt is paid. Funny. All my\n"
	.string "life I thought we took from the\p"
	.string "mountain. We only borrowed.\p"
	.string "I kept this other stone for whoever\n"
	.string "would do it.$"

Sinnoh_Text_Quest_OREBURGH_After:
	.string "Not one creak since that day. The\n"
	.string "mountain keeps its word.$"

Sinnoh_Text_Quest_FLOAROMA_Ask:
	.string "Did you know? Here there was only a\n"
	.string "gray hill. Nothing wanted to grow.\p"
	.string "Then one day somebody said “thank\n"
	.string "you”, out loud, to nobody at all.\p"
	.string "And the hill went BOOM with flowers!\p"
	.string "I say it every day here. But the\n"
	.string "meadow is too far for me. Will you\p"
	.string "say it there?$"

Sinnoh_Text_Quest_FLOAROMA_Go:
	.string "Yay! In Floaroma Meadow, in the\n"
	.string "middle of the flowers. And you have\p"
	.string "to mean it!$"

Sinnoh_Text_Quest_FLOAROMA_Wait:
	.string "Say thank you in the middle of\n"
	.string "Floaroma Meadow! Out loud, or it\p"
	.string "does not count.$"

Sinnoh_Text_Quest_FLOAROMA_Spot:
	.string "{PLAYER} stopped among the flowers\n"
	.string "and said “thank you”, out loud.\p"
	.string "The wind turns around. Petals fly up\n"
	.string "and hang in the air.\p"
	.string "Something small and green peeks out\n"
	.string "of the flowers... and is gone.$"

Sinnoh_Text_Quest_FLOAROMA_Done:
	.string "You saw something? Something little\n"
	.string "and green?\p"
	.string "That is the one who carries the\n"
	.string "thank-yous! I knew it, I knew it!\p"
	.string "Nobody ever believes me!\p"
	.string "Here! It is a seed from the very\n"
	.string "first flower. Well... maybe from the\p"
	.string "second.$"

Sinnoh_Text_Quest_FLOAROMA_After:
	.string "Thank you, flowers! Thank you,\n"
	.string "{PLAYER}! Thank you, everybody!$"

Sinnoh_Text_Quest_ETERNA_Ask:
	.string "I have dug all over Sinnoh, and this\n"
	.string "statue beats me! The names on the\p"
	.string "base are worn off.\p"
	.string "Some say it shows one great POKéMON.\n"
	.string "My grandpa swore they carved two\p"
	.string "into one, because nobody dared to\n"
	.string "choose.\p"
	.string "You have the look of someone who\n"
	.string "listens. Tell me, what did the one\p"
	.string "with the diamond rule over?$"

Sinnoh_Text_Quest_ETERNA_Ask2:
	.string "Time, right! It breathes, and the\n"
	.string "clock moves. And the one with the\p"
	.string "pearl?$"

Sinnoh_Text_Quest_Space:
	.string "Space$"
Sinnoh_Text_Quest_Time:
	.string "Time$"
Sinnoh_Text_Quest_Dreams:
	.string "Dreams$"

Sinnoh_Text_Quest_ETERNA_Wrong:
	.string "Hmm... No. That does not fit the old\n"
	.string "rhyme:\p"
	.string "“Diamond ticks and never sleeps.\n"
	.string "Pearl unfolds the mountain steeps.”\p"
	.string "Think it over and come back.$"

Sinnoh_Text_Quest_ETERNA_Done:
	.string "Diamond for time, pearl for space!\n"
	.string "Two names on one statue!\p"
	.string "So whoever carved it was not\n"
	.string "confused at all. They wanted to say\p"
	.string "that one is nothing without the\n"
	.string "other.\p"
	.string "A discovery like this deserves a\n"
	.string "share of my loot!$"

Sinnoh_Text_Quest_ETERNA_After:
	.string "Two in one... And grandpa said there\n"
	.string "was a third, one they did not dare\p"
	.string "to carve at all. Brrr!$"

Sinnoh_Text_Quest_HEARTHOME_Ask:
	.string "In the old tales, a POKéMON could\n"
	.string "hang up its coat of fur and sit down\p"
	.string "among people.\p"
	.string "And a person could put on that coat\n"
	.string "and run into the woods. Nobody found\p"
	.string "it strange!\p"
	.string "I play that story on the stage. But\n"
	.string "I need a partner who can keep up\p"
	.string "with the dance. Will you battle me?$"

Sinnoh_Text_Quest_HEARTHOME_Lose:
	.string "The coat slips from my shoulders...$"

Sinnoh_Text_Quest_HEARTHOME_Done:
	.string "Did you see it? For a moment, I\n"
	.string "could not tell who was leading: you\p"
	.string "or your POKéMON.\p"
	.string "That is the whole tale. The shapes\n"
	.string "were borrowed. The dance was real.\p"
	.string "Take this, my dear. You have a good\n"
	.string "eye.$"

Sinnoh_Text_Quest_HEARTHOME_After:
	.string "One day my POKéMON will take the\n"
	.string "bow, and I will jump back into the\p"
	.string "Ball!$"

Sinnoh_Text_Quest_SOLACEON_Ask:
	.string "D-do you know the Solaceon Ruins?\n"
	.string "The letters on the wall have EYES!\p"
	.string "They looked at me!\p"
	.string "My sister says they only want one\n"
	.string "thing from us. But I ran away before\p"
	.string "I could read it.\p"
	.string "Can you go and read the wall for me?\n"
	.string "The second room, under the ladder.$"

Sinnoh_Text_Quest_SOLACEON_Go:
	.string "Thank you! If they blink, just blink\n"
	.string "back.$"

Sinnoh_Text_Quest_SOLACEON_Wait:
	.string "The writing is in the second room of\n"
	.string "the Solaceon Ruins. I will wait\p"
	.string "here. Far away. In the sun.$"

Sinnoh_Text_Quest_SOLACEON_Spot:
	.string "Old letters run along the wall. For\n"
	.string "a moment, all of them seem to look\p"
	.string "at you.\p"
	.string "“WE ARE THE WORDS. THOSE WHO SPEAK,\n"
	.string "FORGET. THOSE WHO SHOUT, FORGET.\p"
	.string "ONLY LISTEN.”$"

Sinnoh_Text_Quest_SOLACEON_Answer:
	.string "You read it?! What do the letters\n"
	.string "want us to do?$"

Sinnoh_Text_Quest_SOLACEON_Wrong:
	.string "Really? That does not sound right...\n"
	.string "Think again, please!$"

Sinnoh_Text_Quest_Speak:
	.string "Speak$"
Sinnoh_Text_Quest_Shout:
	.string "Shout$"
Sinnoh_Text_Quest_Listen:
	.string "Listen$"

Sinnoh_Text_Quest_SOLACEON_Done:
	.string "Just... listen? That is all?\p"
	.string "Oh. So they were not angry. They\n"
	.string "were only lonely. I am going to say\p"
	.string "sorry!\p"
	.string "You can have this. I bent it with my\n"
	.string "mind! ...With my hands. But I was\p"
	.string "thinking hard.$"

Sinnoh_Text_Quest_SOLACEON_After:
	.string "I went back and listened. They do\n"
	.string "not blink that much, once they know\p"
	.string "you.$"

Sinnoh_Text_Quest_VEILSTONE_Ask:
	.string "Long ago a youth of this town found\n"
	.string "a sword, and cut down POKéMON for\p"
	.string "sport.\p"
	.string "Then the POKéMON vanished. He\n"
	.string "searched mountain and sea, until one\p"
	.string "stood before him and asked: “Why?”\p"
	.string "My family carries that sword. I\n"
	.string "swore to put it down only for\p"
	.string "someone I could not beat. Will you\n"
	.string "try?$"

Sinnoh_Text_Quest_VEILSTONE_Lose:
	.string "At last! I can put it down!$"

Sinnoh_Text_Quest_VEILSTONE_Done:
	.string "You did not fight to win. You fought\n"
	.string "together. That is what he had never\p"
	.string "understood.\p"
	.string "The tale says the youth broke his\n"
	.string "sword and wept, and the POKéMON came\p"
	.string "back.\p"
	.string "...Crack! There. It is done. Keep\n"
	.string "this in its place.$"

Sinnoh_Text_Quest_VEILSTONE_After:
	.string "My hands feel light. The wild\n"
	.string "POKéMON no longer run from me.$"

Sinnoh_Text_Quest_PASTORIA_Ask:
	.string "This marsh was the sea once, you\n"
	.string "know. Then a mountain came up and\p"
	.string "split it in two.\p"
	.string "One little sea creature stayed on\n"
	.string "the west side, and one on the east.\p"
	.string "They forgot each other, and put on\n"
	.string "different colors.\p"
	.string "I have not seen one in years. If you\n"
	.string "travel with a SHELLOS or a\p"
	.string "GASTRODON, let me see it!$"

Sinnoh_Text_Quest_PASTORIA_Wait:
	.string "No? Look near the water. Pink in the\n"
	.string "west of Sinnoh, blue in the east. I\p"
	.string "will be here.$"

Sinnoh_Text_Quest_PASTORIA_Done:
	.string "Oh! Look at that little face! It\n"
	.string "still smells of salt!\p"
	.string "Two colors, but one sea. If they met\n"
	.string "again, they would know each other at\p"
	.string "once. I am sure of it.\p"
	.string "Take this. It is the last drop of\n"
	.string "that sea. So my father told me, at\p"
	.string "least.$"

Sinnoh_Text_Quest_PASTORIA_After:
	.string "When it rains, the marsh remembers\n"
	.string "that it was the sea. Listen to how\p"
	.string "it sings.$"

Sinnoh_Text_Quest_CELESTIC_Ask:
	.string "Do you know the painting in our\n"
	.string "cave? Three spirits around a light.\p"
	.string "Each one gave us a gift.\p"
	.string "But a gift at the wrong moment is a\n"
	.string "burden. So they came one after the\p"
	.string "other. Who came first?$"

Sinnoh_Text_Quest_CELESTIC_Ask2:
	.string "Yes. First we opened our eyes, and\n"
	.string "we knew. And then?$"

Sinnoh_Text_Quest_Emotion:
	.string "Emotion$"
Sinnoh_Text_Quest_Will:
	.string "Willpower$"
Sinnoh_Text_Quest_Knowledge:
	.string "Knowledge$"

Sinnoh_Text_Quest_CELESTIC_Wrong:
	.string "No, child. How could you love what\n"
	.string "you do not know? And why would you\p"
	.string "act, if you did not feel?\p"
	.string "Think of it again, and come back.$"

Sinnoh_Text_Quest_CELESTIC_Done:
	.string "We knew, so we could feel. We felt,\n"
	.string "so we could will. That is why\p"
	.string "willpower came last.\p"
	.string "You did not guess, did you? You\n"
	.string "thought about it. Eat something, you\p"
	.string "are all skin and bones!$"

Sinnoh_Text_Quest_CELESTIC_After:
	.string "Know, feel, act. In that order,\n"
	.string "child.$"

Sinnoh_Text_Quest_Final1:
	.string "You have all fourteen pages? Sit\n"
	.string "down, child. Read them to me.\p"
	.string "...\p"
	.string "Yes. They are all here. Now you may\n"
	.string "hear the oldest one.$"

Sinnoh_Text_Quest_Final2:
	.string "In the beginning there was only a\n"
	.string "churning, and no one to call it by a\p"
	.string "name.\p"
	.string "In the middle of it lay an Egg. And\n"
	.string "from the Egg came the First One.\p"
	.string "It made two, and time began to turn,\n"
	.string "and space began to open. It made\p"
	.string "three, and there were hearts to know\n"
	.string "it.\p"
	.string "Then it made the world, and lay down\n"
	.string "to sleep. And it is said that it\p"
	.string "dreams of us, as long as we tell its\n"
	.string "story.$"

Sinnoh_Text_Quest_Final_S1:
	.string "You chose the three in the lakes,\n"
	.string "when they asked you for a story. No\p"
	.string "wonder you listen so well.$"

Sinnoh_Text_Quest_Final_S2:
	.string "You chose the giant who pulled the\n"
	.string "land into place. No wonder you\p"
	.string "walked all the way around it.$"

Sinnoh_Text_Quest_Final_S3:
	.string "You chose time and space, when they\n"
	.string "asked you for a story. No wonder you\p"
	.string "went so far.$"

Sinnoh_Text_Quest_Final3:
	.string "My mother gave me this for the one\n"
	.string "who would bring all the tales\p"
	.string "together. I waited sixty years. Take\n"
	.string "it.$"

Sinnoh_Text_Quest_Final4:
	.string "Now go, and tell the gentleman in\n"
	.string "Jubilife City how it all began. And\p"
	.string "eat something!$"

Sinnoh_Text_Quest_FinalAfter:
	.string "As long as someone tells the story,\n"
	.string "the First One dreams of us. Sleep\p"
	.string "well, child.$"

Sinnoh_Text_Quest_CANALAVE_Ask:
	.string "Somebody tore a page out of our\n"
	.string "oldest book of tales! The one about\p"
	.string "the nightmares of this harbor.\p"
	.string "I saw a little boy run out with\n"
	.string "something under his shirt. He must\p"
	.string "still be in Canalave City.\p"
	.string "I cannot leave the desk. Would you\n"
	.string "talk to him? Gently, please.$"

Sinnoh_Text_Quest_CANALAVE_Go:
	.string "Thank you. He ran south, toward the\n"
	.string "houses by the canal.$"

Sinnoh_Text_Quest_CANALAVE_Wait:
	.string "The boy with the page ran to the\n"
	.string "south of Canalave City, near the\p"
	.string "canal.$"

Sinnoh_Text_Quest_CANALAVE_Kid:
	.string "I did not steal it! ...I only took\n"
	.string "it so it could not come out of the\p"
	.string "book.\p"
	.string "It is about the dark one who brings\n"
	.string "bad dreams. My little sister cannot\p"
	.string "sleep.\p"
	.string "Do you think I should give it back?$"

Sinnoh_Text_Quest_CANALAVE_KidYes:
	.string "...Wait, there is something on the\n"
	.string "back! “Then the moon came, with a\p"
	.string "feather of light, and the child\n"
	.string "slept.”\p"
	.string "It ends well! I never turned it\n"
	.string "over! Here, take it back. I have to\p"
	.string "tell my sister!\p"
	.string "{PLAYER} received the missing page.$"

Sinnoh_Text_Quest_CANALAVE_KidNo:
	.string "Right? It is safer with me.$"

Sinnoh_Text_Quest_CANALAVE_KidIdle:
	.string "I am not hiding anything! Go away!$"

Sinnoh_Text_Quest_CANALAVE_KidGave:
	.string "Did you bring the page to the\n"
	.string "library lady? Tell her I am sorry!$"

Sinnoh_Text_Quest_CANALAVE_KidAfter:
	.string "My sister sleeps like a SNORLAX now!\n"
	.string "I tell her about the moon every\p"
	.string "night.$"

Sinnoh_Text_Quest_CANALAVE_Done:
	.string "The page! And not a single crease.\n"
	.string "So he was afraid of it, poor boy.\p"
	.string "People always stop reading at the\n"
	.string "scary part. That is why the back of\p"
	.string "a page matters most.\p"
	.string "Please accept this from the library.$"

Sinnoh_Text_Quest_CANALAVE_After:
	.string "The boy came by. He borrowed three\n"
	.string "books. All of them about the moon.$"

Sinnoh_Text_Quest_SNOWPOINT_Ask:
	.string "They say a giant dragged the land\n"
	.string "into place with ropes, and then lay\p"
	.string "down under our temple.\p"
	.string "I found footprints on Route 217.\n"
	.string "Each one as long as I am! But the\p"
	.string "snow will soon cover them.\p"
	.string "Go and see them, or nobody will\n"
	.string "believe me! North of the route, on\p"
	.string "the way to Lake Acuity.$"

Sinnoh_Text_Quest_SNOWPOINT_Go:
	.string "Keep your eyes on the ground, at the\n"
	.string "north end of Route 217!$"

Sinnoh_Text_Quest_SNOWPOINT_Wait:
	.string "The footprints are at the north end\n"
	.string "of Route 217, just before Lake\p"
	.string "Acuity. Hurry, it is snowing!$"

Sinnoh_Text_Quest_SNOWPOINT_Spot:
	.string "There are deep hollows in the snow,\n"
	.string "one after the other, each as long as\p"
	.string "a person.\p"
	.string "They lead north, toward Snowpoint\n"
	.string "City... and they are old. Very old.\p"
	.string "Yet no snow stays in them.$"

Sinnoh_Text_Quest_SNOWPOINT_Fight:
	.string "You saw them! And no snow stays in\n"
	.string "them? Then the giant is still warm!\p"
	.string "If it ever wakes, somebody will have\n"
	.string "to stand before it. Let me see if\p"
	.string "you could!$"

Sinnoh_Text_Quest_SNOWPOINT_Lose:
	.string "You would not even blink!$"

Sinnoh_Text_Quest_SNOWPOINT_Done:
	.string "The giant pulled a whole land with\n"
	.string "its hands, and asked for nothing.\p"
	.string "Then it slept.\p"
	.string "I think it only wakes for someone\n"
	.string "who can carry a weight like that. I\p"
	.string "will remember your face.$"

Sinnoh_Text_Quest_SNOWPOINT_After:
	.string "When the ground hums at night, I\n"
	.string "say: “Sleep on, everything is still\p"
	.string "in its place.”$"

Sinnoh_Text_Quest_SUNYSHORE_Ask:
	.string "I kept the light in the Vista\n"
	.string "Lighthouse for forty years. Do you\p"
	.string "know why we built it?\p"
	.string "Not for the ships. In the tale, the\n"
	.string "sun went down one night and did not\p"
	.string "find the way back.\p"
	.string "So people lit a fire on the cliff,\n"
	.string "and in the morning the sun came to\p"
	.string "it. Would you look out from the top\n"
	.string "for me?$"

Sinnoh_Text_Quest_SUNYSHORE_Go:
	.string "Go up the Vista Lighthouse and walk\n"
	.string "to the windows. Tell me if the light\p"
	.string "still reaches the edge of the sea.$"

Sinnoh_Text_Quest_SUNYSHORE_Wait:
	.string "The top of the Vista Lighthouse, by\n"
	.string "the windows. My eyes no longer reach\p"
	.string "that far.$"

Sinnoh_Text_Quest_SUNYSHORE_Spot:
	.string "The beam of the lighthouse runs over\n"
	.string "the water, out and out...\p"
	.string "Right where the sea ends, something\n"
	.string "flashes back. Once. Twice. As if it\p"
	.string "were answering.$"

Sinnoh_Text_Quest_SUNYSHORE_Done:
	.string "It answered? It answered! Forty\n"
	.string "years, and I never told anyone that\p"
	.string "I had seen it too!\p"
	.string "So the tale is right. We do not keep\n"
	.string "the light so that others find us. We\p"
	.string "keep it so that they know we wait.\p"
	.string "Here. A little piece of morning.$"

Sinnoh_Text_Quest_SUNYSHORE_After:
	.string "The sun came up again today. We must\n"
	.string "be doing something right!$"

Sinnoh_Text_Quest_No:
	.string "I see. The old tales are patient.\n"
	.string "Come back if you change your mind.$"

Sinnoh_Text_Quest_NewPage:
	.string "New page for the MYTHS OF SINNOH:\n"
	.string "{STR_VAR_2} ({STR_VAR_1}/14)$"

Sinnoh_Text_QuestTitle_TWINLEAF:
	.string "The Heartbeat of the Lake$"

Sinnoh_Text_QuestTitle_SANDGEM:
	.string "One Table for All$"

Sinnoh_Text_QuestTitle_JUBILIFE:
	.string "The First Story$"

Sinnoh_Text_QuestTitle_OREBURGH:
	.string "The Stone That Went Home$"

Sinnoh_Text_QuestTitle_FLOAROMA:
	.string "The Hill of Thanks$"

Sinnoh_Text_QuestTitle_ETERNA:
	.string "Two Names, One Statue$"

Sinnoh_Text_QuestTitle_HEARTHOME:
	.string "The Borrowed Shape$"

Sinnoh_Text_QuestTitle_SOLACEON:
	.string "Letters That Watch$"

Sinnoh_Text_QuestTitle_VEILSTONE:
	.string "The Broken Sword$"

Sinnoh_Text_QuestTitle_PASTORIA:
	.string "Two Colors, One Sea$"

Sinnoh_Text_QuestTitle_CELESTIC:
	.string "What the Three Gave$"

Sinnoh_Text_QuestTitle_CANALAVE:
	.string "The Missing Page$"

Sinnoh_Text_QuestTitle_SNOWPOINT:
	.string "Footprints of the Giant$"

Sinnoh_Text_QuestTitle_SUNYSHORE:
	.string "The Light Before Dawn$"
