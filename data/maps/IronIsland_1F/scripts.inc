IronIsland_1F_MapScripts::
	.byte 0

@ Kanto scene: Red

IronIsland_1F_EventScript_KRed::
	lockall
	playse SE_M_EARTHQUAKE
	setvar VAR_0x8004, 0
	setvar VAR_0x8005, 3
	setvar VAR_0x8006, 10
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox IronIsland_1F_Text_KRed1, MSGBOX_DEFAULT
	playse SE_M_ROCK_THROW
	setvar VAR_0x8004, 0
	setvar VAR_0x8005, 3
	setvar VAR_0x8006, 8
	setvar VAR_0x8007, 4
	closemessage
	special ShakeCamera
	waitstate
	addobject LOCALID_KANTO_IRON_RED
	addobject LOCALID_KANTO_IRON_PIKACHU
	playmoncry SPECIES_PIKACHU, CRY_MODE_ENCOUNTER
	sn_walktoplayer LOCALID_KANTO_IRON_PIKACHU, SN_SPEED_FASTER, 0, 0
	waitmovement 0
	sn_playerface LOCALID_KANTO_IRON_PIKACHU
	waitmovement 0
	fadescreen FADE_TO_WHITE
	playse SE_M_THUNDERBOLT
	waitse
	playse SE_M_ROCK_THROW
	waitse
	fadescreen FADE_FROM_WHITE
	waitmoncry
	msgbox IronIsland_1F_Text_KRed2, MSGBOX_DEFAULT
	closemessage
	sn_walktoplayer LOCALID_KANTO_IRON_RED, SN_SPEED_NORMAL, 0, 0
	waitmovement 0
	sn_playerface LOCALID_KANTO_IRON_RED
	waitmovement 0
	msgbox IronIsland_1F_Text_KRed3, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox IronIsland_1F_Text_KRed4, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_PIKACHU, CRY_MODE_NORMAL
	msgbox IronIsland_1F_Text_KRed5, MSGBOX_DEFAULT
	closemessage
	waitmoncry
	setvar VAR_SN_K_RED, 1
	sn_walkto LOCALID_KANTO_IRON_PIKACHU, 7, 8, SN_SPEED_NORMAL, 0, 0, 0
	waitmovement LOCALID_KANTO_IRON_PIKACHU
	removeobject LOCALID_KANTO_IRON_PIKACHU
	sn_walkto LOCALID_KANTO_IRON_RED, 7, 8, SN_SPEED_NORMAL, 0, 0, 0
	waitmovement LOCALID_KANTO_IRON_RED
	removeobject LOCALID_KANTO_IRON_RED
	playse SE_EXIT
	msgbox IronIsland_1F_Text_KRed6, MSGBOX_DEFAULT
	closemessage
	closemessage
	releaseall
	end

IronIsland_1F_Text_KRed1:
	.string "The mine is shaking! Rocks are breaking\n"
	.string "loose right above you!$"

IronIsland_1F_Text_KRed2:
	.string "The falling rocks were shattered to\n"
	.string "dust by a single bolt of lightning!$"

IronIsland_1F_Text_KRed3:
	.string "???: ......$"

IronIsland_1F_Text_KRed4:
	.string "???: ............$"

IronIsland_1F_Text_KRed5:
	.string "Pikachu: Pika!$"

IronIsland_1F_Text_KRed6:
	.string "He was gone before you could even ask\n"
	.string "for his name.$"
@ End of scene: Red
