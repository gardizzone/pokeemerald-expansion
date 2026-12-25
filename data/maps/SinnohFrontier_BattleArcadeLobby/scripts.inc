SinnohFrontier_BattleArcadeLobby_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, SinnohFrontier_Lobby_OnFrame
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, SinnohFrontier_Lobby_OnWarp
	.byte 0

SinnohFrontier_BattleArcadeLobby_EventScript_Attendant::
	setvar VAR_FRONTIER_FACILITY, FRONTIER_FACILITY_ARCADE
	goto SinnohFrontier_EventScript_Attendant

SinnohFrontier_BattleArcadeLobby_EventScript_Records::
	setvar VAR_FRONTIER_FACILITY, FRONTIER_FACILITY_ARCADE
	goto SinnohFrontier_EventScript_ShowRecords

SinnohFrontier_BattleArcadeLobby_EventScript_Clown::
	msgbox SinnohFrontier_BattleArcadeLobby_Text_Clown, MSGBOX_NPC
	end

SinnohFrontier_BattleArcadeLobby_EventScript_Wanderer::
	msgbox SinnohFrontier_BattleArcadeLobby_Text_Wanderer, MSGBOX_NPC
	end

SinnohFrontier_BattleArcadeLobby_EventScript_Guitarist::
	msgbox SinnohFrontier_BattleArcadeLobby_Text_Guitarist, MSGBOX_NPC
	end

SinnohFrontier_BattleArcadeLobby_EventScript_BattleGirl::
	msgbox SinnohFrontier_BattleArcadeLobby_Text_BattleGirl, MSGBOX_NPC
	end

SinnohFrontier_BattleArcadeLobby_EventScript_SchoolKid::
	msgbox SinnohFrontier_BattleArcadeLobby_Text_SchoolKid, MSGBOX_NPC
	end

SinnohFrontier_BattleArcadeLobby_Text_Clown:
	.string "Those who rule the game board reign at\n"
	.string "the Battle Arcade!\p"
	.string "It sounds sort of profound, but it’s\n"
	.string "actually no-kidding obvious!$"

SinnohFrontier_BattleArcadeLobby_Text_Wanderer:
	.string "The Brain has a peculiar fashion sense.\n"
	.string "She flits around oddly, too.\p"
	.string "Kind of like this. A little bump, a\n"
	.string "wiggle...$"

SinnohFrontier_BattleArcadeLobby_Text_Guitarist:
	.string "Don’t be awestruck watching the motion\n"
	.string "of the game board.\p"
	.string "If you don’t stop it in 30 seconds, it\n"
	.string "will stop by itself.$"

SinnohFrontier_BattleArcadeLobby_Text_BattleGirl:
	.string "Yikes, they can even start battles with\n"
	.string "the move Trick Room in effect?\p"
	.string "A strategy built around Speed could\n"
	.string "backfire right in your face!$"

SinnohFrontier_BattleArcadeLobby_Text_SchoolKid:
	.string "If the game board triggers a paralyzing\n"
	.string "event here, Ground types aren’t\p"
	.string "affected.$"
