SinnohFrontier_BattleCastleLobby_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, SinnohFrontier_Lobby_OnFrame
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, SinnohFrontier_Lobby_OnWarp
	.byte 0

SinnohFrontier_BattleCastleLobby_EventScript_Attendant::
	setvar VAR_FRONTIER_FACILITY, FRONTIER_FACILITY_CASTLE
	goto SinnohFrontier_EventScript_Attendant

SinnohFrontier_BattleCastleLobby_EventScript_Records::
	setvar VAR_FRONTIER_FACILITY, FRONTIER_FACILITY_CASTLE
	goto SinnohFrontier_EventScript_ShowRecords

SinnohFrontier_BattleCastleLobby_EventScript_Rules::
	msgbox SinnohFrontier_BattleCastleLobby_Text_Rules, MSGBOX_SIGN
	end

SinnohFrontier_BattleCastleLobby_Text_Rules:
	.string "The Battle Castle rules are listed.\p"
	.string "Win battles to earn Castle Points, CP,\n"
	.string "and spend them wisely to heal, to rent\p"
	.string "items and to check on your opponent.\p"
	.string "Your POKéMON are not healed between\n"
	.string "the battles.$"

SinnohFrontier_BattleCastleLobby_EventScript_Gentleman::
	msgbox SinnohFrontier_BattleCastleLobby_Text_Gentleman, MSGBOX_NPC
	end

SinnohFrontier_BattleCastleLobby_EventScript_Wanderer::
	msgbox SinnohFrontier_BattleCastleLobby_Text_Wanderer, MSGBOX_NPC
	end

SinnohFrontier_BattleCastleLobby_EventScript_Lady::
	msgbox SinnohFrontier_BattleCastleLobby_Text_Lady, MSGBOX_NPC
	end

SinnohFrontier_BattleCastleLobby_EventScript_Maid::
	msgbox SinnohFrontier_BattleCastleLobby_Text_Maid, MSGBOX_NPC
	end

SinnohFrontier_BattleCastleLobby_EventScript_Collector::
	msgbox SinnohFrontier_BattleCastleLobby_Text_Collector, MSGBOX_NPC
	end

SinnohFrontier_BattleCastleLobby_Text_Gentleman:
	.string "If your POKéMON win without taking\n"
	.string "damage, you earn more CP.$"

SinnohFrontier_BattleCastleLobby_Text_Wanderer:
	.string "You can earn more CP by facing\n"
	.string "higher-level opponents. Those from\p"
	.string "your seventh win on are all tougher, of\n"
	.string "course.$"

SinnohFrontier_BattleCastleLobby_Text_Lady:
	.string "At first, you can only use CP for\n"
	.string "restoring HP.\p"
	.string "You can spend CP to rank up, though.\n"
	.string "Doing that, you can even restore PP.$"

SinnohFrontier_BattleCastleLobby_Text_Maid:
	.string "Before every battle, you should check\n"
	.string "the opponent’s lineup.\p"
	.string "It’s like that old saying goes about\n"
	.string "knowing your enemy. It all goes up in\p"
	.string "smoke if you lose!$"

SinnohFrontier_BattleCastleLobby_Text_Collector:
	.string "I have a matter of grave importance to\n"
	.string "share with you.\p"
	.string "If you lose, your entire stock of CP is\n"
	.string "cleaned out to zero! How tragic!$"
