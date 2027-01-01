@ Legendary Pokémon of the Pokédex plan. A defeated one comes back after the next League victory
@ (SinnohReviveLegendaries); one that is only left alone comes back when the map is entered again.
Sinnoh_EventScript_LegendVis_ARTICUNO::
	setflag FLAG_TEMP_1C
	goto_if_set FLAG_SN_DONE_ARTICUNO, Sinnoh_EventScript_LegendVis_ARTICUNO_End
	goto_if_lt VAR_SN_K_BIRDS, 1, Sinnoh_EventScript_LegendVis_ARTICUNO_End
	clearflag FLAG_TEMP_1C
Sinnoh_EventScript_LegendVis_ARTICUNO_End:
	return

Sinnoh_EventScript_Legend_ARTICUNO::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_ARTICUNO, CRY_MODE_ENCOUNTER
	msgbox Sinnoh_Text_Legend_ARTICUNO, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	setwildbattle SPECIES_ARTICUNO, 50
	setvar VAR_0x8009, SPECIES_ARTICUNO
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, Sinnoh_EventScript_LegendLeft_ARTICUNO
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, Sinnoh_EventScript_LegendLeft_ARTICUNO
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Sinnoh_EventScript_LegendLeft_ARTICUNO_Beaten
	setflag FLAG_SN_DONE_ARTICUNO
	setflag FLAG_TEMP_1C
	goto Common_EventScript_RemoveStaticPokemon

Sinnoh_EventScript_LegendLeft_ARTICUNO_Beaten:
	@ it comes back, as in Platinum
	setflag FLAG_TEMP_1C
	goto Common_EventScript_RemoveStaticPokemon

Sinnoh_EventScript_LegendLeft_ARTICUNO:
	setvar VAR_0x8004, SPECIES_ARTICUNO
	goto Common_EventScript_LegendaryFlewAway

Sinnoh_Text_Legend_ARTICUNO:
	.string "Articuno: Gyaaao!$"

Sinnoh_EventScript_LegendVis_ZAPDOS::
	setflag FLAG_TEMP_1C
	goto_if_set FLAG_SN_DONE_ZAPDOS, Sinnoh_EventScript_LegendVis_ZAPDOS_End
	goto_if_lt VAR_SN_K_BIRDS, 2, Sinnoh_EventScript_LegendVis_ZAPDOS_End
	clearflag FLAG_TEMP_1C
Sinnoh_EventScript_LegendVis_ZAPDOS_End:
	return

Sinnoh_EventScript_Legend_ZAPDOS::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_ZAPDOS, CRY_MODE_ENCOUNTER
	msgbox Sinnoh_Text_Legend_ZAPDOS, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	setwildbattle SPECIES_ZAPDOS, 50
	setvar VAR_0x8009, SPECIES_ZAPDOS
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, Sinnoh_EventScript_LegendLeft_ZAPDOS
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, Sinnoh_EventScript_LegendLeft_ZAPDOS
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Sinnoh_EventScript_LegendLeft_ZAPDOS_Beaten
	setflag FLAG_SN_DONE_ZAPDOS
	setflag FLAG_TEMP_1C
	goto Common_EventScript_RemoveStaticPokemon

Sinnoh_EventScript_LegendLeft_ZAPDOS_Beaten:
	@ it comes back, as in Platinum
	setflag FLAG_TEMP_1C
	goto Common_EventScript_RemoveStaticPokemon

Sinnoh_EventScript_LegendLeft_ZAPDOS:
	setvar VAR_0x8004, SPECIES_ZAPDOS
	goto Common_EventScript_LegendaryFlewAway

Sinnoh_Text_Legend_ZAPDOS:
	.string "Zapdos: Gyaaaz!$"

Sinnoh_EventScript_LegendVis_MOLTRES::
	setflag FLAG_TEMP_1C
	goto_if_set FLAG_SN_DONE_MOLTRES, Sinnoh_EventScript_LegendVis_MOLTRES_End
	goto_if_lt VAR_SN_K_BIRDS, 3, Sinnoh_EventScript_LegendVis_MOLTRES_End
	clearflag FLAG_TEMP_1C
Sinnoh_EventScript_LegendVis_MOLTRES_End:
	return

Sinnoh_EventScript_Legend_MOLTRES::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_MOLTRES, CRY_MODE_ENCOUNTER
	msgbox Sinnoh_Text_Legend_MOLTRES, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	setwildbattle SPECIES_MOLTRES, 50
	setvar VAR_0x8009, SPECIES_MOLTRES
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, Sinnoh_EventScript_LegendLeft_MOLTRES
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, Sinnoh_EventScript_LegendLeft_MOLTRES
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Sinnoh_EventScript_LegendLeft_MOLTRES_Beaten
	setflag FLAG_SN_DONE_MOLTRES
	setflag FLAG_TEMP_1C
	goto Common_EventScript_RemoveStaticPokemon

Sinnoh_EventScript_LegendLeft_MOLTRES_Beaten:
	@ it comes back, as in Platinum
	setflag FLAG_TEMP_1C
	goto Common_EventScript_RemoveStaticPokemon

Sinnoh_EventScript_LegendLeft_MOLTRES:
	setvar VAR_0x8004, SPECIES_MOLTRES
	goto Common_EventScript_LegendaryFlewAway

Sinnoh_Text_Legend_MOLTRES:
	.string "Moltres: Gyaoo!$"

Sinnoh_EventScript_LegendVis_GROUDON::
	setflag FLAG_TEMP_1C
	goto_if_set FLAG_SN_DONE_GROUDON, Sinnoh_EventScript_LegendVis_GROUDON_End
	goto_if_unset FLAG_SN_ORBS, Sinnoh_EventScript_LegendVis_GROUDON_End
	clearflag FLAG_TEMP_1C
Sinnoh_EventScript_LegendVis_GROUDON_End:
	return

Sinnoh_EventScript_Legend_GROUDON::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_GROUDON, CRY_MODE_ENCOUNTER
	msgbox Sinnoh_Text_Legend_GROUDON, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	setwildbattle SPECIES_GROUDON, 60
	setvar VAR_0x8009, SPECIES_GROUDON
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, Sinnoh_EventScript_LegendLeft_GROUDON
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, Sinnoh_EventScript_LegendLeft_GROUDON
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Sinnoh_EventScript_LegendLeft_GROUDON_Beaten
	setflag FLAG_SN_DONE_GROUDON
	setflag FLAG_TEMP_1C
	goto Common_EventScript_RemoveStaticPokemon

Sinnoh_EventScript_LegendLeft_GROUDON_Beaten:
	@ it comes back, as in Platinum
	setflag FLAG_TEMP_1C
	goto Common_EventScript_RemoveStaticPokemon

Sinnoh_EventScript_LegendLeft_GROUDON:
	setvar VAR_0x8004, SPECIES_GROUDON
	goto Common_EventScript_LegendaryFlewAway

Sinnoh_Text_Legend_GROUDON:
	.string "Groudon: Groaaar!$"

Sinnoh_EventScript_LegendVis_KYOGRE::
	setflag FLAG_TEMP_1C
	goto_if_set FLAG_SN_DONE_KYOGRE, Sinnoh_EventScript_LegendVis_KYOGRE_End
	goto_if_unset FLAG_SN_ORBS, Sinnoh_EventScript_LegendVis_KYOGRE_End
	clearflag FLAG_TEMP_1C
Sinnoh_EventScript_LegendVis_KYOGRE_End:
	return

Sinnoh_EventScript_Legend_KYOGRE::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_KYOGRE, CRY_MODE_ENCOUNTER
	msgbox Sinnoh_Text_Legend_KYOGRE, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	setwildbattle SPECIES_KYOGRE, 60
	setvar VAR_0x8009, SPECIES_KYOGRE
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, Sinnoh_EventScript_LegendLeft_KYOGRE
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, Sinnoh_EventScript_LegendLeft_KYOGRE
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Sinnoh_EventScript_LegendLeft_KYOGRE_Beaten
	setflag FLAG_SN_DONE_KYOGRE
	setflag FLAG_TEMP_1C
	goto Common_EventScript_RemoveStaticPokemon

Sinnoh_EventScript_LegendLeft_KYOGRE_Beaten:
	@ it comes back, as in Platinum
	setflag FLAG_TEMP_1C
	goto Common_EventScript_RemoveStaticPokemon

Sinnoh_EventScript_LegendLeft_KYOGRE:
	setvar VAR_0x8004, SPECIES_KYOGRE
	goto Common_EventScript_LegendaryFlewAway

Sinnoh_Text_Legend_KYOGRE:
	.string "Kyogre: Kyaaaoooh!$"

Sinnoh_EventScript_LegendVis_RAYQUAZA::
	setflag FLAG_TEMP_1C
	goto_if_set FLAG_SN_DONE_RAYQUAZA, Sinnoh_EventScript_LegendVis_RAYQUAZA_End
	goto_if_unset FLAG_SN_DONE_GROUDON, Sinnoh_EventScript_LegendVis_RAYQUAZA_End
	goto_if_unset FLAG_SN_DONE_KYOGRE, Sinnoh_EventScript_LegendVis_RAYQUAZA_End
	clearflag FLAG_TEMP_1C
Sinnoh_EventScript_LegendVis_RAYQUAZA_End:
	return

Sinnoh_EventScript_Legend_RAYQUAZA::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_RAYQUAZA, CRY_MODE_ENCOUNTER
	msgbox Sinnoh_Text_Legend_RAYQUAZA, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	setwildbattle SPECIES_RAYQUAZA, 70
	setvar VAR_0x8009, SPECIES_RAYQUAZA
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, Sinnoh_EventScript_LegendLeft_RAYQUAZA
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, Sinnoh_EventScript_LegendLeft_RAYQUAZA
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Sinnoh_EventScript_LegendLeft_RAYQUAZA_Beaten
	setflag FLAG_SN_DONE_RAYQUAZA
	setflag FLAG_TEMP_1C
	goto Common_EventScript_RemoveStaticPokemon

Sinnoh_EventScript_LegendLeft_RAYQUAZA_Beaten:
	@ it comes back, as in Platinum
	setflag FLAG_TEMP_1C
	goto Common_EventScript_RemoveStaticPokemon

Sinnoh_EventScript_LegendLeft_RAYQUAZA:
	setvar VAR_0x8004, SPECIES_RAYQUAZA
	goto Common_EventScript_LegendaryFlewAway

Sinnoh_Text_Legend_RAYQUAZA:
	.string "Rayquaza: Kiiryaaaah!$"

Sinnoh_EventScript_LegendVis_MEWTWO::
	setflag FLAG_TEMP_1C
	goto_if_set FLAG_SN_DONE_MEWTWO, Sinnoh_EventScript_LegendVis_MEWTWO_End
	clearflag FLAG_TEMP_1C
Sinnoh_EventScript_LegendVis_MEWTWO_End:
	return

Sinnoh_EventScript_Legend_MEWTWO::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_MEWTWO, CRY_MODE_ENCOUNTER
	msgbox Sinnoh_Text_Legend_MEWTWO, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	setwildbattle SPECIES_MEWTWO, 70
	setvar VAR_0x8009, SPECIES_MEWTWO
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, Sinnoh_EventScript_LegendLeft_MEWTWO
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, Sinnoh_EventScript_LegendLeft_MEWTWO
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Sinnoh_EventScript_LegendLeft_MEWTWO_Beaten
	setflag FLAG_SN_DONE_MEWTWO
	setflag FLAG_SN_MEWTWO_STORY_DONE
	setflag FLAG_TEMP_1C
	goto Common_EventScript_RemoveStaticPokemon

Sinnoh_EventScript_LegendLeft_MEWTWO_Beaten:
	@ it comes back, as in Platinum
	setflag FLAG_SN_MEWTWO_STORY_DONE
	setflag FLAG_TEMP_1C
	goto Common_EventScript_RemoveStaticPokemon

Sinnoh_EventScript_LegendLeft_MEWTWO:
	setvar VAR_0x8004, SPECIES_MEWTWO
	goto Common_EventScript_LegendaryFlewAway

Sinnoh_Text_Legend_MEWTWO:
	.string "Mewtwo looks straight at you. A voice\n"
	.string "echoes in your head.\p"
	.string "......So you are not one of them. Then\n"
	.string "show me why you are here.$"
