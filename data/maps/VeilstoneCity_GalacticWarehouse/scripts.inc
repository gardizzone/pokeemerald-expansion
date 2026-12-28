VeilstoneCity_GalacticWarehouse_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, VeilstoneCity_GalacticWarehouse_OnTransitionSN
	.byte 0

VeilstoneCity_GalacticWarehouse_Text_PtNpc1_0:
	.string "Looker: I am concerned over what I\n"
	.string "have overheard in the Game Corner.\p"
	.string "The Team Galactic has transported\n"
	.string "something to Pastoria City.\p"
	.string "What they are up to, I do not know, but\n"
	.string "I have bad feelings about it.$"

VeilstoneCity_GalacticWarehouse_OnTransitionSN:
	call VeilstoneCity_GalacticWarehouse_EventScript_SNVis_WH_IN_LOOKER
	end

VeilstoneCity_GalacticWarehouse_EventScript_SNVis_WH_IN_LOOKER:
	setflag FLAG_SN_HIDE_WH_IN_LOOKER
	goto_if_unset FLAG_SN_VEIL_WAREHOUSE_DONE, VeilstoneCity_GalacticWarehouse_EventScript_SNVis_WH_IN_LOOKER_End
	goto_if_ge VAR_SINNOH_STORY, 32, VeilstoneCity_GalacticWarehouse_EventScript_SNVis_WH_IN_LOOKER_End
	clearflag FLAG_SN_HIDE_WH_IN_LOOKER
VeilstoneCity_GalacticWarehouse_EventScript_SNVis_WH_IN_LOOKER_End:
	return

VeilstoneCity_GalacticWarehouse_EventScript_SNLooker::
	lock
	faceplayer
	goto_if_set FLAG_SN_VEIL_STORAGE_OPEN, VeilstoneCity_GalacticWarehouse_EventScript_SNLooker_Key
	goto_if_set FLAG_SN_RECEIVED_HM_FLY, VeilstoneCity_GalacticWarehouse_EventScript_SNLooker_After
	msgbox VeilstoneCity_GalacticWarehouse_EventScript_SNLooker_T1, MSGBOX_DEFAULT
	giveitem ITEM_HM02
	goto_if_eq VAR_RESULT, FALSE, VeilstoneCity_GalacticWarehouse_EventScript_SNLooker_End
	setflag FLAG_SN_RECEIVED_HM_FLY
VeilstoneCity_GalacticWarehouse_EventScript_SNLooker_After:
	msgbox VeilstoneCity_GalacticWarehouse_EventScript_SNLooker_T2, MSGBOX_DEFAULT
VeilstoneCity_GalacticWarehouse_EventScript_SNLooker_End:
	release
	end
VeilstoneCity_GalacticWarehouse_EventScript_SNLooker_Key:
	msgbox VeilstoneCity_GalacticWarehouse_EventScript_SNLooker_K1, MSGBOX_DEFAULT
	msgbox VeilstoneCity_GalacticWarehouse_EventScript_SNLooker_K2, MSGBOX_DEFAULT
	msgbox VeilstoneCity_GalacticWarehouse_EventScript_SNLooker_K3, MSGBOX_DEFAULT
	release
	end

VeilstoneCity_GalacticWarehouse_EventScript_SNBackDoor::
	goto_if_set FLAG_SN_VEIL_STORAGE_OPEN, VeilstoneCity_GalacticWarehouse_EventScript_SNBackDoor_End
	lockall
	msgbox VeilstoneCity_GalacticWarehouse_EventScript_SNLooker_Locked, MSGBOX_DEFAULT
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkDown
	waitmovement 0
	releaseall
VeilstoneCity_GalacticWarehouse_EventScript_SNBackDoor_End:
	end

VeilstoneCity_GalacticWarehouse_EventScript_SNLooker_T1:
	.string "Looker: Ah, this Hidden Machine... It is\n"
	.string "of the hidden move Fly.\p"
	.string "{PLAYER}, this, you should be keeping.\p"
	.string "It will not do to leave this item here\n"
	.string "to be used by the Team Galactic.$"

VeilstoneCity_GalacticWarehouse_EventScript_SNLooker_T2:
	.string "Looker: So, we did not learn very much\n"
	.string "from this exercise... No matter.\p"
	.string "What concerns me is what I have\n"
	.string "overheard in the Game Corner.\p"
	.string "The Team Galactic has transported\n"
	.string "something to Pastoria City.\p"
	.string "What they are up to, I do not know, but\n"
	.string "I have bad feelings about it.$"

VeilstoneCity_GalacticWarehouse_EventScript_SNLooker_K1:
	.string "Looker: Ah, hello! I have kept you\n"
	.string "waiting.$"

VeilstoneCity_GalacticWarehouse_EventScript_SNLooker_K2:
	.string "Looker: I will use this Storage Key I\n"
	.string "have obtained from the Team Galactic...\p"
	.string "...Ker-chunk!\p"
	.string "Yes! It is opened!$"

VeilstoneCity_GalacticWarehouse_EventScript_SNLooker_K3:
	.string "I will go on ahead, my friend. Do not\n"
	.string "expose yourself to danger!$"

VeilstoneCity_GalacticWarehouse_EventScript_SNLooker_Locked:
	.string "Looker: Hmm... A key is necessary for us\n"
	.string "to go on.\p"
	.string "For the time being, we cannot give\n"
	.string "chase to those who run away.$"

@ Kanto scene: Petrel

VeilstoneCity_GalacticWarehouse_EventScript_KPetrel::
	lockall
	applymovement LOCALID_KANTO_WH_FAKE, Common_Movement_ExclamationMark
	waitmovement 0
	sn_walktoplayer LOCALID_KANTO_WH_FAKE, SN_SPEED_NORMAL, 0, 0
	waitmovement 0
	sn_playerface LOCALID_KANTO_WH_FAKE
	waitmovement 0
	msgbox VeilstoneCity_GalacticWarehouse_Text_KPetrel1, MSGBOX_DEFAULT
	msgbox VeilstoneCity_GalacticWarehouse_Text_KPetrel2, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_KANTO_WH_FAKE, Common_Movement_QuestionMark
	waitmovement 0
	msgbox VeilstoneCity_GalacticWarehouse_Text_KPetrel3, MSGBOX_DEFAULT
	playse SE_M_FAINT_ATTACK
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	setvar VAR_0x8004, LOCALID_KANTO_WH_FAKE
	special SinnohGetObjectPos
	setobjectxyperm LOCALID_KANTO_WH_PETREL, VAR_0x8008, VAR_0x8009
	removeobject LOCALID_KANTO_WH_FAKE
	addobject LOCALID_KANTO_WH_PETREL
	playbgm MUS_RG_ENCOUNTER_ROCKET, FALSE
	fadescreenswapbuffers FADE_FROM_BLACK
	sn_walktoplayer LOCALID_KANTO_WH_PETREL, SN_SPEED_NORMAL, 0, 0
	waitmovement 0
	sn_playerface LOCALID_KANTO_WH_PETREL
	waitmovement 0
	msgbox VeilstoneCity_GalacticWarehouse_Text_KPetrel4, MSGBOX_DEFAULT
	msgbox VeilstoneCity_GalacticWarehouse_Text_KPetrel5, MSGBOX_DEFAULT
	closemessage
	addobject LOCALID_KANTO_WH_GRUNT1
	addobject LOCALID_KANTO_WH_GRUNT2
	playse SE_DOOR
	sn_walkto LOCALID_KANTO_WH_PETREL, 10, 10, SN_SPEED_FAST, 0, 0, 0
	waitmovement LOCALID_KANTO_WH_PETREL
	removeobject LOCALID_KANTO_WH_PETREL
	playse SE_DOOR
	sn_walktoplayer LOCALID_KANTO_WH_GRUNT1, SN_SPEED_FAST, 0, 0
	waitmovement 0
	sn_playerface LOCALID_KANTO_WH_GRUNT1
	waitmovement 0
	msgbox VeilstoneCity_GalacticWarehouse_Text_KPetrel6, MSGBOX_DEFAULT
	playse SE_DOOR
	closemessage
	addobject LOCALID_KANTO_WH_LANCE
	msgbox VeilstoneCity_GalacticWarehouse_Text_KPetrel7, MSGBOX_DEFAULT
	closemessage
	sn_walktoplayer LOCALID_KANTO_WH_LANCE, SN_SPEED_FAST, 0, 0
	waitmovement 0
	sn_playerface LOCALID_KANTO_WH_LANCE
	waitmovement 0
	msgbox VeilstoneCity_GalacticWarehouse_Text_KPetrel8, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_DRAGONITE, CRY_MODE_ENCOUNTER
	waitmoncry
	trainerbattle_no_intro TRAINER_KANTO_GRUNT_VEIL_1, VeilstoneCity_GalacticWarehouse_Text_KPetrel9
	playse SE_M_HYPER_BEAM
	waitse
	msgbox VeilstoneCity_GalacticWarehouse_Text_KPetrel10, MSGBOX_DEFAULT
	closemessage
	sn_walkto LOCALID_KANTO_WH_GRUNT2, 14, 3, SN_SPEED_FAST, 0, 0, 0
	waitmovement LOCALID_KANTO_WH_GRUNT2
	removeobject LOCALID_KANTO_WH_GRUNT2
	sn_walkto LOCALID_KANTO_WH_GRUNT1, 14, 3, SN_SPEED_FAST, 0, 0, 0
	waitmovement LOCALID_KANTO_WH_GRUNT1
	removeobject LOCALID_KANTO_WH_GRUNT1
	sn_playerface LOCALID_KANTO_WH_LANCE
	waitmovement 0
	msgbox VeilstoneCity_GalacticWarehouse_Text_KPetrel11, MSGBOX_DEFAULT
	msgbox VeilstoneCity_GalacticWarehouse_Text_KPetrel12, MSGBOX_DEFAULT
	msgbox VeilstoneCity_GalacticWarehouse_Text_KPetrel13, MSGBOX_DEFAULT
	setvar VAR_SN_K_VEILSTONE, 1
	clearflag FLAG_SN_HIDE_K_GC_PETREL
	setflag FLAG_SN_HIDE_K_FAKE_LANCE
	closemessage
	sn_walkto LOCALID_KANTO_WH_LANCE, 9, 10, SN_SPEED_NORMAL, 0, 0, 0
	waitmovement LOCALID_KANTO_WH_LANCE
	removeobject LOCALID_KANTO_WH_LANCE
	playse SE_DOOR
	releaseall
	end

VeilstoneCity_GalacticWarehouse_Text_KPetrel1:
	.string "Lance: {PLAYER}! There you are! It is I,\n"
	.string "Lance, the Dragon guy!$"

VeilstoneCity_GalacticWarehouse_Text_KPetrel2:
	.string "I need your help, kid. It’s too\n"
	.string "dangerous for you to carry POKéMON\p"
	.string "around here. Hand them over, and good\n"
	.string "old Lance will look after them.$"

VeilstoneCity_GalacticWarehouse_Text_KPetrel3:
	.string "Lance: ...Why are you looking at my cape\n"
	.string "like that?\p"
	.string "Oh. The price tag.$"

VeilstoneCity_GalacticWarehouse_Text_KPetrel4:
	.string "Petrel: Bah! I practiced that voice for\n"
	.string "a week! I’m Petrel, Team Rocket’s\p"
	.string "master of disguise.$"

VeilstoneCity_GalacticWarehouse_Text_KPetrel5:
	.string "Fine, we do it the old way. Boys! Girls!\n"
	.string "Get the kid!$"

VeilstoneCity_GalacticWarehouse_Text_KPetrel6:
	.string "Grunt: Two against one! That’s how we\n"
	.string "like it!$"

VeilstoneCity_GalacticWarehouse_Text_KPetrel7:
	.string "Lance: Then I’ll make it two against two!$"

VeilstoneCity_GalacticWarehouse_Text_KPetrel8:
	.string "Lance: So that’s what I look like to\n"
	.string "them. I’m almost flattered. You take\p"
	.string "that one, {PLAYER}. Dragonite and I will\n"
	.string "take the other!$"

VeilstoneCity_GalacticWarehouse_Text_KPetrel9:
	.string "Two against one was a better plan...$"

VeilstoneCity_GalacticWarehouse_Text_KPetrel10:
	.string "Grunt: That Dragonite flattened my\n"
	.string "whole team! I want to go home!$"

VeilstoneCity_GalacticWarehouse_Text_KPetrel11:
	.string "Lance: Well fought. You kept your head,\n"
	.string "even when a friend’s face turned out to\p"
	.string "be a mask.$"

VeilstoneCity_GalacticWarehouse_Text_KPetrel12:
	.string "The one who gives the orders now is\n"
	.string "called Archer. He believes that Team\p"
	.string "Galactic can lead him to Giovanni.\p"
	.string "A man who left on his own two feet,\n"
	.string "three years ago, and was never seen\p"
	.string "again. Where do they think he went?$"

VeilstoneCity_GalacticWarehouse_Text_KPetrel13:
	.string "Petrel can’t have gone far. A man like\n"
	.string "that never passes by a Game Corner. I’ll\p"
	.string "search the harbor side. Keep your eyes\n"
	.string "open!$"
@ End of scene: Petrel
