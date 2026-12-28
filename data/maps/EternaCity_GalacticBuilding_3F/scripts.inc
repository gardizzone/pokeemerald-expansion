EternaCity_GalacticBuilding_3F_MapScripts::
	.byte 0

EternaCity_GalacticBuilding_3F_EventScript_GruntOrdinary::
	msgbox EternaCity_GalacticBuilding_3F_Text_GruntOrdinary, MSGBOX_NPC
	end

EternaCity_GalacticBuilding_3F_Text_GruntOrdinary:
	.string "Ordinary people like you can't\n"
	.string "understand TEAM GALACTIC's grand\l"
	.string "designs!\p"
	.string "Come to think of it... I don't even know\n"
	.string "what's going on...$"


EternaCity_GalacticBuilding_3F_EventScript_Grunt::
	trainerbattle_single TRAINER_BRENDAN_RUSTBORO_TREECKO, EternaCity_GalacticBuilding_3F_Text_GruntIntro, EternaCity_GalacticBuilding_3F_Text_GruntDefeat
	msgbox EternaCity_GalacticBuilding_3F_Text_GruntPost, MSGBOX_AUTOCLOSE
	end

EternaCity_GalacticBuilding_3F_Text_GruntIntro:
	.string "Why, thank you!\p"
	.string "We love it when people come to us to\n"
	.string "donate their POKéMON!$"

EternaCity_GalacticBuilding_3F_Text_GruntDefeat:
	.string "What do you think you're doing?!$"

EternaCity_GalacticBuilding_3F_Text_GruntPost:
	.string "You can catch POKéMON anywhere.\n"
	.string "What's so special about them?\p"
	.string "Trainers that lose theirs should quit\n"
	.string "whining and catch some more!$"


EternaCity_GalacticBuilding_3F_EventScript_Travon::
	trainerbattle_single TRAINER_BRENDAN_RUSTBORO_MUDKIP, EternaCity_GalacticBuilding_3F_Text_TravonIntro, EternaCity_GalacticBuilding_3F_Text_TravonDefeat
	msgbox EternaCity_GalacticBuilding_3F_Text_TravonPost, MSGBOX_AUTOCLOSE
	end

EternaCity_GalacticBuilding_3F_Text_TravonIntro:
	.string "Our mission is to implement our\n"
	.string "operations without question.\p"
	.string "It is all for the new world order that\n"
	.string "our boss will lead!$"

EternaCity_GalacticBuilding_3F_Text_TravonDefeat:
	.string "This won't go unpunished...$"

EternaCity_GalacticBuilding_3F_Text_TravonPost:
	.string "I'm willing to do anything to get ahead\n"
	.string "in TEAM GALACTIC.\p"
	.string "One day you'll see what we are all\n"
	.string "about.\p"
	.string "It's wonder, compassion, splendor,\n"
	.string "humor, power, awe, and tragedy!$"

@ Kanto scene: Ariana

EternaCity_GalacticBuilding_3F_EventScript_KAriana::
	lockall
	msgbox EternaCity_GalacticBuilding_3F_Text_KAriana1, MSGBOX_DEFAULT
	closemessage
	playbgm MUS_RG_ENCOUNTER_ROCKET, FALSE
	applymovement LOCALID_KANTO_ETERNA_ARIANA, Common_Movement_ExclamationMark
	waitmovement 0
	sn_walktoplayer LOCALID_KANTO_ETERNA_ARIANA, SN_SPEED_NORMAL, 0, 0
	waitmovement 0
	sn_playerface LOCALID_KANTO_ETERNA_ARIANA
	waitmovement 0
	msgbox EternaCity_GalacticBuilding_3F_Text_KAriana2, MSGBOX_DEFAULT
	msgbox EternaCity_GalacticBuilding_3F_Text_KAriana3, MSGBOX_DEFAULT
	msgbox EternaCity_GalacticBuilding_3F_Text_KAriana4, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_KANTO_ARIANA_1, EternaCity_GalacticBuilding_3F_Text_KAriana5
	msgbox EternaCity_GalacticBuilding_3F_Text_KAriana6, MSGBOX_DEFAULT
	msgbox EternaCity_GalacticBuilding_3F_Text_KAriana7, MSGBOX_DEFAULT
	setvar VAR_SN_K_ETERNA, 1
	closemessage
	sn_walkto LOCALID_KANTO_ETERNA_ARIANA, 4, 3, SN_SPEED_FAST, 0, 0, 0
	waitmovement LOCALID_KANTO_ETERNA_ARIANA
	removeobject LOCALID_KANTO_ETERNA_ARIANA
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_KANTO_ETERNA_GROWLITHE
	removeobject LOCALID_KANTO_ETERNA_VULPIX
	setflag FLAG_SN_HIDE_K_ETERNA_ARIANA
	fadescreenswapbuffers FADE_FROM_BLACK
	playmoncry SPECIES_GROWLITHE, CRY_MODE_NORMAL
	msgbox EternaCity_GalacticBuilding_3F_Text_KAriana8, MSGBOX_DEFAULT
	closemessage
	waitmoncry
	closemessage
	releaseall
	end

EternaCity_GalacticBuilding_3F_Text_KAriana1:
	.string "Ariana: Not so fast, little one.$"

EternaCity_GalacticBuilding_3F_Text_KAriana2:
	.string "Ariana: So you are the child Proton was\n"
	.string "laughing about. I am Ariana, an officer\p"
	.string "of Team Rocket.$"

EternaCity_GalacticBuilding_3F_Text_KAriana3:
	.string "Do you like my collection? Growlithe,\n"
	.string "Vulpix... All of them picked by hand in\p"
	.string "Kanto. Their Trainers cried so sweetly.$"

EternaCity_GalacticBuilding_3F_Text_KAriana4:
	.string "Galactic wants rare POKéMON for its\n"
	.string "research. We want something in return.\p"
	.string "It’s just business.$"

EternaCity_GalacticBuilding_3F_Text_KAriana5:
	.string "What a rude child you are!$"

EternaCity_GalacticBuilding_3F_Text_KAriana6:
	.string "Ariana: Hmph! Keep the beasts, if they\n"
	.string "mean so much to you. The deal is already\p"
	.string "done.$"

EternaCity_GalacticBuilding_3F_Text_KAriana7:
	.string "Galactic promised us something that\n"
	.string "can find a man who doesn’t want to be\p"
	.string "found. When he comes back, you’ll wish\n"
	.string "you had stayed home.$"

EternaCity_GalacticBuilding_3F_Text_KAriana8:
	.string "You opened the cages! The stolen Kanto\n"
	.string "POKéMON ran off to freedom.$"
@ End of scene: Ariana
