SinnohFrontier_Outside_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SinnohFrontier_Outside_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, SinnohFrontier_Outside_OnFrame
	.byte 0

SinnohFrontier_Outside_OnTransition:
	setflag FLAG_SINNOH_FRONTIER_VISITED
	setvar VAR_TEMP_F, 1
	setflag FLAG_SN_NEW_FRONTIER_MAP
	end

SinnohFrontier_Outside_OnFrame:
	map_script_2 VAR_TEMP_F, 0, SinnohFrontier_Outside_EventScript_OldSave
	.2byte 0

@ OnTransition doesn't run when a save is continued. A save made on the smaller grounds of version 1.0 could be inside
@ a wall now, so that the player starts again from the entrance.
SinnohFrontier_Outside_EventScript_OldSave::
	setvar VAR_TEMP_F, 1
	goto_if_set FLAG_SN_NEW_FRONTIER_MAP, SinnohFrontier_Outside_EventScript_OldSaveEnd
	lockall
	warp MAP_SINNOH_FRONTIER_OUTSIDE, 40, 84
	waitstate
	releaseall
SinnohFrontier_Outside_EventScript_OldSaveEnd:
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

SinnohFrontier_Outside_EventScript_StallDrinks::
	lock
	faceplayer
	message SinnohFrontier_Outside_Text_StallDrinks
	waitmessage
	pokemart SinnohFrontier_Outside_StallDrinksItems
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
SinnohFrontier_Outside_StallDrinksItems:
	.2byte ITEM_FRESH_WATER
	.2byte ITEM_SODA_POP
	.2byte ITEM_LEMONADE
	.2byte ITEM_MOOMOO_MILK
	pokemartlistend

SinnohFrontier_Outside_Text_StallDrinks:
	.string "Fresh drinks! Your POKéMON will love\n"
	.string "them!$"

SinnohFrontier_Outside_EventScript_StallSweets::
	lock
	faceplayer
	message SinnohFrontier_Outside_Text_StallSweets
	waitmessage
	pokemart SinnohFrontier_Outside_StallSweetsItems
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
SinnohFrontier_Outside_StallSweetsItems:
	.2byte ITEM_LAVA_COOKIE
	.2byte ITEM_OLD_GATEAU
	.2byte ITEM_RAGE_CANDY_BAR
	.2byte ITEM_BERRY_JUICE
	pokemartlistend

SinnohFrontier_Outside_Text_StallSweets:
	.string "Sweets from every region! They cheer\n"
	.string "up every POKéMON!$"

SinnohFrontier_Outside_EventScript_StallBalls::
	lock
	faceplayer
	message SinnohFrontier_Outside_Text_StallBalls
	waitmessage
	pokemart SinnohFrontier_Outside_StallBallsItems
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
SinnohFrontier_Outside_StallBallsItems:
	.2byte ITEM_PREMIER_BALL
	.2byte ITEM_LUXURY_BALL
	.2byte ITEM_HEAL_BALL
	.2byte ITEM_QUICK_BALL
	.2byte ITEM_DUSK_BALL
	pokemartlistend

SinnohFrontier_Outside_Text_StallBalls:
	.string "Souvenirs of the Battle Frontier! Take\n"
	.string "a special Ball home!$"

SinnohFrontier_Outside_EventScript_StallBattle::
	lock
	faceplayer
	message SinnohFrontier_Outside_Text_StallBattle
	waitmessage
	pokemart SinnohFrontier_Outside_StallBattleItems
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
SinnohFrontier_Outside_StallBattleItems:
	.2byte ITEM_X_ATTACK
	.2byte ITEM_X_DEFENSE
	.2byte ITEM_X_SP_ATK
	.2byte ITEM_X_SP_DEF
	.2byte ITEM_X_SPEED
	.2byte ITEM_X_ACCURACY
	.2byte ITEM_DIRE_HIT
	.2byte ITEM_GUARD_SPEC
	pokemartlistend

SinnohFrontier_Outside_Text_StallBattle:
	.string "Everything a Trainer needs in the\n"
	.string "middle of a battle!$"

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

SinnohFrontier_Outside_EventScript_Idol::
	msgbox SinnohFrontier_Outside_Text_Idol, MSGBOX_NPC
	end

SinnohFrontier_Outside_EventScript_ExpertM::
	msgbox SinnohFrontier_Outside_Text_ExpertM, MSGBOX_NPC
	end

SinnohFrontier_Outside_EventScript_ExpertF::
	msgbox SinnohFrontier_Outside_Text_ExpertF, MSGBOX_NPC
	end

SinnohFrontier_Outside_EventScript_BlackBelt::
	msgbox SinnohFrontier_Outside_Text_BlackBelt, MSGBOX_NPC
	end

SinnohFrontier_Outside_EventScript_AceM::
	msgbox SinnohFrontier_Outside_Text_AceM, MSGBOX_NPC
	end

SinnohFrontier_Outside_EventScript_Ranger::
	msgbox SinnohFrontier_Outside_Text_Ranger, MSGBOX_NPC
	end

SinnohFrontier_Outside_EventScript_Socialite::
	msgbox SinnohFrontier_Outside_Text_Socialite, MSGBOX_NPC
	end

SinnohFrontier_Outside_EventScript_SchoolKid::
	msgbox SinnohFrontier_Outside_Text_SchoolKid, MSGBOX_NPC
	end

SinnohFrontier_Outside_EventScript_Pokefan::
	msgbox SinnohFrontier_Outside_Text_Pokefan, MSGBOX_NPC
	end

SinnohFrontier_Outside_EventScript_Parasol::
	msgbox SinnohFrontier_Outside_Text_Parasol, MSGBOX_NPC
	end

SinnohFrontier_Outside_EventScript_Dragon::
	msgbox SinnohFrontier_Outside_Text_Dragon, MSGBOX_NPC
	end

SinnohFrontier_Outside_EventScript_Policeman::
	msgbox SinnohFrontier_Outside_Text_Policeman, MSGBOX_NPC
	end

SinnohFrontier_Outside_EventScript_LittleGirl::
	msgbox SinnohFrontier_Outside_Text_LittleGirl, MSGBOX_NPC
	end

SinnohFrontier_Outside_EventScript_Artist::
	msgbox SinnohFrontier_Outside_Text_Artist, MSGBOX_NPC
	end

SinnohFrontier_Outside_EventScript_Twin::
	msgbox SinnohFrontier_Outside_Text_Twin, MSGBOX_NPC
	end

SinnohFrontier_Outside_EventScript_PokefanF::
	msgbox SinnohFrontier_Outside_Text_PokefanF, MSGBOX_NPC
	end

SinnohFrontier_Outside_EventScript_Cyclist::
	msgbox SinnohFrontier_Outside_Text_Cyclist, MSGBOX_NPC
	end

SinnohFrontier_Outside_EventScript_Worker::
	msgbox SinnohFrontier_Outside_Text_Worker, MSGBOX_NPC
	end

SinnohFrontier_Outside_EventScript_Scientist::
	msgbox SinnohFrontier_Outside_Text_Scientist, MSGBOX_NPC
	end

SinnohFrontier_Outside_EventScript_CourtA::
	msgbox SinnohFrontier_Outside_Text_CourtA, MSGBOX_NPC
	end

SinnohFrontier_Outside_EventScript_CourtB::
	msgbox SinnohFrontier_Outside_Text_CourtB, MSGBOX_NPC
	end

SinnohFrontier_Outside_EventScript_CourtJudge::
	msgbox SinnohFrontier_Outside_Text_CourtJudge, MSGBOX_NPC
	end

SinnohFrontier_Outside_EventScript_CourtC::
	msgbox SinnohFrontier_Outside_Text_CourtC, MSGBOX_NPC
	end

SinnohFrontier_Outside_EventScript_CourtD::
	msgbox SinnohFrontier_Outside_Text_CourtD, MSGBOX_NPC
	end

SinnohFrontier_Outside_Text_PokeKid:
	.string "All the facilities are around this\n"
	.string "plaza!\p"
	.string "The Tower is up there. The Hall and the\n"
	.string "Factory are at its sides, the Castle\p"
	.string "and the Arcade are to the south.$"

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
	.string "People expect so much from a maid.\n"
	.string "Cooking, cleaning, and laundry...\p"
	.string "Not to mention being good at training\n"
	.string "POKéMON!$"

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
	.string "you get.\p"
	.string "That deserves a song! La la la...$"

SinnohFrontier_Outside_Text_Idol:
	.string "I don’t think it’s good enough for an\n"
	.string "Idol to just be cute, sing, and dance.\p"
	.string "I should learn more about POKéMON so I\n"
	.string "can attract the Poke maniacs.$"

SinnohFrontier_Outside_Text_ExpertM:
	.string "Behind every POKéMON, there is a story.\n"
	.string "Isn’t that right, dear?$"

SinnohFrontier_Outside_Text_ExpertF:
	.string "Like a POKéMON and Trainer, we have\n"
	.string "been together for a long time. I will\p"
	.string "cherish the time we have, dearest.$"

SinnohFrontier_Outside_Text_BlackBelt:
	.string "What makes me the most happy being a\n"
	.string "Trainer?\p"
	.string "The fact that POKéMON will always be\n"
	.string "with me!$"

SinnohFrontier_Outside_Text_AceM:
	.string "I treat every battle as if it were my\n"
	.string "last. Going into battle willing to\p"
	.string "accept a loss? Unforgivable!\p"
	.string "But losing is also inevitable. A good\n"
	.string "Trainer learns from it.$"

SinnohFrontier_Outside_Text_Ranger:
	.string "The POKéMON’s type! The moves to be\n"
	.string "learned! The items to be held!\p"
	.string "If your aim is to be no. 1 here, you\n"
	.string "can’t overlook a single detail.$"

SinnohFrontier_Outside_Text_Socialite:
	.string "You know, when I lose, the first thing I\n"
	.string "do is look for who to blame.\p"
	.string "But I know I shouldn’t do that. I won’t\n"
	.string "get better unless I change.$"

SinnohFrontier_Outside_Text_SchoolKid:
	.string "At the Battle Factory, you have to\n"
	.string "keep winning with rental POKéMON. It’s\p"
	.string "a real test of your knowledge.\p"
	.string "It’s perfect for a student like me!$"

SinnohFrontier_Outside_Text_Pokefan:
	.string "The Battle Hall is where I want to be.\n"
	.string "Even the Magikarp I caught fishing has\p"
	.string "a shot at no. 1!$"

SinnohFrontier_Outside_Text_Parasol:
	.string "It is so nice to rest near this roof and\n"
	.string "listen to the music.$"

SinnohFrontier_Outside_Text_Dragon:
	.string "To be strong is to be weak. To be weak\n"
	.string "is to be strong. I was told that a long\p"
	.string "time ago.\p"
	.string "Not that I have any clue what it means.$"

SinnohFrontier_Outside_Text_Policeman:
	.string "Welcome to the Battle Frontier! Please\n"
	.string "do not swim in the pools.$"

SinnohFrontier_Outside_Text_LittleGirl:
	.string "These flowers smell so good! My\n"
	.string "POKéMON loves them, too.$"

SinnohFrontier_Outside_Text_Artist:
	.string "The canals, the statues, the dome of\n"
	.string "the Castle... I could paint this place\p"
	.string "for the rest of my life!$"

SinnohFrontier_Outside_Text_Twin:
	.string "Look, look! That Skitty wants to play\n"
	.string "with everyone!$"

SinnohFrontier_Outside_Text_PokefanF:
	.string "I come here every day with my little\n"
	.string "darlings. The fresh air is good for\p"
	.string "their fur!$"

SinnohFrontier_Outside_Text_Cyclist:
	.string "I have already gone around the park\n"
	.string "twenty times. It is huge!$"

SinnohFrontier_Outside_Text_Worker:
	.string "I made this model of the five\n"
	.string "facilities. It took me three months!$"

SinnohFrontier_Outside_Text_Scientist:
	.string "The rental POKéMON of the Battle\n"
	.string "Factory change every time. Thorton’s\p"
	.string "machine keeps the data of all of them.$"

SinnohFrontier_Outside_Text_CourtA:
	.string "Don’t distract me! We are practicing\n"
	.string "for the Battle Tower.$"

SinnohFrontier_Outside_Text_CourtB:
	.string "One more time! We will get it right!$"

SinnohFrontier_Outside_Text_CourtJudge:
	.string "I am the judge of this practice match.\n"
	.string "They have been going on for hours...$"

SinnohFrontier_Outside_Text_CourtC:
	.string "My POKéMON is small, but it has a lot of\n"
	.string "courage!$"

SinnohFrontier_Outside_Text_CourtD:
	.string "Whoever loses buys the lemonade!$"

SinnohFrontier_Outside_EventScript_MonLucario::
	lock
	playmoncry SPECIES_LUCARIO, CRY_MODE_NORMAL
	msgbox SinnohFrontier_Outside_Text_MonLucario, MSGBOX_DEFAULT
	waitmoncry
	release
	end

SinnohFrontier_Outside_Text_MonLucario:
	.string "Lucario: Grrar!\p"
	.string "It is concentrating on the battle.$"

SinnohFrontier_Outside_EventScript_MonInfernape::
	lock
	playmoncry SPECIES_INFERNAPE, CRY_MODE_NORMAL
	msgbox SinnohFrontier_Outside_Text_MonInfernape, MSGBOX_DEFAULT
	waitmoncry
	release
	end

SinnohFrontier_Outside_Text_MonInfernape:
	.string "Infernape: Kiaaah!\p"
	.string "It is burning with fighting spirit!$"

SinnohFrontier_Outside_EventScript_MonShinx::
	lock
	playmoncry SPECIES_SHINX, CRY_MODE_NORMAL
	msgbox SinnohFrontier_Outside_Text_MonShinx, MSGBOX_DEFAULT
	waitmoncry
	release
	end

SinnohFrontier_Outside_Text_MonShinx:
	.string "Shinx: Grrr!\p"
	.string "Its fur is crackling with sparks.$"

SinnohFrontier_Outside_EventScript_MonBuneary::
	lock
	playmoncry SPECIES_BUNEARY, CRY_MODE_NORMAL
	msgbox SinnohFrontier_Outside_Text_MonBuneary, MSGBOX_DEFAULT
	waitmoncry
	release
	end

SinnohFrontier_Outside_Text_MonBuneary:
	.string "Buneary: Bun buu!\p"
	.string "It is rolling up its ears, ready to\n"
	.string "strike.$"

SinnohFrontier_Outside_EventScript_MonPikachu::
	lock
	faceplayer
	playmoncry SPECIES_PIKACHU, CRY_MODE_NORMAL
	msgbox SinnohFrontier_Outside_Text_MonPikachu, MSGBOX_DEFAULT
	waitmoncry
	release
	end

SinnohFrontier_Outside_Text_MonPikachu:
	.string "Pikachu: Pika pika!$"

SinnohFrontier_Outside_EventScript_MonSkitty::
	lock
	faceplayer
	playmoncry SPECIES_SKITTY, CRY_MODE_NORMAL
	msgbox SinnohFrontier_Outside_Text_MonSkitty, MSGBOX_DEFAULT
	waitmoncry
	release
	end

SinnohFrontier_Outside_Text_MonSkitty:
	.string "Skitty: Mya myaan!$"

SinnohFrontier_Outside_EventScript_MonGrowlithe::
	lock
	playmoncry SPECIES_GROWLITHE, CRY_MODE_NORMAL
	msgbox SinnohFrontier_Outside_Text_MonGrowlithe, MSGBOX_DEFAULT
	waitmoncry
	release
	end

SinnohFrontier_Outside_Text_MonGrowlithe:
	.string "Growlithe: Gawou!\p"
	.string "It is guarding the entrance.$"

SinnohFrontier_Outside_EventScript_MonBidoof::
	lock
	faceplayer
	playmoncry SPECIES_BIDOOF, CRY_MODE_NORMAL
	msgbox SinnohFrontier_Outside_Text_MonBidoof, MSGBOX_DEFAULT
	waitmoncry
	release
	end

SinnohFrontier_Outside_Text_MonBidoof:
	.string "Bidoof: Bidoo!$"

SinnohFrontier_Outside_EventScript_MonRoselia::
	lock
	faceplayer
	playmoncry SPECIES_ROSELIA, CRY_MODE_NORMAL
	msgbox SinnohFrontier_Outside_Text_MonRoselia, MSGBOX_DEFAULT
	waitmoncry
	release
	end

SinnohFrontier_Outside_Text_MonRoselia:
	.string "Roselia: Rooose!$"

SinnohFrontier_Outside_EventScript_MonCombee::
	lock
	faceplayer
	playmoncry SPECIES_COMBEE, CRY_MODE_NORMAL
	msgbox SinnohFrontier_Outside_Text_MonCombee, MSGBOX_DEFAULT
	waitmoncry
	release
	end

SinnohFrontier_Outside_Text_MonCombee:
	.string "Combee: Bzzz!\p"
	.string "It is looking for honey among the\n"
	.string "flowers.$"

SinnohFrontier_Outside_EventScript_MonMachoke::
	lock
	playmoncry SPECIES_MACHOKE, CRY_MODE_NORMAL
	msgbox SinnohFrontier_Outside_Text_MonMachoke, MSGBOX_DEFAULT
	waitmoncry
	release
	end

SinnohFrontier_Outside_Text_MonMachoke:
	.string "Machoke: Maaachoke!\p"
	.string "It is helping to hold up the model.$"

SinnohFrontier_Outside_EventScript_MonChatot::
	lock
	playmoncry SPECIES_CHATOT, CRY_MODE_NORMAL
	msgbox SinnohFrontier_Outside_Text_MonChatot, MSGBOX_DEFAULT
	waitmoncry
	release
	end

SinnohFrontier_Outside_Text_MonChatot:
	.string "Chatot: Four facilities... no, five!\p"
	.string "It is singing along with the guitar.$"

SinnohFrontier_Outside_EventScript_MonGlameow::
	lock
	faceplayer
	playmoncry SPECIES_GLAMEOW, CRY_MODE_NORMAL
	msgbox SinnohFrontier_Outside_Text_MonGlameow, MSGBOX_DEFAULT
	waitmoncry
	release
	end

SinnohFrontier_Outside_Text_MonGlameow:
	.string "Glameow: Meowrr.\p"
	.string "It does not even look at you.$"

SinnohFrontier_Outside_EventScript_MonPachirisu::
	lock
	faceplayer
	playmoncry SPECIES_PACHIRISU, CRY_MODE_NORMAL
	msgbox SinnohFrontier_Outside_Text_MonPachirisu, MSGBOX_DEFAULT
	waitmoncry
	release
	end

SinnohFrontier_Outside_Text_MonPachirisu:
	.string "Pachirisu: Pachi!$"

SinnohFrontier_Outside_EventScript_MonSnorlax::
	lock
	playmoncry SPECIES_SNORLAX, CRY_MODE_NORMAL
	msgbox SinnohFrontier_Outside_Text_MonSnorlax, MSGBOX_DEFAULT
	waitmoncry
	release
	end

SinnohFrontier_Outside_Text_MonSnorlax:
	.string "Snorlax: Zzz... Zzz...\p"
	.string "It is sleeping on the lawn.$"

SinnohFrontier_Outside_EventScript_MonMimeJr::
	lock
	faceplayer
	playmoncry SPECIES_MIME_JR, CRY_MODE_NORMAL
	msgbox SinnohFrontier_Outside_Text_MonMimeJr, MSGBOX_DEFAULT
	waitmoncry
	release
	end

SinnohFrontier_Outside_Text_MonMimeJr:
	.string "Mime Jr.: Mimimi!\p"
	.string "It is copying the Clown.$"

SinnohFrontier_Outside_EventScript_MonPorygon::
	lock
	faceplayer
	playmoncry SPECIES_PORYGON2, CRY_MODE_NORMAL
	msgbox SinnohFrontier_Outside_Text_MonPorygon, MSGBOX_DEFAULT
	waitmoncry
	release
	end

SinnohFrontier_Outside_Text_MonPorygon:
	.string "Porygon2: Tck... tck...$"
