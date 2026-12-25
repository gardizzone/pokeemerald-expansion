VeilstoneCity_DepartmentStore_2F_MapScripts::
	.byte 0

VeilstoneCity_DepartmentStore_2F_Text_PtNpc1_0:
	.string "Where can I find matching dresses for\n"
	.string "myself and my dear POKéMON?$"

VeilstoneCity_DepartmentStore_2F_EventScript_PtNpc1::
	lock
	faceplayer
	msgbox VeilstoneCity_DepartmentStore_2F_Text_PtNpc1_0, MSGBOX_DEFAULT
	release
	end

VeilstoneCity_DepartmentStore_2F_Text_PtNpc2_0:
	.string "I’m going to give an HP Up to my\n"
	.string "KRICKETOT.\p"
	.string "This is going to raise its HP, huh?$"

VeilstoneCity_DepartmentStore_2F_EventScript_PtNpc2::
	lock
	faceplayer
	msgbox VeilstoneCity_DepartmentStore_2F_Text_PtNpc2_0, MSGBOX_DEFAULT
	release
	end

VeilstoneCity_DepartmentStore_2F_Text_PtNpc3:
	.string "I hope that Counter app I gave you is\n"
	.string "useful.$"

VeilstoneCity_DepartmentStore_2F_EventScript_PtNpc3::
	msgbox VeilstoneCity_DepartmentStore_2F_Text_PtNpc3, MSGBOX_NPC
	end

VeilstoneCity_DepartmentStore_2F_Text_PtNpc4:
	.string "Hello, {PLAYER}. May I help you with\n"
	.string "anything?$"

VeilstoneCity_DepartmentStore_2F_EventScript_PtNpc4::
	msgbox VeilstoneCity_DepartmentStore_2F_Text_PtNpc4, MSGBOX_NPC
	end

VeilstoneCity_DepartmentStore_2F_EventScript_PtNpc5::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart VeilstoneCity_DepartmentStore_2F_Pokemart_5
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
VeilstoneCity_DepartmentStore_2F_Pokemart_5:
	.2byte ITEM_X_SPEED
	.2byte ITEM_X_ATTACK
	.2byte ITEM_X_DEFENSE
	.2byte ITEM_GUARD_SPEC
	.2byte ITEM_DIRE_HIT
	.2byte ITEM_X_ACCURACY
	.2byte ITEM_X_SP_ATK
	.2byte ITEM_X_SP_DEF
	pokemartlistend

VeilstoneCity_DepartmentStore_2F_EventScript_PtNpc6::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	goto_if_set FLAG_BADGE05_GET, VeilstoneCity_DepartmentStore_2F_EventScript_PtNpc6_Evolution
	pokemart VeilstoneCity_DepartmentStore_2F_Pokemart_6
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

VeilstoneCity_DepartmentStore_2F_EventScript_PtNpc6_Evolution:
	dynmultichoice 0, 0, FALSE, 4, 0, DYN_MULTICHOICE_CB_NONE, VeilstoneCity_DepartmentStore_2F_Text_Vitamins, VeilstoneCity_DepartmentStore_2F_Text_Stones, VeilstoneCity_DepartmentStore_2F_Text_EvolutionItems, gText_Cancel
	switch VAR_RESULT
	case 0, VeilstoneCity_DepartmentStore_2F_EventScript_PtNpc6_Vitamins
	case 1, VeilstoneCity_DepartmentStore_2F_EventScript_PtNpc6_Stones
	case 2, VeilstoneCity_DepartmentStore_2F_EventScript_PtNpc6_EvolutionItems
	goto VeilstoneCity_DepartmentStore_2F_EventScript_PtNpc6_End

VeilstoneCity_DepartmentStore_2F_EventScript_PtNpc6_Vitamins:
	pokemart VeilstoneCity_DepartmentStore_2F_Pokemart_6
	goto VeilstoneCity_DepartmentStore_2F_EventScript_PtNpc6_End

VeilstoneCity_DepartmentStore_2F_EventScript_PtNpc6_Stones:
	pokemart VeilstoneCity_DepartmentStore_2F_Pokemart_6_Stones
	goto VeilstoneCity_DepartmentStore_2F_EventScript_PtNpc6_End

VeilstoneCity_DepartmentStore_2F_EventScript_PtNpc6_EvolutionItems:
	pokemart VeilstoneCity_DepartmentStore_2F_Pokemart_6_Evolution
VeilstoneCity_DepartmentStore_2F_EventScript_PtNpc6_End:
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

VeilstoneCity_DepartmentStore_2F_Text_Vitamins:
	.string "Vitamins$"

VeilstoneCity_DepartmentStore_2F_Text_Stones:
	.string "Evolution stones$"

VeilstoneCity_DepartmentStore_2F_Text_EvolutionItems:
	.string "Rare evolution items$"

	.align 2
VeilstoneCity_DepartmentStore_2F_Pokemart_6:
	.2byte ITEM_PROTEIN
	.2byte ITEM_IRON
	.2byte ITEM_CALCIUM
	.2byte ITEM_ZINC
	.2byte ITEM_CARBOS
	.2byte ITEM_HP_UP
	pokemartlistend

	.align 2
VeilstoneCity_DepartmentStore_2F_Pokemart_6_Evolution:
	.2byte ITEM_LINKING_CORD
	.2byte ITEM_METAL_COAT
	.2byte ITEM_KINGS_ROCK
	.2byte ITEM_DRAGON_SCALE
	.2byte ITEM_UPGRADE
	.2byte ITEM_DUBIOUS_DISC
	.2byte ITEM_PROTECTOR
	.2byte ITEM_ELECTIRIZER
	.2byte ITEM_MAGMARIZER
	.2byte ITEM_REAPER_CLOTH
	.2byte ITEM_DEEP_SEA_TOOTH
	.2byte ITEM_DEEP_SEA_SCALE
	.2byte ITEM_PRISM_SCALE
	.2byte ITEM_RAZOR_CLAW
	.2byte ITEM_RAZOR_FANG
	.2byte ITEM_OVAL_STONE
	pokemartlistend

	.align 2
VeilstoneCity_DepartmentStore_2F_Pokemart_6_Stones:
	.2byte ITEM_FIRE_STONE
	.2byte ITEM_WATER_STONE
	.2byte ITEM_THUNDER_STONE
	.2byte ITEM_LEAF_STONE
	.2byte ITEM_ICE_STONE
	.2byte ITEM_SUN_STONE
	.2byte ITEM_MOON_STONE
	.2byte ITEM_SHINY_STONE
	.2byte ITEM_DUSK_STONE
	.2byte ITEM_DAWN_STONE
	pokemartlistend

VeilstoneCity_DepartmentStore_2F_Text_PtNpc7_0:
	.string "I’m getting the Carbos! I should get a\n"
	.string "Protein instead, maybe.\p"
	.string "But Iron’s not bad, either.$"

VeilstoneCity_DepartmentStore_2F_EventScript_PtNpc7::
	lock
	faceplayer
	msgbox VeilstoneCity_DepartmentStore_2F_Text_PtNpc7_0, MSGBOX_DEFAULT
	release
	end

VeilstoneCity_DepartmentStore_2F_EventScript_PtSign1::
	msgbox VeilstoneCity_DepartmentStore_2F_Text_PtSign1, MSGBOX_SIGN
	end

VeilstoneCity_DepartmentStore_2F_Text_PtSign1:
	.string "B1F: Food & Produce\p"
	.string "1F: Trainers’ Zone\p"
	.string "2F: Battle Collection\p"
	.string "3F: TM Corner\p"
	.string "4F: Poké Dolls & Goods\p"
	.string "5F: Rooftop Plaza$"
