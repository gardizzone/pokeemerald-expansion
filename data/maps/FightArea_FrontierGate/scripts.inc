FightArea_FrontierGate_MapScripts::
	.byte 0

FightArea_FrontierGate_Text_PtNpc1_0:
	.string "The clerks at the Exchange Service\n"
	.string "Corner are sure helpful!\p"
	.string "They show you how much BP you have,\n"
	.string "and all the prizes too.$"

FightArea_FrontierGate_EventScript_PtNpc1::
	lock
	faceplayer
	msgbox FightArea_FrontierGate_Text_PtNpc1_0, MSGBOX_DEFAULT
	release
	end

FightArea_FrontierGate_Text_PtNpc2_0:
	.string "The five facilities of the Battle\n"
	.string "Frontier are...\p"
	.string "Tower.\p"
	.string "Hall.\p"
	.string "Castle.\p"
	.string "Factory.\p"
	.string "And Arcade.\p"
	.string "How do you make an acronym out of\n"
	.string "that? THCFA?\p"
	.string "Rearrange those letters, maybe?\n"
	.string "FATCH! CHAFT!\p"
	.string "...Nope! Nothing works! Didn’t anyone\n"
	.string "think of this?!$"

FightArea_FrontierGate_EventScript_PtNpc2::
	lock
	faceplayer
	msgbox FightArea_FrontierGate_Text_PtNpc2_0, MSGBOX_DEFAULT
	release
	end

FightArea_FrontierGate_Text_PtNpc3_0:
	.string "The Battle Frontier is up ahead!\p"
	.string "What kinds of Trainers will I see? What\n"
	.string "battles will I experience?\p"
	.string "It’s a whole new adventure for me!$"

FightArea_FrontierGate_EventScript_PtNpc3::
	lock
	faceplayer
	msgbox FightArea_FrontierGate_Text_PtNpc3_0, MSGBOX_DEFAULT
	release
	end

FightArea_FrontierGate_Text_PtNpc4_0:
	.string "Welcome to the Battle Frontier!\p"
	.string "Should I explain how the Battle Castle\n"
	.string "works?$"

FightArea_FrontierGate_Text_PtNpc4_1:
	.string "The Battle Castle is at the lower-left\n"
	.string "corner of the Battle Frontier.\p"
	.string "Here, you are provided with Castle\n"
	.string "Points, CP, that you must manage.\p"
	.string "The CP are used for healing POKéMON,\n"
	.string "renting items or Berries, and so on.\p"
	.string "The objective is to keep a winning\n"
	.string "streak alive while managing your CP.$"

FightArea_FrontierGate_Text_PtNpc4_2:
	.string "We hope you enjoy your visit!$"

FightArea_FrontierGate_EventScript_PtNpc4::
	lock
	faceplayer
	msgbox FightArea_FrontierGate_Text_PtNpc4_0, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, FightArea_FrontierGate_EventScript_PtNpc4_ExplainBattleCastle
	goto_if_eq VAR_RESULT, NO, FightArea_FrontierGate_EventScript_PtNpc4_EnjoyVisitBattleCastle
	release
	end

FightArea_FrontierGate_EventScript_PtNpc4_ExplainBattleCastle:
	msgbox FightArea_FrontierGate_Text_PtNpc4_1, MSGBOX_DEFAULT
	goto FightArea_FrontierGate_EventScript_PtNpc4_EnjoyVisitBattleCastle
	release
	end

FightArea_FrontierGate_EventScript_PtNpc4_EnjoyVisitBattleCastle:
	msgbox FightArea_FrontierGate_Text_PtNpc4_2, MSGBOX_DEFAULT
	goto FightArea_FrontierGate_EventScript_PtNpc4_AttendantBattleCastleEnd
	release
	end

FightArea_FrontierGate_EventScript_PtNpc4_AttendantBattleCastleEnd:
	release
	end

FightArea_FrontierGate_Text_PtNpc5:
	.string "Which topic should I explain?$"

FightArea_FrontierGate_EventScript_PtNpc5::
	lock
	faceplayer
FightArea_FrontierGate_EventScript_AskTopic::
	message FightArea_FrontierGate_Text_PtNpc5
	waitmessage
	dynmultichoice 9, 0, FALSE, 6, 0, DYN_MULTICHOICE_CB_NONE, FightArea_FrontierGate_Text_BattleFrontier, FightArea_FrontierGate_Text_BasicRules, FightArea_FrontierGate_Text_BattlePoints, FightArea_FrontierGate_Text_ExchangeServiceCorner, FightArea_FrontierGate_Text_TrainingDojo, FightArea_FrontierGate_Text_Exit
	switch VAR_RESULT
	case 0, FightArea_FrontierGate_EventScript_ExplainBattleFrontier
	case 1, FightArea_FrontierGate_EventScript_ExplainBasicRules
	case 2, FightArea_FrontierGate_EventScript_ExplainBattlePoints
	case 3, FightArea_FrontierGate_EventScript_ExplainExchangeServiceCorner
	case 4, FightArea_FrontierGate_EventScript_ExplainTrainingDojo
	msgbox FightArea_FrontierGate_Text_PtNpc4_2, MSGBOX_DEFAULT
	release
	end

FightArea_FrontierGate_Text_PtNpc6_0:
	.string "My dream is to battle Palmer of the\n"
	.string "Battle Tower.\p"
	.string "I want to remember it for the rest of\n"
	.string "my life.\p"
	.string "But I’m not good enough to battle my\n"
	.string "way to see Palmer... I’m heartbroken!$"

FightArea_FrontierGate_EventScript_PtNpc6::
	lock
	faceplayer
	msgbox FightArea_FrontierGate_Text_PtNpc6_0, MSGBOX_DEFAULT
	release
	end

FightArea_FrontierGate_EventScript_ExplainBattleFrontier::
	msgbox FightArea_FrontierGate_Text_ExplainBattleFrontier, MSGBOX_DEFAULT
	goto FightArea_FrontierGate_EventScript_AskTopic

FightArea_FrontierGate_Text_BattleFrontier:
	.string "BATTLE FRONTIER$"

FightArea_FrontierGate_Text_ExplainBattleFrontier:
	.string "The Battle Frontier has five facilities\n"
	.string "dedicated to battling.\p"
	.string "At the Battle Tower, the objective is\n"
	.string "to beat seven Trainers in a row.\p"
	.string "At the Battle Hall, you may keep battle\n"
	.string "records of individual POKéMON.\p"
	.string "At the Battle Factory, you must win\n"
	.string "consecutive battles with rentals.\p"
	.string "The Battle Castle forces Trainers to\n"
	.string "manage Castle Points to advance.\p"
	.string "And finally, the Battle Arcade is where\n"
	.string "random luck triggers events.$"

FightArea_FrontierGate_EventScript_ExplainBasicRules::
	msgbox FightArea_FrontierGate_Text_ExplainBasicRules, MSGBOX_DEFAULT
	goto FightArea_FrontierGate_EventScript_AskTopic

FightArea_FrontierGate_Text_BasicRules:
	.string "BASIC RULES$"

FightArea_FrontierGate_Text_ExplainBasicRules:
	.string "The battles at the five Battle Frontier\n"
	.string "facilities are held under special rules.\p"
	.string "First and foremost, no Exp. Points can\n"
	.string "be earned. Consequently, the POKéMON\p"
	.string "battling here will not level up.\p"
	.string "POKéMON of higher levels will be\n"
	.string "temporarily reduced to Lv. 50.\p"
	.string "POKéMON under Lv. 50 will be entered\n"
	.string "without an upward level adjustment.$"

FightArea_FrontierGate_EventScript_ExplainBattlePoints::
	msgbox FightArea_FrontierGate_Text_ExplainBattlePoints, MSGBOX_DEFAULT
	goto FightArea_FrontierGate_EventScript_AskTopic

FightArea_FrontierGate_Text_BattlePoints:
	.string "BATTLE POINTS$"

FightArea_FrontierGate_Text_ExplainBattlePoints:
	.string "Battle Points are usually referred to\n"
	.string "as BP. They are points that are used\p"
	.string "only in the Battle Frontier.\p"
	.string "BP are awarded for meeting certain\n"
	.string "performance goals at the various\p"
	.string "Battle Frontier facilities.\p"
	.string "BP can be exchanged for prizes at the\n"
	.string "Exchange Service Corner.$"

FightArea_FrontierGate_EventScript_ExplainExchangeServiceCorner::
	msgbox FightArea_FrontierGate_Text_ExplainExchangeServiceCorner, MSGBOX_DEFAULT
	goto FightArea_FrontierGate_EventScript_AskTopic

FightArea_FrontierGate_Text_ExchangeServiceCorner:
	.string "EXCHANGE SERVICE CORNER$"

FightArea_FrontierGate_Text_ExplainExchangeServiceCorner:
	.string "The Exchange Service Corner is on the\n"
	.string "left as you enter the plaza, next to\p"
	.string "the POKéMON Center.\p"
	.string "There, you may exchange your BP for a\n"
	.string "wide variety of prizes. Please do visit\p"
	.string "it!$"

FightArea_FrontierGate_EventScript_ExplainTrainingDojo::
	msgbox FightArea_FrontierGate_Text_ExplainTrainingDojo, MSGBOX_DEFAULT
	goto FightArea_FrontierGate_EventScript_AskTopic

FightArea_FrontierGate_Text_TrainingDojo:
	.string "TRAINING DOJO$"

FightArea_FrontierGate_Text_ExplainTrainingDojo:
	.string "The Training Dojo is on the right as you\n"
	.string "enter the plaza, next to the Poke Mart.\p"
	.string "There, you can quickly give effort\n"
	.string "points to your POKéMON before you take\p"
	.string "on the facilities.$"

FightArea_FrontierGate_Text_Exit:
	.string "EXIT$"
