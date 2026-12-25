GalacticHQ_4F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, GalacticHQ_4F_OnTransitionSN
	.byte 0

GalacticHQ_4F_Text_PtNpc1:
	.string "Cyrus: ...So, you’ve come. You heard my\n"
	.string "speech, I take it.\p"
	.string "Snicker... A big lie, of course.\p"
	.string "It’s true insofar as my intention is to\n"
	.string "create a new world.\p"
	.string "But that world isn’t for the likes of\n"
	.string "Team Galactic.\p"
	.string "I seek an entirely new world solely for\n"
	.string "myself.\p"
	.string "If not, it could never be the complete\n"
	.string "and perfect world.\p"
	.string "You’ve seen my minions of Team\n"
	.string "Galactic.\p"
	.string "You yourself must know that they are\n"
	.string "uniformly useless and incomplete.$"

GalacticHQ_4F_EventScript_PtNpc1::
	msgbox GalacticHQ_4F_Text_PtNpc1, MSGBOX_NPC
	end

GalacticHQ_4F_EventScript_PtSign1::
	msgbox GalacticHQ_4F_Text_PtSign1, MSGBOX_SIGN
	end

GalacticHQ_4F_Text_PtSign1:
	.string "Team Galactic Warp Panels!\p"
	.string "The green warp panel returns you to\n"
	.string "the ground floor.\p"
	.string "Onward to a new universe! -Team\n"
	.string "Galactic$"

GalacticHQ_4F_EventScript_PtSign2::
	msgbox GalacticHQ_4F_Text_PtSign2, MSGBOX_SIGN
	end

GalacticHQ_4F_Text_PtSign2:
	.string "Team Galactic Report$"

GalacticHQ_4F_OnTransitionSN:
	call GalacticHQ_4F_EventScript_SNVis_HQ_CYRUS
	end

GalacticHQ_4F_EventScript_SNVis_HQ_CYRUS:
	setflag FLAG_SN_HIDE_HQ_CYRUS
	goto_if_lt VAR_SINNOH_STORY, 31, GalacticHQ_4F_EventScript_SNVis_HQ_CYRUS_End
	goto_if_defeated TRAINER_ABIGAIL_5, GalacticHQ_4F_EventScript_SNVis_HQ_CYRUS_End
	clearflag FLAG_SN_HIDE_HQ_CYRUS
GalacticHQ_4F_EventScript_SNVis_HQ_CYRUS_End:
	return

GalacticHQ_4F_EventScript_SNCyrus::
	lock
	call GalacticHQ_4F_EventScript_KArcher
	faceplayer
	msgbox GalacticHQ_4F_EventScript_SNCyrus_Intro, MSGBOX_DEFAULT
	closemessage
	applymovement VAR_LAST_TALKED, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox GalacticHQ_4F_Text_SNIKnowWhy, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_ABIGAIL_5, GalacticHQ_4F_EventScript_SNCyrus_Defeat
	msgbox GalacticHQ_4F_EventScript_SNCyrus_Post, MSGBOX_DEFAULT
	giveitem ITEM_MASTER_BALL
	msgbox GalacticHQ_4F_EventScript_SNCyrus_Post2, MSGBOX_DEFAULT
	closemessage
	applymovement VAR_LAST_TALKED, Common_Movement_FacePlayer
	waitmovement 0
	msgbox GalacticHQ_4F_Text_SNWarpPanel, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_SN_HIDE_HQ_CYRUS
	setvar VAR_SINNOH_STORY, 32
	setflag FLAG_SN_GALACTIC_LEFT_LAKE_VALOR
	sn_walkto VAR_LAST_TALKED, 9, 3, SN_SPEED_NORMAL, 0, 0, 0
	waitmovement 0
	playse SE_EXIT
	removeobject VAR_LAST_TALKED
	release
	end
GalacticHQ_4F_EventScript_SNCyrus_Intro:
	.string "Cyrus: ...So, you’ve come. You heard my\n"
	.string "speech, I take it.\p"
	.string "Snicker... A big lie, of course.\p"
	.string "It’s true insofar as my intention is to\n"
	.string "create a new world.\p"
	.string "But that world isn’t for the likes of\n"
	.string "Team Galactic.\p"
	.string "I seek an entirely new world solely for\n"
	.string "myself.\p"
	.string "If not, it could never be the complete\n"
	.string "and perfect world.\p"
	.string "You’ve seen my minions of Team\n"
	.string "Galactic.\p"
	.string "You yourself must know that they are\n"
	.string "uniformly useless and incomplete.$"

GalacticHQ_4F_EventScript_SNCyrus_Defeat:
	.string "Cyrus: ...$"

GalacticHQ_4F_EventScript_SNCyrus_Post:
	.string "Cyrus: I see. You are indeed strong.\p"
	.string "And the basis of your power is your\n"
	.string "compassion toward POKéMON.\p"
	.string "...How wasteful... Such emotions are but\n"
	.string "mere illusions.\p"
	.string "And, like all illusions, they fade over\n"
	.string "time until death banishes them\l"
	.string "forever.\p"
	.string "That is why I have abandoned all\n"
	.string "emotions as useless sentimentality.\p"
	.string "...But that doesn’t matter. I doubt you\n"
	.string "will ever understand my position.\p"
	.string "That said, I recognize that you are\n"
	.string "strong and courageous to come alone.\p"
	.string "This is your reward.$"

GalacticHQ_4F_EventScript_SNCyrus_Post2:
	.string "Cyrus: The Master Ball is the ultimate\n"
	.string "POKé BALL.\p"
	.string "It will unfailingly catch any POKéMON\n"
	.string "in the wild.\p"
	.string "But it is not anything that I require.\p"
	.string "Unlike you Trainers, I do not make\n"
	.string "POKéMON my friends or partners.\p"
	.string "Unlike other Team Galactic members, I\n"
	.string "don’t use POKéMON as tools.\p"
	.string "Instead, I make the power of POKéMON\n"
	.string "my own.$"

GalacticHQ_4F_Text_SNIKnowWhy:
	.string "I know why you’re here. I can sense it\n"
	.string "in you.\p"
	.string "It’s about UXIE, MESPRIT, and AZELF,\n"
	.string "correct? You want to save them...\p"
	.string "I no longer have any need for them. I\n"
	.string "am finished with them.\p"
	.string "If your heart aches to save them, go\n"
	.string "right ahead. I couldn’t care less.\p"
	.string "It will save me the trouble of\n"
	.string "disposing of them.\p"
	.string "But, I must say... You are a remarkable\n"
	.string "specimen.\p"
	.string "Those POKéMON have nothing to do with\n"
	.string "you, do they?\p"
	.string "But still you came to rescue them out\n"
	.string "of pity?\p"
	.string "Such pitifully useless emotions... It’s\n"
	.string "illogical and irrational.\p"
	.string "Pity and compassion are products of\n"
	.string "the weak and faulty human heart.\p"
	.string "You were compelled to come here by\n"
	.string "such vacuous sentimentality!\p"
	.string "I will make you regret paying heed to\n"
	.string "your heart!$"

GalacticHQ_4F_Text_SNWarpPanel:
	.string "If you wish to save the POKéMON from\n"
	.string "the lakes, take the warp panel ahead.\p"
	.string "I am off to Mt. Coronet.\p"
	.string "I will ascend the mountain to its peak\n"
	.string "where destiny awaits me.\p"
	.string "It is there that I will create my new\n"
	.string "world...$"

@ Kanto scene: Archer

GalacticHQ_4F_EventScript_KArcherTalk::
	sn_talkto LOCALID_KANTO_HQ_CYRUS
	goto GalacticHQ_4F_EventScript_SNCyrus

GalacticHQ_4F_EventScript_KArcher::
	applymovement LOCALID_KANTO_HQ_CYRUS, Common_Movement_FaceRight
	waitmovement 0
	playbgm MUS_RG_ENCOUNTER_ROCKET, FALSE
	msgbox GalacticHQ_4F_Text_KArcher1, MSGBOX_DEFAULT
	msgbox GalacticHQ_4F_Text_KArcher2, MSGBOX_DEFAULT
	msgbox GalacticHQ_4F_Text_KArcher3, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_KANTO_HQ_ARCHER, Common_Movement_FaceDown
	waitmovement 0
	delay 20
	applymovement LOCALID_KANTO_HQ_ARCHER, Common_Movement_FaceLeft
	waitmovement 0
	msgbox GalacticHQ_4F_Text_KArcher4, MSGBOX_DEFAULT
	msgbox GalacticHQ_4F_Text_KArcher5, MSGBOX_DEFAULT
	msgbox GalacticHQ_4F_Text_KArcher6, MSGBOX_DEFAULT
	msgbox GalacticHQ_4F_Text_KArcher7, MSGBOX_DEFAULT
	closemessage
	sn_walkto LOCALID_KANTO_HQ_ARCHER, 10, 13, SN_SPEED_FAST, 0, 0, 0
	waitmovement LOCALID_KANTO_HQ_ARCHER
	removeobject LOCALID_KANTO_HQ_ARCHER
	fadedefaultbgm
	return

GalacticHQ_4F_Text_KArcher1:
	.string "Archer: I brought you men, machines,\n"
	.string "money. The lakes are empty, and your\p"
	.string "Chain is ready. Now keep your side of\n"
	.string "the deal, Cyrus. Open the way to\p"
	.string "Giovanni!$"

GalacticHQ_4F_Text_KArcher2:
	.string "Cyrus: Giovanni. The man who fell\n"
	.string "through a crack in the world, and whom\p"
	.string "you wish to have back.$"

GalacticHQ_4F_Text_KArcher3:
	.string "How sentimental. You are no different\n"
	.string "from the child standing behind you.$"

GalacticHQ_4F_Text_KArcher4:
	.string "Archer: You promised us a place in your\n"
	.string "new world!$"

GalacticHQ_4F_Text_KArcher5:
	.string "Cyrus: I promised you that this world\n"
	.string "would end. There will be no Team Rocket\p"
	.string "in the next one. No Team Galactic,\n"
	.string "either. No spirit at all.$"

GalacticHQ_4F_Text_KArcher6:
	.string "Archer: ...You never meant to...\p"
	.string "You’re insane! Rockets! We’re leaving!\n"
	.string "The deal is off!$"

GalacticHQ_4F_Text_KArcher7:
	.string "Archer: You haven’t seen the last of us,\n"
	.string "Cyrus. If that Chain can open the way,\p"
	.string "then I’ll be the one holding it!$"
@ End of scene: Archer
