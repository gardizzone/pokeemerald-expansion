SinnohFrontier_TrainingDojo_MapScripts::
	.byte 0

SinnohFrontier_TrainingDojo_EventScript_Hp::
	lock
	faceplayer
	msgbox SinnohFrontier_TrainingDojo_Text_HpIntro, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, SinnohFrontier_TrainingDojo_EventScript_Later
SinnohFrontier_TrainingDojo_EventScript_HpBattle::
	closemessage
	special HealPlayerParty
	cleartrainerflag TRAINER_DOJO_HP
	trainerbattle_no_intro TRAINER_DOJO_HP, SinnohFrontier_TrainingDojo_Text_HpDefeat
	special HealPlayerParty
	msgbox SinnohFrontier_TrainingDojo_Text_Again, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, SinnohFrontier_TrainingDojo_EventScript_HpBattle
	goto SinnohFrontier_TrainingDojo_EventScript_Later

SinnohFrontier_TrainingDojo_EventScript_Attack::
	lock
	faceplayer
	msgbox SinnohFrontier_TrainingDojo_Text_AttackIntro, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, SinnohFrontier_TrainingDojo_EventScript_Later
SinnohFrontier_TrainingDojo_EventScript_AttackBattle::
	closemessage
	special HealPlayerParty
	cleartrainerflag TRAINER_DOJO_ATTACK
	trainerbattle_no_intro TRAINER_DOJO_ATTACK, SinnohFrontier_TrainingDojo_Text_AttackDefeat
	special HealPlayerParty
	msgbox SinnohFrontier_TrainingDojo_Text_Again, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, SinnohFrontier_TrainingDojo_EventScript_AttackBattle
	goto SinnohFrontier_TrainingDojo_EventScript_Later

SinnohFrontier_TrainingDojo_EventScript_Defense::
	lock
	faceplayer
	msgbox SinnohFrontier_TrainingDojo_Text_DefenseIntro, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, SinnohFrontier_TrainingDojo_EventScript_Later
SinnohFrontier_TrainingDojo_EventScript_DefenseBattle::
	closemessage
	special HealPlayerParty
	cleartrainerflag TRAINER_DOJO_DEFENSE
	trainerbattle_no_intro TRAINER_DOJO_DEFENSE, SinnohFrontier_TrainingDojo_Text_DefenseDefeat
	special HealPlayerParty
	msgbox SinnohFrontier_TrainingDojo_Text_Again, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, SinnohFrontier_TrainingDojo_EventScript_DefenseBattle
	goto SinnohFrontier_TrainingDojo_EventScript_Later

SinnohFrontier_TrainingDojo_EventScript_SpAtk::
	lock
	faceplayer
	msgbox SinnohFrontier_TrainingDojo_Text_SpAtkIntro, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, SinnohFrontier_TrainingDojo_EventScript_Later
SinnohFrontier_TrainingDojo_EventScript_SpAtkBattle::
	closemessage
	special HealPlayerParty
	cleartrainerflag TRAINER_DOJO_SP_ATK
	trainerbattle_no_intro TRAINER_DOJO_SP_ATK, SinnohFrontier_TrainingDojo_Text_SpAtkDefeat
	special HealPlayerParty
	msgbox SinnohFrontier_TrainingDojo_Text_Again, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, SinnohFrontier_TrainingDojo_EventScript_SpAtkBattle
	goto SinnohFrontier_TrainingDojo_EventScript_Later

SinnohFrontier_TrainingDojo_EventScript_SpDef::
	lock
	faceplayer
	msgbox SinnohFrontier_TrainingDojo_Text_SpDefIntro, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, SinnohFrontier_TrainingDojo_EventScript_Later
SinnohFrontier_TrainingDojo_EventScript_SpDefBattle::
	closemessage
	special HealPlayerParty
	cleartrainerflag TRAINER_DOJO_SP_DEF
	trainerbattle_no_intro TRAINER_DOJO_SP_DEF, SinnohFrontier_TrainingDojo_Text_SpDefDefeat
	special HealPlayerParty
	msgbox SinnohFrontier_TrainingDojo_Text_Again, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, SinnohFrontier_TrainingDojo_EventScript_SpDefBattle
	goto SinnohFrontier_TrainingDojo_EventScript_Later

SinnohFrontier_TrainingDojo_EventScript_Speed::
	lock
	faceplayer
	msgbox SinnohFrontier_TrainingDojo_Text_SpeedIntro, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, SinnohFrontier_TrainingDojo_EventScript_Later
SinnohFrontier_TrainingDojo_EventScript_SpeedBattle::
	closemessage
	special HealPlayerParty
	cleartrainerflag TRAINER_DOJO_SPEED
	trainerbattle_no_intro TRAINER_DOJO_SPEED, SinnohFrontier_TrainingDojo_Text_SpeedDefeat
	special HealPlayerParty
	msgbox SinnohFrontier_TrainingDojo_Text_Again, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, SinnohFrontier_TrainingDojo_EventScript_SpeedBattle
	goto SinnohFrontier_TrainingDojo_EventScript_Later

SinnohFrontier_TrainingDojo_EventScript_Later::
	msgbox SinnohFrontier_TrainingDojo_Text_Later, MSGBOX_DEFAULT
	release
	end

SinnohFrontier_TrainingDojo_EventScript_BerryClerk::
	lock
	faceplayer
	message SinnohFrontier_TrainingDojo_Text_BerryClerk
	waitmessage
	pokemart SinnohFrontier_TrainingDojo_EventScript_Berries
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
SinnohFrontier_TrainingDojo_EventScript_Berries:
	.2byte ITEM_POMEG_BERRY
	.2byte ITEM_KELPSY_BERRY
	.2byte ITEM_QUALOT_BERRY
	.2byte ITEM_HONDEW_BERRY
	.2byte ITEM_GREPA_BERRY
	.2byte ITEM_TAMATO_BERRY
	pokemartlistend

SinnohFrontier_TrainingDojo_EventScript_VitaminClerk::
	lock
	faceplayer
	message SinnohFrontier_TrainingDojo_Text_VitaminClerk
	waitmessage
	pokemart SinnohFrontier_TrainingDojo_EventScript_Vitamins
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
SinnohFrontier_TrainingDojo_EventScript_Vitamins:
	.2byte ITEM_MACHO_BRACE
	.2byte ITEM_HP_UP
	.2byte ITEM_PROTEIN
	.2byte ITEM_IRON
	.2byte ITEM_CALCIUM
	.2byte ITEM_ZINC
	.2byte ITEM_CARBOS
	pokemartlistend

SinnohFrontier_TrainingDojo_EventScript_Nurse::
	lock
	faceplayer
	msgbox SinnohFrontier_TrainingDojo_Text_Nurse, MSGBOX_DEFAULT
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	msgbox SinnohFrontier_TrainingDojo_Text_NurseDone, MSGBOX_DEFAULT
	release
	end

SinnohFrontier_TrainingDojo_EventScript_Judge::
	lock
	faceplayer
	message SinnohFrontier_TrainingDojo_Text_Judge
	waitmessage
	dynmultichoice 16, 4, FALSE, 3, 0, DYN_MULTICHOICE_CB_NONE, SinnohFrontier_TrainingDojo_Text_Check, SinnohFrontier_TrainingDojo_Text_Reset, SinnohFrontier_TrainingDojo_Text_Cancel
	switch VAR_RESULT
	case 0, SinnohFrontier_TrainingDojo_EventScript_JudgeCheck
	case 1, SinnohFrontier_TrainingDojo_EventScript_JudgeReset
	goto SinnohFrontier_TrainingDojo_EventScript_Later

SinnohFrontier_TrainingDojo_EventScript_JudgeCheck::
	call SinnohFrontier_TrainingDojo_EventScript_ChooseMon
	goto_if_ge VAR_0x8004, PARTY_SIZE, SinnohFrontier_TrainingDojo_EventScript_Later
	goto_if_eq VAR_RESULT, TRUE, SinnohFrontier_TrainingDojo_EventScript_JudgeEgg
	callnative SinnohFrontier_BufferEVs
	msgbox gStringVar4, MSGBOX_DEFAULT
	goto SinnohFrontier_TrainingDojo_EventScript_Judge

SinnohFrontier_TrainingDojo_EventScript_JudgeReset::
	call SinnohFrontier_TrainingDojo_EventScript_ChooseMon
	goto_if_ge VAR_0x8004, PARTY_SIZE, SinnohFrontier_TrainingDojo_EventScript_Later
	goto_if_eq VAR_RESULT, TRUE, SinnohFrontier_TrainingDojo_EventScript_JudgeEgg
	copyvar VAR_TEMP_1, VAR_0x8004
	msgbox SinnohFrontier_TrainingDojo_Text_AskReset, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, SinnohFrontier_TrainingDojo_EventScript_Judge
	copyvar VAR_0x8004, VAR_TEMP_1
	callnative SinnohFrontier_ResetEVs
	playse SE_SUCCESS
	msgbox SinnohFrontier_TrainingDojo_Text_ResetDone, MSGBOX_DEFAULT
	goto SinnohFrontier_TrainingDojo_EventScript_Judge

SinnohFrontier_TrainingDojo_EventScript_JudgeEgg::
	msgbox SinnohFrontier_TrainingDojo_Text_Egg, MSGBOX_DEFAULT
	goto SinnohFrontier_TrainingDojo_EventScript_Judge

@ The slot is in VAR_0x8004, VAR_RESULT is TRUE for an Egg
SinnohFrontier_TrainingDojo_EventScript_ChooseMon::
	closemessage
	fadescreen FADE_TO_BLACK
	special ChoosePartyMon
	goto_if_ge VAR_0x8004, PARTY_SIZE, SinnohFrontier_TrainingDojo_EventScript_ChooseMonEnd
	specialvar VAR_RESULT, ScriptGetPartyMonSpecies
	goto_if_eq VAR_RESULT, SPECIES_EGG, SinnohFrontier_TrainingDojo_EventScript_ChooseMonEgg
	setvar VAR_RESULT, FALSE
SinnohFrontier_TrainingDojo_EventScript_ChooseMonEnd::
	return
SinnohFrontier_TrainingDojo_EventScript_ChooseMonEgg::
	setvar VAR_RESULT, TRUE
	return

SinnohFrontier_TrainingDojo_EventScript_Board::
	msgbox SinnohFrontier_TrainingDojo_Text_Board, MSGBOX_SIGN
	end

SinnohFrontier_TrainingDojo_Text_HpIntro:
	.string "I raise the sturdiest POKéMON! Mine\n"
	.string "give effort points for HP.\p"
	.string "You get three points for each one you\n"
	.string "defeat. Shall we begin?$"

SinnohFrontier_TrainingDojo_Text_HpDefeat:
	.string "Good! Keep it up!$"

SinnohFrontier_TrainingDojo_Text_AttackIntro:
	.string "Power comes first! My POKéMON give\n"
	.string "effort points for Attack.\p"
	.string "You get three points for each one you\n"
	.string "defeat. Shall we begin?$"

SinnohFrontier_TrainingDojo_Text_AttackDefeat:
	.string "Good! Keep it up!$"

SinnohFrontier_TrainingDojo_Text_DefenseIntro:
	.string "Solid as a mountain! My POKéMON give\n"
	.string "effort points for Defense.\p"
	.string "You get three points for each one you\n"
	.string "defeat. Shall we begin?$"

SinnohFrontier_TrainingDojo_Text_DefenseDefeat:
	.string "Good! Keep it up!$"

SinnohFrontier_TrainingDojo_Text_SpAtkIntro:
	.string "The mind is a weapon. My POKéMON give\n"
	.string "effort points for Sp. Atk.\p"
	.string "You get three points for each one you\n"
	.string "defeat. Shall we begin?$"

SinnohFrontier_TrainingDojo_Text_SpAtkDefeat:
	.string "Good! Keep it up!$"

SinnohFrontier_TrainingDojo_Text_SpDefIntro:
	.string "Stay calm and endure... My POKéMON give\n"
	.string "effort points for Sp. Def.\p"
	.string "You get three points for each one you\n"
	.string "defeat. Shall we begin?$"

SinnohFrontier_TrainingDojo_Text_SpDefDefeat:
	.string "Good! Keep it up!$"

SinnohFrontier_TrainingDojo_Text_SpeedIntro:
	.string "Faster, faster! My POKéMON give effort\n"
	.string "points for Speed.\p"
	.string "You get three points for each one you\n"
	.string "defeat. Shall we begin?$"

SinnohFrontier_TrainingDojo_Text_SpeedDefeat:
	.string "Good! Keep it up!$"

SinnohFrontier_TrainingDojo_Text_Again:
	.string "I have healed your POKéMON. Do you\n"
	.string "want to go again?$"

SinnohFrontier_TrainingDojo_Text_Later:
	.string "Come back whenever you like!$"

SinnohFrontier_TrainingDojo_Text_BerryClerk:
	.string "These Berries make a POKéMON friendly,\n"
	.string "but they lower its effort points.$"

SinnohFrontier_TrainingDojo_Text_VitaminClerk:
	.string "A POKéMON that holds the Macho Brace\n"
	.string "gets twice the effort points!$"

SinnohFrontier_TrainingDojo_Text_Nurse:
	.string "Let me heal your POKéMON.$"

SinnohFrontier_TrainingDojo_Text_NurseDone:
	.string "They are as good as new! Train hard!$"

SinnohFrontier_TrainingDojo_Text_Judge:
	.string "I can measure the effort points of a\n"
	.string "POKéMON, or bring them all back to zero.\p"
	.string "What shall I do?$"

SinnohFrontier_TrainingDojo_Text_AskReset:
	.string "All of its effort points will be lost.\n"
	.string "Are you sure?$"

SinnohFrontier_TrainingDojo_Text_ResetDone:
	.string "{STR_VAR_1} has no effort points now.\n"
	.string "You can train it from the start!$"

SinnohFrontier_TrainingDojo_Text_Egg:
	.string "That’s an Egg! It can’t have any effort\n"
	.string "points yet.$"

SinnohFrontier_TrainingDojo_Text_Board:
	.string "A POKéMON gets stronger with effort\n"
	.string "points: up to 255 for a stat, and up to\p"
	.string "510 in all.\p"
	.string "About four points give one more point\n"
	.string "to a stat at Lv. 100.\p"
	.string "From left to right, the Trainers here\n"
	.string "give points for: HP, Attack, Defense,\p"
	.string "Sp. Atk, Sp. Def and Speed.\p"
	.string "Beating all of a Trainer’s POKéMON\n"
	.string "gives 18 points, or 36 with the Macho\p"
	.string "Brace!$"

SinnohFrontier_TrainingDojo_Text_Check:
	.string "CHECK$"

SinnohFrontier_TrainingDojo_Text_Reset:
	.string "RESET$"

SinnohFrontier_TrainingDojo_Text_Cancel:
	.string "CANCEL$"
