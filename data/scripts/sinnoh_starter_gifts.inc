@ Starters of the other regions: Blue, Lance and Professor Rowan give one each.

Sinnoh_EventScript_GiftKanto::
	dynmultichoice 0, 0, FALSE, 4, 0, DYN_MULTICHOICE_CB_NONE, Sinnoh_Text_Gift_Bulbasaur, Sinnoh_Text_Gift_Charmander, Sinnoh_Text_Gift_Squirtle, Sinnoh_Text_Gift_NotNow
	switch VAR_RESULT
	case 0, Sinnoh_EventScript_GiftKanto_0
	case 1, Sinnoh_EventScript_GiftKanto_1
	case 2, Sinnoh_EventScript_GiftKanto_2
	return

Sinnoh_EventScript_GiftKanto_0:
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_BULBASAUR
	goto Sinnoh_EventScript_GiftKanto_Give

Sinnoh_EventScript_GiftKanto_1:
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_CHARMANDER
	goto Sinnoh_EventScript_GiftKanto_Give

Sinnoh_EventScript_GiftKanto_2:
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_SQUIRTLE
	goto Sinnoh_EventScript_GiftKanto_Give

Sinnoh_EventScript_GiftKanto_Give:
	givemon VAR_TEMP_TRANSFERRED_SPECIES, 5
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Sinnoh_EventScript_Gift_NoRoom
	setflag FLAG_SN_GIFT_KANTO
	bufferspeciesname STR_VAR_2, VAR_TEMP_TRANSFERRED_SPECIES
	playfanfare MUS_OBTAIN_ITEM
	message Sinnoh_Text_Gift_Received
	waitfanfare
	waitmessage
	return

Sinnoh_EventScript_GiftJohto::
	dynmultichoice 0, 0, FALSE, 4, 0, DYN_MULTICHOICE_CB_NONE, Sinnoh_Text_Gift_Chikorita, Sinnoh_Text_Gift_Cyndaquil, Sinnoh_Text_Gift_Totodile, Sinnoh_Text_Gift_NotNow
	switch VAR_RESULT
	case 0, Sinnoh_EventScript_GiftJohto_0
	case 1, Sinnoh_EventScript_GiftJohto_1
	case 2, Sinnoh_EventScript_GiftJohto_2
	return

Sinnoh_EventScript_GiftJohto_0:
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_CHIKORITA
	goto Sinnoh_EventScript_GiftJohto_Give

Sinnoh_EventScript_GiftJohto_1:
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_CYNDAQUIL
	goto Sinnoh_EventScript_GiftJohto_Give

Sinnoh_EventScript_GiftJohto_2:
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_TOTODILE
	goto Sinnoh_EventScript_GiftJohto_Give

Sinnoh_EventScript_GiftJohto_Give:
	givemon VAR_TEMP_TRANSFERRED_SPECIES, 5
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Sinnoh_EventScript_Gift_NoRoom
	setflag FLAG_SN_GIFT_JOHTO
	bufferspeciesname STR_VAR_2, VAR_TEMP_TRANSFERRED_SPECIES
	playfanfare MUS_OBTAIN_ITEM
	message Sinnoh_Text_Gift_Received
	waitfanfare
	waitmessage
	return

Sinnoh_EventScript_GiftHoenn::
	dynmultichoice 0, 0, FALSE, 4, 0, DYN_MULTICHOICE_CB_NONE, Sinnoh_Text_Gift_Treecko, Sinnoh_Text_Gift_Torchic, Sinnoh_Text_Gift_Mudkip, Sinnoh_Text_Gift_NotNow
	switch VAR_RESULT
	case 0, Sinnoh_EventScript_GiftHoenn_0
	case 1, Sinnoh_EventScript_GiftHoenn_1
	case 2, Sinnoh_EventScript_GiftHoenn_2
	return

Sinnoh_EventScript_GiftHoenn_0:
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_TREECKO
	goto Sinnoh_EventScript_GiftHoenn_Give

Sinnoh_EventScript_GiftHoenn_1:
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_TORCHIC
	goto Sinnoh_EventScript_GiftHoenn_Give

Sinnoh_EventScript_GiftHoenn_2:
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_MUDKIP
	goto Sinnoh_EventScript_GiftHoenn_Give

Sinnoh_EventScript_GiftHoenn_Give:
	givemon VAR_TEMP_TRANSFERRED_SPECIES, 5
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Sinnoh_EventScript_Gift_NoRoom
	setflag FLAG_SN_GIFT_HOENN
	bufferspeciesname STR_VAR_2, VAR_TEMP_TRANSFERRED_SPECIES
	playfanfare MUS_OBTAIN_ITEM
	message Sinnoh_Text_Gift_Received
	waitfanfare
	waitmessage
	return

Sinnoh_EventScript_Gift_NoRoom:
	msgbox gText_NoMoreRoomForPokemon, MSGBOX_DEFAULT
	return

Sinnoh_Text_Gift_Received:
	.string "{PLAYER} received {STR_VAR_2}!$"

Sinnoh_Text_Gift_NotNow:
	.string "Not now$"

Sinnoh_Text_Gift_Bulbasaur:
	.string "BULBASAUR$"

Sinnoh_Text_Gift_Charmander:
	.string "CHARMANDER$"

Sinnoh_Text_Gift_Squirtle:
	.string "SQUIRTLE$"

Sinnoh_Text_Gift_Chikorita:
	.string "CHIKORITA$"

Sinnoh_Text_Gift_Cyndaquil:
	.string "CYNDAQUIL$"

Sinnoh_Text_Gift_Totodile:
	.string "TOTODILE$"

Sinnoh_Text_Gift_Treecko:
	.string "TREECKO$"

Sinnoh_Text_Gift_Torchic:
	.string "TORCHIC$"

Sinnoh_Text_Gift_Mudkip:
	.string "MUDKIP$"
