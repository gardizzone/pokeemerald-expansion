SinnohFrontier_ExchangeCorner_MapScripts::
	.byte 0

SinnohFrontier_ExchangeCorner_EventScript_ClerkItems::
	setvar VAR_TEMP_0, FRONTIER_PRIZES_ITEMS
	goto SinnohFrontier_ExchangeCorner_EventScript_Clerk

SinnohFrontier_ExchangeCorner_EventScript_ClerkTMs::
	setvar VAR_TEMP_0, FRONTIER_PRIZES_TMS
SinnohFrontier_ExchangeCorner_EventScript_Clerk::
	lock
	faceplayer
	msgbox SinnohFrontier_ExchangeCorner_Text_Welcome, MSGBOX_DEFAULT
	special ShowBattlePointsWindow
SinnohFrontier_ExchangeCorner_EventScript_Choose::
	message SinnohFrontier_ExchangeCorner_Text_Which
	waitmessage
	copyvar VAR_0x8004, VAR_TEMP_0
	callnative SinnohFrontier_PushPrizes
	dynmultistack 11, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, SinnohFrontier_ExchangeCorner_EventScript_End
	copyvar VAR_0x8004, VAR_TEMP_0
	copyvar VAR_0x8005, VAR_RESULT
	callnative SinnohFrontier_BufferPrize
	copyvar VAR_TEMP_1, VAR_0x8005
	copyvar VAR_TEMP_2, VAR_0x8006
	call_if_eq VAR_TEMP_0, FRONTIER_PRIZES_TMS, SinnohFrontier_ExchangeCorner_EventScript_CheckTM
	goto_if_eq VAR_RESULT, 0xFF, SinnohFrontier_ExchangeCorner_EventScript_AlreadyHaveTM
	msgbox gStringVar4, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, SinnohFrontier_ExchangeCorner_EventScript_Choose
	copyvar VAR_0x8004, VAR_TEMP_2
	specialvar VAR_RESULT, GetFrontierBattlePoints
	goto_if_lt VAR_RESULT, VAR_0x8004, SinnohFrontier_ExchangeCorner_EventScript_NotEnough
	checkitemspace VAR_TEMP_1
	goto_if_eq VAR_RESULT, FALSE, SinnohFrontier_ExchangeCorner_EventScript_NoSpace
	additem VAR_TEMP_1
	copyvar VAR_0x8004, VAR_TEMP_2
	special TakeFrontierBattlePoints
	special UpdateBattlePointsWindow
	playse SE_SHOP
	msgbox SinnohFrontier_ExchangeCorner_Text_Here, MSGBOX_DEFAULT
	goto SinnohFrontier_ExchangeCorner_EventScript_Choose

@ TMs can be used over and over: a second one would only waste BP
SinnohFrontier_ExchangeCorner_EventScript_CheckTM::
	checkitem VAR_TEMP_1
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	setvar VAR_RESULT, 0xFF
	return

SinnohFrontier_ExchangeCorner_EventScript_AlreadyHaveTM::
	msgbox VeilstoneCity_GameCorner_Text_AlreadyHaveTM, MSGBOX_DEFAULT
	goto SinnohFrontier_ExchangeCorner_EventScript_Choose

SinnohFrontier_ExchangeCorner_EventScript_NotEnough::
	msgbox SinnohFrontier_ExchangeCorner_Text_NotEnough, MSGBOX_DEFAULT
	goto SinnohFrontier_ExchangeCorner_EventScript_Choose

SinnohFrontier_ExchangeCorner_EventScript_NoSpace::
	msgbox SinnohFrontier_ExchangeCorner_Text_NoSpace, MSGBOX_DEFAULT
	goto SinnohFrontier_ExchangeCorner_EventScript_Choose

SinnohFrontier_ExchangeCorner_EventScript_End::
	special CloseBattlePointsWindow
	msgbox SinnohFrontier_ExchangeCorner_Text_Bye, MSGBOX_DEFAULT
	release
	end

SinnohFrontier_ExchangeCorner_Text_Welcome:
	.string "Welcome to the Exchange Service\n"
	.string "Corner! We exchange your Battle Points\p"
	.string "for splendid prizes!$"

SinnohFrontier_ExchangeCorner_Text_Which:
	.string "Which prize would you like?$"

SinnohFrontier_ExchangeCorner_Text_Here:
	.string "Here is your prize! Thank you!$"

SinnohFrontier_ExchangeCorner_Text_NotEnough:
	.string "I’m sorry, but you don’t have enough\n"
	.string "Battle Points...$"

SinnohFrontier_ExchangeCorner_Text_NoSpace:
	.string "You don’t have any space to hold it.$"

SinnohFrontier_ExchangeCorner_Text_Bye:
	.string "Thank you! We hope you will battle more\n"
	.string "and come back again!$"

SinnohFrontier_ExchangeCorner_EventScript_PokefanF::
	msgbox SinnohFrontier_ExchangeCorner_Text_PokefanF, MSGBOX_NPC
	end

SinnohFrontier_ExchangeCorner_EventScript_SchoolKid::
	msgbox SinnohFrontier_ExchangeCorner_Text_SchoolKid, MSGBOX_NPC
	end

SinnohFrontier_ExchangeCorner_EventScript_Hiker::
	msgbox SinnohFrontier_ExchangeCorner_Text_Hiker, MSGBOX_NPC
	end

SinnohFrontier_ExchangeCorner_Text_PokefanF:
	.string "The clerk on the left has items to hold\n"
	.string "and vitamins. The one on the right has\p"
	.string "TMs.$"

SinnohFrontier_ExchangeCorner_Text_SchoolKid:
	.string "Scope Lens or Choice Band... I can’t\n"
	.string "decide what to use my points for!$"

SinnohFrontier_ExchangeCorner_Text_Hiker:
	.string "One more win streak and that\n"
	.string "Earthquake TM will be mine!$"
