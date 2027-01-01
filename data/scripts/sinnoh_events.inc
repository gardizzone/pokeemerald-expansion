@ Ticket islands, mythical Pokémon and the prize for the complete Pokédex
Sinnoh_EventScript_LegendVis_LATIAS::
	setflag FLAG_TEMP_1C
	goto_if_set FLAG_SN_DONE_LATIAS, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_1C
	return

Sinnoh_EventScript_Legend_LATIAS::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_LATIAS, CRY_MODE_ENCOUNTER
	msgbox Sinnoh_Text_Legend_LATIAS, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	setwildbattle SPECIES_LATIAS, 50
	setvar VAR_0x8009, SPECIES_LATIAS
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, Sinnoh_EventScript_LegendLeft_LATIAS
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, Sinnoh_EventScript_LegendLeft_LATIAS
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Sinnoh_EventScript_LegendLeft_LATIAS_Beaten
	setflag FLAG_SN_DONE_LATIAS
	setflag FLAG_TEMP_1C
	goto Common_EventScript_RemoveStaticPokemon

Sinnoh_EventScript_LegendLeft_LATIAS_Beaten:
	@ it comes back, as in Platinum
	setflag FLAG_TEMP_1C
	goto Common_EventScript_RemoveStaticPokemon

Sinnoh_EventScript_LegendLeft_LATIAS:
	setvar VAR_0x8004, SPECIES_LATIAS
	goto Common_EventScript_LegendaryFlewAway

Sinnoh_Text_Legend_LATIAS:
	.string "Latias: Hyaaah!$"

Sinnoh_EventScript_LegendVis_LATIOS::
	setflag FLAG_TEMP_1D
	goto_if_set FLAG_SN_DONE_LATIOS, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_1D
	return

Sinnoh_EventScript_Legend_LATIOS::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_LATIOS, CRY_MODE_ENCOUNTER
	msgbox Sinnoh_Text_Legend_LATIOS, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	setwildbattle SPECIES_LATIOS, 50
	setvar VAR_0x8009, SPECIES_LATIOS
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, Sinnoh_EventScript_LegendLeft_LATIOS
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, Sinnoh_EventScript_LegendLeft_LATIOS
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Sinnoh_EventScript_LegendLeft_LATIOS_Beaten
	setflag FLAG_SN_DONE_LATIOS
	setflag FLAG_TEMP_1D
	goto Common_EventScript_RemoveStaticPokemon

Sinnoh_EventScript_LegendLeft_LATIOS_Beaten:
	@ it comes back, as in Platinum
	setflag FLAG_TEMP_1D
	goto Common_EventScript_RemoveStaticPokemon

Sinnoh_EventScript_LegendLeft_LATIOS:
	setvar VAR_0x8004, SPECIES_LATIOS
	goto Common_EventScript_LegendaryFlewAway

Sinnoh_Text_Legend_LATIOS:
	.string "Latios: Kyaaah!$"

Sinnoh_EventScript_ForestRock::
	checkitem ITEM_GS_BALL
	goto_if_eq VAR_RESULT, FALSE, EternaForest_EventScript_SNMossRock_Plain
	goto_if_set FLAG_SN_DONE_CELEBI, EternaForest_EventScript_SNMossRock_Plain
	goto Sinnoh_EventScript_Legend_CELEBI

Sinnoh_EventScript_Legend_CELEBI::
	lock
	msgbox Sinnoh_Text_GSBallReacts, MSGBOX_DEFAULT
	closemessage
	playse SE_SHINY
	delay 60
	fadescreen FADE_TO_WHITE
	addobject LOCALID_SN_CELEBI
	delay 30
	fadescreen FADE_FROM_WHITE
	setvar VAR_LAST_TALKED, LOCALID_SN_CELEBI
	waitse
	playmoncry SPECIES_CELEBI, CRY_MODE_ENCOUNTER
	msgbox Sinnoh_Text_Legend_CELEBI, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	setwildbattle SPECIES_CELEBI, 50
	setvar VAR_0x8009, SPECIES_CELEBI
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, Sinnoh_EventScript_LegendLeft_CELEBI
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, Sinnoh_EventScript_LegendLeft_CELEBI
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Sinnoh_EventScript_LegendLeft_CELEBI_Beaten
	setflag FLAG_SN_DONE_CELEBI
	setflag FLAG_TEMP_1D
	goto Common_EventScript_RemoveStaticPokemon

Sinnoh_EventScript_LegendLeft_CELEBI_Beaten:
	@ it comes back, as in Platinum
	setflag FLAG_TEMP_1D
	goto Common_EventScript_RemoveStaticPokemon

Sinnoh_EventScript_LegendLeft_CELEBI:
	setvar VAR_0x8004, SPECIES_CELEBI
	goto Common_EventScript_LegendaryFlewAway

Sinnoh_Text_Legend_CELEBI:
	.string "Celebi: Biii!$"


Sinnoh_Text_GSBallReacts:
	.string "The GS BALL is trembling...\p"
	.string "A warm light spreads from the moss on\n"
	.string "the rock, and the whole forest falls\p"
	.string "silent.$"

Sinnoh_EventScript_Meteorite::
	goto_if_set FLAG_SN_DONE_JIRACHI, Sinnoh_EventScript_MeteoritePlain
	setvar VAR_0x8004, SPECIES_DEOXYS
	specialvar VAR_RESULT, SinnohIsSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, Sinnoh_EventScript_MeteoritePlain
	goto Sinnoh_EventScript_Legend_JIRACHI

Sinnoh_EventScript_MeteoritePlain::
	msgbox Sinnoh_Text_Meteorite, MSGBOX_SIGN
	end

Sinnoh_EventScript_NoWish::
	release
	end

Sinnoh_EventScript_Legend_JIRACHI::
	lock
	msgbox Sinnoh_Text_WishPaper, MSGBOX_DEFAULT
	msgbox Sinnoh_Text_MakeAWish, MSGBOX_YESNO
	closemessage
	goto_if_eq VAR_RESULT, NO, Sinnoh_EventScript_NoWish
	playse SE_SHINY
	delay 60
	fadescreen FADE_TO_WHITE
	addobject LOCALID_SN_JIRACHI
	delay 30
	fadescreen FADE_FROM_WHITE
	setvar VAR_LAST_TALKED, LOCALID_SN_JIRACHI
	waitse
	playmoncry SPECIES_JIRACHI, CRY_MODE_ENCOUNTER
	msgbox Sinnoh_Text_Legend_JIRACHI, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	setwildbattle SPECIES_JIRACHI, 50
	setvar VAR_0x8009, SPECIES_JIRACHI
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, Sinnoh_EventScript_LegendLeft_JIRACHI
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, Sinnoh_EventScript_LegendLeft_JIRACHI
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Sinnoh_EventScript_LegendLeft_JIRACHI_Beaten
	setflag FLAG_SN_DONE_JIRACHI
	setflag FLAG_TEMP_1D
	goto Common_EventScript_RemoveStaticPokemon

Sinnoh_EventScript_LegendLeft_JIRACHI_Beaten:
	@ it comes back, as in Platinum
	setflag FLAG_TEMP_1D
	goto Common_EventScript_RemoveStaticPokemon

Sinnoh_EventScript_LegendLeft_JIRACHI:
	setvar VAR_0x8004, SPECIES_JIRACHI
	goto Common_EventScript_LegendaryFlewAway

Sinnoh_Text_Legend_JIRACHI:
	.string "Jirachi: Shalala!$"


Sinnoh_Text_Meteorite:
	.string "It’s a meteorite that fell on Veilstone\n"
	.string "long, long ago.$"

Sinnoh_Text_WishPaper:
	.string "There is a slip of paper tucked under\n"
	.string "the meteorite. Something is written on\p"
	.string "it, in a child’s hand:\p"
	.string "I wish somebody would wake up and play\n"
	.string "with me.$"

Sinnoh_Text_MakeAWish:
	.string "There is room for one more line. Write\n"
	.string "down a wish of your own?$"

Sinnoh_EventScript_MeteoriteKeeper::
	lock
	faceplayer
	goto_if_unset FLAG_SYS_NATIONAL_DEX, Sinnoh_EventScript_MeteoriteKeeperPlain
	goto_if_unset FLAG_SN_AURORA_TICKET, Sinnoh_EventScript_GiveAuroraTicket
	goto_if_set FLAG_SN_DONE_JIRACHI, Sinnoh_EventScript_MeteoriteKeeperPlain
	setvar VAR_0x8004, SPECIES_DEOXYS
	specialvar VAR_RESULT, SinnohIsSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, Sinnoh_EventScript_MeteoriteKeeperPlain
	msgbox Sinnoh_Text_KeeperWish, MSGBOX_DEFAULT
	release
	end

Sinnoh_EventScript_MeteoriteKeeperPlain::
	msgbox Sinnoh_Text_Keeper, MSGBOX_DEFAULT
	release
	end

Sinnoh_EventScript_GiveAuroraTicket::
	msgbox Sinnoh_EventScript_GiveAuroraTicket_T0, MSGBOX_DEFAULT
	msgbox Sinnoh_EventScript_GiveAuroraTicket_T1, MSGBOX_DEFAULT
	giveitem ITEM_AURORA_TICKET
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_SN_AURORA_TICKET
	msgbox Sinnoh_EventScript_GiveAuroraTicket_A0, MSGBOX_DEFAULT
	release
	end

Sinnoh_EventScript_GiveAuroraTicket_T0:
	.string "The stones in this square fell from the\n"
	.string "sky. Our instruments say that one of\p"
	.string "them is still humming.\p"
	.string "I traced the signal. Something answers\n"
	.string "it, from a triangular island far out at\p"
	.string "sea.$"

Sinnoh_EventScript_GiveAuroraTicket_T1:
	.string "You are the Champion, right? Then you’ll\n"
	.string "come back in one piece. Please, go and\p"
	.string "see what’s there!$"

Sinnoh_EventScript_GiveAuroraTicket_A0:
	.string "The sailor in Canalave City knows every\n"
	.string "sea lane. Show him that ticket.$"

Sinnoh_Text_Keeper:
	.string "I look after these meteorites. When it\n"
	.string "rains, I hold an umbrella over them.\p"
	.string "They’ve come such a long way, after all.$"

Sinnoh_Text_KeeperWish:
	.string "So that was what they were calling to!\n"
	.string "Since you came back, the stones have\p"
	.string "been warm to the touch.\p"
	.string "And last night somebody left a slip of\n"
	.string "paper under the one on the right...$"

Sinnoh_EventScript_LibraryKeeper::
	goto_if_set FLAG_SN_MYSTIC_TICKET, Common_EventScript_NopReturn
	setvar VAR_0x8004, SPECIES_RAIKOU
	specialvar VAR_RESULT, SinnohIsSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	setvar VAR_0x8004, SPECIES_ENTEI
	specialvar VAR_RESULT, SinnohIsSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	setvar VAR_0x8004, SPECIES_SUICUNE
	specialvar VAR_RESULT, SinnohIsSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	goto Sinnoh_EventScript_GiveMysticTicket

Sinnoh_EventScript_GiveMysticTicket::
	msgbox Sinnoh_EventScript_GiveMysticTicket_T0, MSGBOX_DEFAULT
	msgbox Sinnoh_EventScript_GiveMysticTicket_T1, MSGBOX_DEFAULT
	giveitem ITEM_MYSTIC_TICKET
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_SN_MYSTIC_TICKET
	msgbox Sinnoh_EventScript_GiveMysticTicket_A0, MSGBOX_DEFAULT
	release
	end

Sinnoh_EventScript_GiveMysticTicket_T0:
	.string "RAIKOU, ENTEI and SUICUNE... You have\n"
	.string "really caught all three?\p"
	.string "Then listen. This book from Johto says\n"
	.string "that a rainbow bird gave them life, and\p"
	.string "that a silver one sleeps under the sea.$"

Sinnoh_EventScript_GiveMysticTicket_T1:
	.string "This was between the pages, like a\n"
	.string "bookmark. I think it was waiting for\p"
	.string "you.$"

Sinnoh_EventScript_GiveMysticTicket_A0:
	.string "NAVEL ROCK is very far from here, but\n"
	.string "there is a sailor at the pier of this\p"
	.string "city who loves long trips.$"

Sinnoh_EventScript_LanceEon::
	msgbox Sinnoh_EventScript_LanceEon_T0, MSGBOX_DEFAULT
	msgbox Sinnoh_EventScript_LanceEon_T1, MSGBOX_DEFAULT
	giveitem ITEM_EON_TICKET
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_SN_EON_TICKET
	msgbox Sinnoh_EventScript_LanceEon_A0, MSGBOX_DEFAULT
	return

Sinnoh_EventScript_LanceEon_T0:
	.string "Lance: One more thing. Giovanni’s\n"
	.string "people had maps of a small island in the\p"
	.string "south, where two Dragons live.\p"
	.string "They’re brother and sister, and they\n"
	.string "hide from anyone with a dark heart.$"

Sinnoh_EventScript_LanceEon_T1:
	.string "I could go myself. But I’d rather they\n"
	.string "met you. Take this ticket.$"

Sinnoh_EventScript_LanceEon_A0:
	.string "Lance: The ship leaves from Canalave\n"
	.string "City. Be gentle with them.$"

Sinnoh_EventScript_LanceTickets::
	call_if_unset FLAG_SN_EON_TICKET, Sinnoh_EventScript_LanceEon
	goto_if_set FLAG_SN_GS_BALL, Common_EventScript_NopReturn
	setvar VAR_0x8004, SPECIES_LATIAS
	specialvar VAR_RESULT, SinnohIsSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	setvar VAR_0x8004, SPECIES_LATIOS
	specialvar VAR_RESULT, SinnohIsSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	goto Sinnoh_EventScript_LanceGSBall

Sinnoh_EventScript_LanceGSBall::
	msgbox Sinnoh_EventScript_LanceGSBall_T0, MSGBOX_DEFAULT
	msgbox Sinnoh_EventScript_LanceGSBall_T1, MSGBOX_DEFAULT
	giveitem ITEM_GS_BALL
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_SN_GS_BALL
	msgbox Sinnoh_EventScript_LanceGSBall_A0, MSGBOX_DEFAULT
	return

Sinnoh_EventScript_LanceGSBall_T0:
	.string "Lance: LATIAS and LATIOS travel with\n"
	.string "you now? Then I was right about you.$"

Sinnoh_EventScript_LanceGSBall_T1:
	.string "This BALL comes from a shrine in Ilex\n"
	.string "Forest, in Johto. It can’t catch\p"
	.string "anything. The old people say it calls\n"
	.string "the voice of the forest.$"

Sinnoh_EventScript_LanceGSBall_A0:
	.string "Lance: Sinnoh has a very old forest\n"
	.string "too, near Eterna City. Try showing it to\p"
	.string "the moss rock there.$"

Sinnoh_EventScript_OldSeaMap::
	lock
	msgbox Sinnoh_Text_CharonNotes, MSGBOX_DEFAULT
	giveitem ITEM_OLD_SEA_MAP
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_SN_OLD_SEA_MAP
	msgbox Sinnoh_Text_CharonNotes2, MSGBOX_DEFAULT
	closemessage
	removeobject VAR_LAST_TALKED
	release
	end

Sinnoh_Text_CharonNotes:
	.string "It’s a folder that Charon left behind.\n"
	.string "There are pages and pages about the\p"
	.string "ancestor of all POKéMON, bought from a\n"
	.string "laboratory in Kanto.\p"
	.string "Between them there is an old map...$"

Sinnoh_Text_CharonNotes2:
	.string "A faraway island is marked in the\n"
	.string "corner. Next to it, somebody wrote:\p"
	.string "It only wants to play.$"

Sinnoh_EventScript_ManaphyEgg::
	goto_if_set FLAG_SN_MANAPHY_EGG, Common_EventScript_NopReturn
	msgbox Sinnoh_Text_Egg1, MSGBOX_DEFAULT
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, Sinnoh_EventScript_ManaphyEggFull
	giveegg SPECIES_MANAPHY
	setflag FLAG_SN_MANAPHY_EGG
	playfanfare MUS_OBTAIN_ITEM
	message Sinnoh_Text_Egg2
	waitfanfare
	waitmessage
	msgbox Sinnoh_Text_Egg3, MSGBOX_DEFAULT
	return

Sinnoh_EventScript_ManaphyEggFull::
	msgbox Sinnoh_Text_EggFull, MSGBOX_DEFAULT
	return

Sinnoh_Text_Egg1:
	.string "Eldritch: My boy is well again, thanks to\n"
	.string "you, and I’ve got something for you.\p"
	.string "I was sailing off Route 223 at night\n"
	.string "when the sea began to glow. This EGG\p"
	.string "was floating in the middle of the light!$"

Sinnoh_Text_Egg2:
	.string "{PLAYER} received the shining EGG.$"

Sinnoh_Text_Egg3:
	.string "Eldritch: Whatever hatches from it will\n"
	.string "love the sea, that’s for sure.$"

Sinnoh_Text_EggFull:
	.string "But your team is full. Make some room\n"
	.string "and come back, I’ll keep it warm!$"

Sinnoh_EventScript_CynthiaFlute::
	msgbox Sinnoh_EventScript_CynthiaFlute_T0, MSGBOX_DEFAULT
	msgbox Sinnoh_EventScript_CynthiaFlute_T1, MSGBOX_DEFAULT
	msgbox Sinnoh_EventScript_CynthiaFlute_T2, MSGBOX_DEFAULT
	giveitem ITEM_AZURE_FLUTE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_SN_AZURE_FLUTE
	msgbox Sinnoh_EventScript_CynthiaFlute_A0, MSGBOX_DEFAULT
	closemessage
	sn_walkto LOCALID_SN_CEL_CYNTHIA, 18, 13, SN_SPEED_NORMAL, 0, 0, 0
	waitmovement LOCALID_SN_CEL_CYNTHIA
	removeobject LOCALID_SN_CEL_CYNTHIA
	setflag FLAG_SN_HIDE_CEL_CYNTHIA
	release
	end

Sinnoh_EventScript_CynthiaFlute_T0:
	.string "Cynthia: {PLAYER}! I was hoping you’d\n"
	.string "come. DIALGA, PALKIA, GIRATINA... time,\p"
	.string "space, and what lies behind them.\n"
	.string "You’ve met all three.$"

Sinnoh_EventScript_CynthiaFlute_T1:
	.string "My grandmother’s oldest story says\n"
	.string "that they had a parent, and that the\p"
	.string "parent sleeps in a hall above the SPEAR\n"
	.string "PILLAR.\p"
	.string "This flute has been in our family for\n"
	.string "longer than anyone remembers. No one\p"
	.string "has ever heard a sound from it.$"

Sinnoh_EventScript_CynthiaFlute_T2:
	.string "I think it was waiting for somebody\n"
	.string "they all trust.$"

Sinnoh_EventScript_CynthiaFlute_A0:
	.string "Cynthia: Play it at the SPEAR PILLAR.\n"
	.string "And afterwards, tell me everything!$"

Sinnoh_EventScript_CynthiaFluteVis::
	goto_if_set FLAG_SN_AZURE_FLUTE, Common_EventScript_NopReturn
	goto_if_unset FLAG_SYS_GAME_CLEAR, Common_EventScript_NopReturn
	setvar VAR_0x8004, SPECIES_DIALGA
	specialvar VAR_RESULT, SinnohIsSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	setvar VAR_0x8004, SPECIES_PALKIA
	specialvar VAR_RESULT, SinnohIsSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	setvar VAR_0x8004, SPECIES_GIRATINA
	specialvar VAR_RESULT, SinnohIsSpeciesCaught
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	clearflag FLAG_SN_HIDE_CEL_CYNTHIA
	return

Sinnoh_EventScript_PlayFlute::
	lockall
	setvar VAR_TEMP_E, 1
	checkitem ITEM_AZURE_FLUTE
	goto_if_eq VAR_RESULT, FALSE, Sinnoh_EventScript_PlayFluteEnd
	goto_if_set FLAG_SN_DONE_ARCEUS, Sinnoh_EventScript_PlayFluteEnd
	msgbox Sinnoh_Text_PlayFlute, MSGBOX_YESNO
	closemessage
	goto_if_eq VAR_RESULT, NO, Sinnoh_EventScript_PlayFluteEnd
	savebgm MUS_NONE
	playbgm MUS_DP_AZURE_FLUTE, FALSE
	delay 240
	delay 120
	msgbox Sinnoh_Text_Stairs, MSGBOX_DEFAULT
	closemessage
	playse SE_SHINY
	fadescreenspeed FADE_TO_WHITE, 4
	warpwhitefade MAP_HALL_OF_ORIGIN, 8, 29
	waitstate
Sinnoh_EventScript_PlayFluteEnd::
	releaseall
	end

Sinnoh_Text_PlayFlute:
	.string "The AZURE FLUTE feels warm. Play it?$"

Sinnoh_Text_Stairs:
	.string "The sound climbs far above the pillars.\n"
	.string "Steps of light answer it, one by one!$"

Sinnoh_EventScript_CheckDexPrize::
	goto_if_set FLAG_SN_DEX_PRIZE, Common_EventScript_NopReturn
	specialvar VAR_RESULT, SinnohIsDexComplete
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	goto LittlerootTown_ProfessorBirchsLab_EventScript_KDexPrize

@ Saves made after the credits of the first versions woke the player in the Hoenn town: bring them back to Twinleaf Town
Sinnoh_EventScript_ReturnToTwinleaf::
	lockall
	setvar VAR_TEMP_F, 1
	setrespawn HEAL_LOCATION_TWINLEAF_TOWN
	warp MAP_TWINLEAF_TOWN_MAIN_HOUSE_2F, 4, 4
	waitstate
	releaseall
	end

@ In the first versions the Pokémon Center of the Battle Frontier sent the player to Emerald's Battle Frontier after a
@ defeat or Teleport: bring them back to the one of Sinnoh
Sinnoh_EventScript_ReturnToFrontier::
	lockall
	setvar VAR_TEMP_F, 1
	setrespawn HEAL_LOCATION_BATTLE_FRONTIER_OUTSIDE_EAST
	warp MAP_SINNOH_FRONTIER_OUTSIDE, 24, 66
	waitstate
	releaseall
	end

@ The wall clock of the Pokémon Centers: it shows the time and lets the player change it.
Sinnoh_EventScript_CenterClock::
	lockall
	callnative BufferWallClockTime
	msgbox Sinnoh_Text_CenterClock, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Sinnoh_EventScript_CenterClockEnd
	closemessage
	fadescreen FADE_TO_BLACK
	special StartWallClock
	callnative BufferWallClockTime
	msgbox Sinnoh_Text_CenterClockSet, MSGBOX_DEFAULT
Sinnoh_EventScript_CenterClockEnd:
	closemessage
	releaseall
	end

Sinnoh_Text_CenterClock:
	.string "The clock says it's {STR_VAR_1}.\p"
	.string "Would you like to change the time?$"

Sinnoh_Text_CenterClockSet:
	.string "The clock now says {STR_VAR_1}.$"
