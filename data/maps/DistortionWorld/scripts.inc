DistortionWorld_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, DistortionWorld_OnLoad
	map_script MAP_SCRIPT_ON_TRANSITION, DistortionWorld_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, DistortionWorld_OnFrame
	.byte 0

DistortionWorld_OnFrame:
	map_script_2 VAR_SN_K_DISTORTION, 1, DistortionWorld_EventScript_KArrive
	.2byte 0

@ Cyrus waits until he is beaten, Giratina appears after him
DistortionWorld_OnTransition:
	setflag FLAG_SN_HIDE_K_DW_GIRATINA
	clearflag FLAG_SN_HIDE_K_DW_CYRUS
	goto_if_lt VAR_SN_K_DISTORTION, 3, DistortionWorld_OnTransitionEnd
	setflag FLAG_SN_HIDE_K_DW_CYRUS
	clearflag FLAG_SN_HIDE_K_DW_GIRATINA
DistortionWorld_OnTransitionEnd:
	end

DistortionWorld_OnLoad:
	goto_if_unset FLAG_SN_K_DW_UXIE, DistortionWorld_OnLoadEnd
	goto_if_unset FLAG_SN_K_DW_AZELF, DistortionWorld_OnLoadEnd
	goto_if_unset FLAG_SN_K_DW_MESPRIT, DistortionWorld_OnLoadEnd
	call DistortionWorld_EventScript_SetSteps
DistortionWorld_OnLoadEnd:
	end

@ The stepping stones the lake spirits raise
DistortionWorld_EventScript_SetSteps:
	setmetatile 23, 26, 0x2C5, FALSE
	setmetatile 24, 26, 0x222, FALSE
	setmetatile 25, 26, 0x23C, FALSE
	setmetatile 23, 27, 0x2C6, FALSE
	setmetatile 24, 27, 0x2C7, FALSE
	setmetatile 25, 27, 0x283, FALSE
	setmetatile 23, 28, 0x2AA, FALSE
	setmetatile 24, 28, 0x234, FALSE
	setmetatile 25, 28, 0x2C8, FALSE
	setmetatile 23, 29, 0x2C9, FALSE
	setmetatile 24, 29, 0x2CA, FALSE
	setmetatile 25, 29, 0x2CB, FALSE
	return

@ Kanto scene: Arrive

DistortionWorld_EventScript_KArrive::
	lockall
	sn_playerface LOCALID_DW_CYNTHIA
	waitmovement 0
	msgbox DistortionWorld_Text_KArrive1, MSGBOX_DEFAULT
	msgbox DistortionWorld_Text_KArrive2, MSGBOX_DEFAULT
	msgbox DistortionWorld_Text_KArrive3, MSGBOX_DEFAULT
	setvar VAR_SN_K_DISTORTION, 2
	releaseall
	closemessage
	end

DistortionWorld_Text_KArrive1:
	.string "Cynthia: So this is the Distortion\n"
	.string "World... No wind. No sound. Even my own\p"
	.string "voice feels far away.$"

DistortionWorld_Text_KArrive2:
	.string "I can feel the three spirits of the\n"
	.string "lakes. They must have been pulled in as\p"
	.string "well. If we help them, they may show us\n"
	.string "the way to Cyrus.$"

DistortionWorld_Text_KArrive3:
	.string "I will keep the rift open from here, or\n"
	.string "none of us will ever get home. Come back\p"
	.string "to me whenever your POKéMON need rest.$"
@ End of scene: Arrive

@ Kanto scene: Cynthia

DistortionWorld_EventScript_KCynthia::
	lock
	faceplayer
	special HealPlayerParty
	msgbox DistortionWorld_Text_KCynthia1, MSGBOX_DEFAULT
	msgbox DistortionWorld_Text_KCynthia2, MSGBOX_YESNO
	closemessage
	goto_if_eq VAR_RESULT, NO, DistortionWorld_EventScript_KCynthiaStay
	closemessage
	playse SE_WARP_IN
	fadescreen FADE_TO_WHITE
	warp MAP_SPEAR_PILLAR, 14, 14
	waitstate
	release
	end

DistortionWorld_EventScript_KCynthiaStay::
	msgbox DistortionWorld_Text_KCynthia3, MSGBOX_DEFAULT
	release
	closemessage
	end

DistortionWorld_Text_KCynthia1:
	.string "Cynthia: Let me take care of your\n"
	.string "POKéMON. ...There. They’re fine again.$"

DistortionWorld_Text_KCynthia2:
	.string "Cynthia: Do you need to go back to our\n"
	.string "world for a moment?$"

DistortionWorld_Text_KCynthia3:
	.string "Cynthia: Then go on. I’ll be right here.$"
@ End of scene: Cynthia

@ Kanto scene: Uxie

DistortionWorld_EventScript_KUxie::
	lock
	faceplayer
	playmoncry SPECIES_UXIE, CRY_MODE_NORMAL
	msgbox DistortionWorld_Text_KUxie1, MSGBOX_DEFAULT
	closemessage
	waitmoncry
	closemessage
	fadescreen FADE_TO_WHITE
	removeobject LOCALID_DW_UXIE
	setflag FLAG_SN_K_DW_UXIE
	fadescreen FADE_FROM_WHITE
	goto DistortionWorld_EventScript_KSpiritsCheck

DistortionWorld_Text_KUxie1:
	.string "Uxie looks at you with its eyes closed.\n"
	.string "For a moment, you know exactly where\p"
	.string "you are, and why.$"
@ End of scene: Uxie

@ Kanto scene: Azelf

DistortionWorld_EventScript_KAzelf::
	lock
	faceplayer
	playmoncry SPECIES_AZELF, CRY_MODE_NORMAL
	msgbox DistortionWorld_Text_KAzelf1, MSGBOX_DEFAULT
	closemessage
	waitmoncry
	closemessage
	fadescreen FADE_TO_WHITE
	removeobject LOCALID_DW_AZELF
	setflag FLAG_SN_K_DW_AZELF
	fadescreen FADE_FROM_WHITE
	goto DistortionWorld_EventScript_KSpiritsCheck

DistortionWorld_Text_KAzelf1:
	.string "Azelf circles above you, faster and\n"
	.string "faster. Your heart beats strong. You\p"
	.string "will not turn back now.$"
@ End of scene: Azelf

@ Kanto scene: Mesprit

DistortionWorld_EventScript_KMesprit::
	lock
	faceplayer
	playmoncry SPECIES_MESPRIT, CRY_MODE_NORMAL
	msgbox DistortionWorld_Text_KMesprit1, MSGBOX_DEFAULT
	closemessage
	waitmoncry
	closemessage
	fadescreen FADE_TO_WHITE
	removeobject LOCALID_DW_MESPRIT
	setflag FLAG_SN_K_DW_MESPRIT
	fadescreen FADE_FROM_WHITE
	goto DistortionWorld_EventScript_KSpiritsCheck

DistortionWorld_Text_KMesprit1:
	.string "Mesprit touches your hand. You feel\n"
	.string "sorrow, and joy, and the warmth of\p"
	.string "everyone who is waiting for you.$"
@ End of scene: Mesprit

@ Kanto scene: Spirits

DistortionWorld_EventScript_KSpiritsCheck::
	goto_if_unset FLAG_SN_K_DW_UXIE, DistortionWorld_EventScript_KSpiritsSome
	goto_if_unset FLAG_SN_K_DW_AZELF, DistortionWorld_EventScript_KSpiritsSome
	goto_if_unset FLAG_SN_K_DW_MESPRIT, DistortionWorld_EventScript_KSpiritsSome
	playse SE_M_ROCK_THROW
	waitse
	call DistortionWorld_EventScript_SetSteps
	special DrawWholeMapView
	playse SE_M_EARTHQUAKE
	msgbox DistortionWorld_Text_KSpirits1, MSGBOX_DEFAULT

DistortionWorld_EventScript_KSpiritsSome::
	release
	end

DistortionWorld_Text_KSpirits1:
	.string "Knowledge, emotion and willpower are\n"
	.string "joined! Somewhere near the center,\p"
	.string "floating stones are rising out of the\n"
	.string "void.$"
@ End of scene: Spirits

@ Kanto scene: Cyrus

DistortionWorld_EventScript_KCyrus::
	lockall
	msgbox DistortionWorld_Text_KCyrus1, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_DW_CYRUS, Common_Movement_FacePlayer
	waitmovement 0
	msgbox DistortionWorld_Text_KCyrus2, MSGBOX_DEFAULT
	msgbox DistortionWorld_Text_KCyrus3, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_DW_CYRUS, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_DW_CYRUS, Common_Movement_FaceRight
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	msgbox DistortionWorld_Text_KCyrus4, MSGBOX_DEFAULT
	msgbox DistortionWorld_Text_KCyrus5, MSGBOX_DEFAULT
	msgbox DistortionWorld_Text_KCyrus6, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_DW_CYRUS, Common_Movement_FacePlayer
	waitmovement 0
	msgbox DistortionWorld_Text_KCyrus7, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_DYLAN_5, DistortionWorld_Text_KCyrus8
	msgbox DistortionWorld_Text_KCyrus9, MSGBOX_DEFAULT
	msgbox DistortionWorld_Text_KCyrus10, MSGBOX_DEFAULT
	msgbox DistortionWorld_Text_KCyrus11, MSGBOX_DEFAULT
	msgbox DistortionWorld_Text_KCyrus12, MSGBOX_DEFAULT
	setvar VAR_SN_K_DISTORTION, 3
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_DW_CYRUS
	setflag FLAG_SN_HIDE_K_DW_CYRUS
	clearflag FLAG_SN_HIDE_K_DW_GIRATINA
	playmoncry SPECIES_GIRATINA, CRY_MODE_ROAR_1
	waitmoncry
	fadescreenswapbuffers FADE_FROM_BLACK
	msgbox DistortionWorld_Text_KCyrus13, MSGBOX_DEFAULT
	closemessage
	closemessage
	releaseall
	end

DistortionWorld_Text_KCyrus1:
	.string "Cyrus: You followed me even to this\n"
	.string "place. Why? There is nothing here for\p"
	.string "you to protect.$"

DistortionWorld_Text_KCyrus2:
	.string "Cyrus: Look around you. No time. No\n"
	.string "people. No spirit to cloud the mind. This\p"
	.string "place is almost the world I wanted to\n"
	.string "make... and that shadow dares to guard\p"
	.string "the old one!$"

DistortionWorld_Text_KCyrus3:
	.string "Giovanni: Heh. Do go on. I haven’t been to\n"
	.string "the theater in three years.$"

DistortionWorld_Text_KCyrus4:
	.string "Cyrus: ...Who is there?$"

DistortionWorld_Text_KCyrus5:
	.string "Giovanni: Only a businessman who lost his\n"
	.string "way. I came here looking for a power\p"
	.string "nobody else had. I found a rock to sit\n"
	.string "on.$"

DistortionWorld_Text_KCyrus6:
	.string "Don’t mind me. You wanted a world\n"
	.string "without spirit, didn’t you? I have lived\p"
	.string "in it. I must say, the service is\n"
	.string "dreadful.$"

DistortionWorld_Text_KCyrus7:
	.string "Cyrus: Silence! Both of you!\p"
	.string "I will tame the shadow, and I will begin\n"
	.string "again. And you, child, will be the first\p"
	.string "thing I leave out!$"

DistortionWorld_Text_KCyrus8:
	.string "Cyrus: ...How can this be?$"

DistortionWorld_Text_KCyrus9:
	.string "Cyrus: Three times. Three times you\n"
	.string "have stood before me, and you hold\p"
	.string "nothing but... friendship. Bonds. Things\n"
	.string "I threw away.$"

DistortionWorld_Text_KCyrus10:
	.string "Giovanni: He did throw them away. You\n"
	.string "can hear it in his voice: he’s still\p"
	.string "listening for the sound of them hitting\n"
	.string "the floor.$"

DistortionWorld_Text_KCyrus11:
	.string "Cyrus: ......\p"
	.string "I will not return to your incomplete\n"
	.string "world. I will find the answer here,\p"
	.string "however long it takes. In a place\n"
	.string "without time, I can afford to wait.$"

DistortionWorld_Text_KCyrus12:
	.string "Go to your shadow, then. It is angry\n"
	.string "with all of us. Let it judge you, as it\p"
	.string "has judged me.$"

DistortionWorld_Text_KCyrus13:
	.string "A roar shakes the void. It came from\n"
	.string "the north!$"
@ End of scene: Cyrus

@ Kanto scene: Giratina

DistortionWorld_EventScript_KGiratina::
	lock
	playmoncry SPECIES_GIRATINA, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	setwildbattle SPECIES_GIRATINA_ORIGIN, 47
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	special SinnohGiratinaAltered
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, DistortionWorld_EventScript_KGiratinaNotCaught
	setflag FLAG_SN_DONE_GIRATINA

DistortionWorld_EventScript_KGiratinaNotCaught::
	setvar VAR_SN_K_DISTORTION, 4
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_DW_GIRATINA
	removeobject LOCALID_DW_GIOVANNI
	setflag FLAG_SN_HIDE_K_DW_GIRATINA
	addobject LOCALID_DW_GIOVANNI2
	fadescreenswapbuffers FADE_FROM_BLACK
	msgbox DistortionWorld_Text_KGiratina1, MSGBOX_DEFAULT
	closemessage
	sn_walktoplayer LOCALID_DW_GIOVANNI2, SN_SPEED_NORMAL, 0, 0
	waitmovement 0
	sn_playerface LOCALID_DW_GIOVANNI2
	waitmovement 0
	msgbox DistortionWorld_Text_KGiratina2, MSGBOX_DEFAULT
	msgbox DistortionWorld_Text_KGiratina3, MSGBOX_DEFAULT
	msgbox DistortionWorld_Text_KGiratina4, MSGBOX_DEFAULT
	msgbox DistortionWorld_Text_KGiratina5, MSGBOX_DEFAULT
	msgbox DistortionWorld_Text_KGiratina6, MSGBOX_DEFAULT
	closemessage
	sn_walkto LOCALID_DW_GIOVANNI2, 23, 8, SN_SPEED_NORMAL, DIR_NORTH, 0, 0
	waitmovement 0
	playse SE_WARP_IN
	fadescreen FADE_TO_WHITE
	removeobject LOCALID_DW_GIOVANNI2
	addobject LOCALID_DW_CYNTHIA2
	fadescreen FADE_FROM_WHITE
	sn_walktoplayer LOCALID_DW_CYNTHIA2, SN_SPEED_FAST, 0, 0
	waitmovement 0
	sn_playerface LOCALID_DW_CYNTHIA2
	waitmovement 0
	msgbox DistortionWorld_Text_KGiratina7, MSGBOX_DEFAULT
	msgbox DistortionWorld_Text_KGiratina8, MSGBOX_DEFAULT
	msgbox DistortionWorld_Text_KGiratina9, MSGBOX_DEFAULT
	playse SE_WARP_IN
	closemessage
	fadescreen FADE_TO_WHITE
	setvar VAR_SINNOH_STORY, 33
	warp MAP_SPEAR_PILLAR, 14, 14
	waitstate
	release
	end

DistortionWorld_Text_KGiratina1:
	.string "The Distortion World has grown calm.\n"
	.string "The islands are drifting together, and\p"
	.string "where Giratina stood, the air is\n"
	.string "glowing!$"

DistortionWorld_Text_KGiratina2:
	.string "Giovanni: Remarkable. In three years I never\n"
	.string "managed to make it blink. And you, a\p"
	.string "child, made it bow.$"

DistortionWorld_Text_KGiratina3:
	.string "Giovanni: Let me introduce myself. I am\n"
	.string "Giovanni. Once, all of Kanto feared the\p"
	.string "name of my Team Rocket.$"

DistortionWorld_Text_KGiratina4:
	.string "A boy about your age took that from me.\n"
	.string "He never said a word while he did it. I\p"
	.string "thought that if I found a power beyond\n"
	.string "the world, I could begin again.$"

DistortionWorld_Text_KGiratina5:
	.string "That Cyrus is a fool, you see. The world\n"
	.string "doesn’t need to be remade. It only\p"
	.string "needs an owner.$"

DistortionWorld_Text_KGiratina6:
	.string "You opened the door for me, and I\n"
	.string "always pay my debts. So here is some\p"
	.string "advice: next time you see a black coat,\n"
	.string "walk the other way.$"

DistortionWorld_Text_KGiratina7:
	.string "Cynthia: {PLAYER}! You did it! Giratina\n"
	.string "has stopped raging, and the rift is\p"
	.string "closing by itself.$"

DistortionWorld_Text_KGiratina8:
	.string "That man who left... he was a prisoner\n"
	.string "here? Then we’ve saved two worlds and\p"
	.string "let one thief out. I can live with that\n"
	.string "trade.$"

DistortionWorld_Text_KGiratina9:
	.string "Come. Let’s go home before the door\n"
	.string "shuts!$"
@ End of scene: Giratina
