SinnohFrontier_BattleHallLobby_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, SinnohFrontier_Lobby_OnFrame
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, SinnohFrontier_Lobby_OnWarp
	.byte 0

SinnohFrontier_BattleHallLobby_EventScript_Attendant::
	setvar VAR_FRONTIER_FACILITY, FRONTIER_FACILITY_HALL
	goto SinnohFrontier_EventScript_Attendant

SinnohFrontier_BattleHallLobby_EventScript_Records::
	setvar VAR_FRONTIER_FACILITY, FRONTIER_FACILITY_HALL
	goto SinnohFrontier_EventScript_ShowRecords

SinnohFrontier_BattleHallLobby_EventScript_Rules::
	msgbox SinnohFrontier_BattleHallLobby_Text_Rules, MSGBOX_SIGN
	end

SinnohFrontier_BattleHallLobby_Text_Rules:
	.string "The Battle Hall rules are listed.\p"
	.string "Enter one POKéMON, or two of the same\n"
	.string "kind for the Double Battles, of at\p"
	.string "least Lv. 30.\p"
	.string "Choose the type of each opponent. Its\n"
	.string "rank rises every time you win.$"

SinnohFrontier_BattleHallLobby_EventScript_PokeKid::
	msgbox SinnohFrontier_BattleHallLobby_Text_PokeKid, MSGBOX_NPC
	end

SinnohFrontier_BattleHallLobby_EventScript_Wanderer::
	msgbox SinnohFrontier_BattleHallLobby_Text_Wanderer, MSGBOX_NPC
	end

SinnohFrontier_BattleHallLobby_EventScript_Pokefan::
	msgbox SinnohFrontier_BattleHallLobby_Text_Pokefan, MSGBOX_NPC
	end

SinnohFrontier_BattleHallLobby_EventScript_Beauty::
	msgbox SinnohFrontier_BattleHallLobby_Text_Beauty, MSGBOX_NPC
	end

SinnohFrontier_BattleHallLobby_Text_PokeKid:
	.string "I want everyone to see how cute my\n"
	.string "Pikachu is! That’s why I brought it to\p"
	.string "the Battle Hall!$"

SinnohFrontier_BattleHallLobby_Text_Wanderer:
	.string "The more you beat a type of POKéMON,\n"
	.string "the higher its rank will be.\p"
	.string "The opponents become tougher, so\n"
	.string "think about which types to leave for\p"
	.string "last.$"

SinnohFrontier_BattleHallLobby_Text_Pokefan:
	.string "Records are kept for every kind of\n"
	.string "POKéMON here. My dream is to have one\p"
	.string "for each of them!\p"
	.string "They give you Battle Points for the\n"
	.string "total of your records, too.$"

SinnohFrontier_BattleHallLobby_Text_Beauty:
	.string "You battle with only one kind of\n"
	.string "POKéMON on that stage, in front of a\p"
	.string "full house. Isn’t it exciting?$"
