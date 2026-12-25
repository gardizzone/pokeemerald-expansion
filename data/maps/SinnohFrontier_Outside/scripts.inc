SinnohFrontier_Outside_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SinnohFrontier_Outside_OnTransition
	.byte 0

SinnohFrontier_Outside_OnTransition:
	setflag FLAG_SINNOH_FRONTIER_VISITED
	end

SinnohFrontier_Outside_EventScript_SignHall::
	msgbox SinnohFrontier_Outside_Text_SignHall, MSGBOX_SIGN
	end

SinnohFrontier_Outside_Text_SignHall:
	.string "BATTLE HALL\p"
	.string "Show how bright your favorite POKéMON\n"
	.string "can shine!$"

SinnohFrontier_Outside_EventScript_SignTower::
	msgbox SinnohFrontier_Outside_Text_SignTower, MSGBOX_SIGN
	end

SinnohFrontier_Outside_Text_SignTower:
	.string "BATTLE TOWER\p"
	.string "Keep the win streak as the toughest\n"
	.string "Trainer!$"

SinnohFrontier_Outside_EventScript_SignFactory::
	msgbox SinnohFrontier_Outside_Text_SignFactory, MSGBOX_SIGN
	end

SinnohFrontier_Outside_Text_SignFactory:
	.string "BATTLE FACTORY\p"
	.string "Aim to be the wisest Trainer by using\n"
	.string "rental POKéMON!$"

SinnohFrontier_Outside_EventScript_SignCastle::
	msgbox SinnohFrontier_Outside_Text_SignCastle, MSGBOX_SIGN
	end

SinnohFrontier_Outside_Text_SignCastle:
	.string "BATTLE CASTLE\p"
	.string "Manage your Castle Points well to keep\n"
	.string "winning!$"

SinnohFrontier_Outside_EventScript_SignArcade::
	msgbox SinnohFrontier_Outside_Text_SignArcade, MSGBOX_SIGN
	end

SinnohFrontier_Outside_Text_SignArcade:
	.string "BATTLE ARCADE\p"
	.string "Let the game board decide your fate!$"

SinnohFrontier_Outside_EventScript_SignExchange::
	msgbox SinnohFrontier_Outside_Text_SignExchange, MSGBOX_SIGN
	end

SinnohFrontier_Outside_Text_SignExchange:
	.string "EXCHANGE SERVICE CORNER\p"
	.string "Trade your Battle Points for splendid\n"
	.string "prizes!$"

SinnohFrontier_Outside_EventScript_SignTraining::
	msgbox SinnohFrontier_Outside_Text_SignTraining, MSGBOX_SIGN
	end

SinnohFrontier_Outside_Text_SignTraining:
	.string "EV TRAINING DOJO\p"
	.string "Raise your POKéMON the quick and easy\n"
	.string "way!$"

SinnohFrontier_Outside_EventScript_PokeKid::
	msgbox SinnohFrontier_Outside_Text_PokeKid, MSGBOX_NPC
	end

SinnohFrontier_Outside_EventScript_Collector::
	msgbox SinnohFrontier_Outside_Text_Collector, MSGBOX_NPC
	end

SinnohFrontier_Outside_EventScript_AceTrainerF::
	msgbox SinnohFrontier_Outside_Text_AceTrainerF, MSGBOX_NPC
	end

SinnohFrontier_Outside_EventScript_BattleGirl::
	msgbox SinnohFrontier_Outside_Text_BattleGirl, MSGBOX_NPC
	end

SinnohFrontier_Outside_EventScript_RichBoy::
	msgbox SinnohFrontier_Outside_Text_RichBoy, MSGBOX_NPC
	end

SinnohFrontier_Outside_EventScript_Clown::
	msgbox SinnohFrontier_Outside_Text_Clown, MSGBOX_NPC
	end

SinnohFrontier_Outside_EventScript_Maid::
	msgbox SinnohFrontier_Outside_Text_Maid, MSGBOX_NPC
	end

SinnohFrontier_Outside_EventScript_Beauty::
	msgbox SinnohFrontier_Outside_Text_Beauty, MSGBOX_NPC
	end

SinnohFrontier_Outside_EventScript_Hiker::
	msgbox SinnohFrontier_Outside_Text_Hiker, MSGBOX_NPC
	end

SinnohFrontier_Outside_EventScript_Guitarist::
	msgbox SinnohFrontier_Outside_Text_Guitarist, MSGBOX_NPC
	end

SinnohFrontier_Outside_Text_PokeKid:
	.string "All the facilities are around this\n"
	.string "plaza!\p"
	.string "The Tower is up the stairs, between the\n"
	.string "Hall and the Factory. The Castle and\p"
	.string "the Arcade are down here.$"

SinnohFrontier_Outside_Text_Collector:
	.string "The Frontier Brains are waiting for\n"
	.string "those who keep a long win streak.\p"
	.string "Palmer, Thorton, Argenta, Darach and\n"
	.string "Dahlia. Can you beat all five?$"

SinnohFrontier_Outside_Text_AceTrainerF:
	.string "POKéMON above Lv. 50 are lowered to Lv.\n"
	.string "50 in all the facilities. They go back to\p"
	.string "normal when you leave.\p"
	.string "So everybody has an even chance here!$"

SinnohFrontier_Outside_Text_BattleGirl:
	.string "The dojo over there is great! Every\n"
	.string "opponent of a Trainer gives three\p"
	.string "effort points for the same stat.\p"
	.string "You can also buy the Berries that lower\n"
	.string "them if you change your mind.$"

SinnohFrontier_Outside_Text_RichBoy:
	.string "I exchange my Battle Points only for\n"
	.string "the best items. Quality first!$"

SinnohFrontier_Outside_Text_Clown:
	.string "Step right up! The Battle Arcade is full\n"
	.string "of surprises!$"

SinnohFrontier_Outside_Text_Maid:
	.string "Lady Caitlin’s castle is so elegant... I\n"
	.string "wish I could work there.$"

SinnohFrontier_Outside_Text_Beauty:
	.string "I saw a Trainer win 170 battles in a row\n"
	.string "at the Battle Hall with only one\p"
	.string "POKéMON!$"

SinnohFrontier_Outside_Text_Hiker:
	.string "Battle Tower... Its height is a symbol\n"
	.string "of its challenge to Trainers.$"

SinnohFrontier_Outside_Text_Guitarist:
	.string "You get Battle Points when you finish a\n"
	.string "round. The longer the streak, the more\p"
	.string "you get.$"
