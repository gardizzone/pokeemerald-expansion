SpearPillar_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SpearPillar_OnTransitionSN
	map_script MAP_SCRIPT_ON_FRAME_TABLE, SpearPillar_OnFrameKanto
	.byte 0

SpearPillar_OnFrameKanto:
	map_script_2 VAR_SN_K_DISTORTION, 4, SpearPillar_EventScript_KReturn
	.2byte 0

SpearPillar_Text_PtNpc1_0:
	.string "We are not capable of slowing you.\p"
	.string "We will let you pass so you can get\n"
	.string "pulverized by our bosses!$"

SpearPillar_EventScript_PtNpc1::
	lock
	faceplayer
	msgbox SpearPillar_Text_PtNpc1_0, MSGBOX_DEFAULT
	release
	end

SpearPillar_Text_PtNpc2_0:
	.string "Mars: I’m surprised you made it here.\n"
	.string "You can stay if you won’t meddle.$"

SpearPillar_EventScript_PtNpc2::
	lock
	faceplayer
	msgbox SpearPillar_Text_PtNpc2_0, MSGBOX_DEFAULT
	release
	end

SpearPillar_Text_PtNpc3_0:
	.string "We are not capable of slowing you.\p"
	.string "We will let you pass so you can get\n"
	.string "pulverized by our bosses!$"

SpearPillar_EventScript_PtNpc3::
	lock
	faceplayer
	msgbox SpearPillar_Text_PtNpc3_0, MSGBOX_DEFAULT
	release
	end

SpearPillar_Text_PtNpc4_0:
	.string "Jupiter: Be quiet and watch what our\n"
	.string "boss is about to do.$"

SpearPillar_EventScript_PtNpc4::
	lock
	faceplayer
	msgbox SpearPillar_Text_PtNpc4_0, MSGBOX_DEFAULT
	release
	end

SpearPillar_OnTransitionSN:
	call Sinnoh_EventScript_LegendVis_RAYQUAZA
	call SpearPillar_EventScript_SNVis_SP_BARRY
	call SpearPillar_EventScript_SNVis_SP_GRUNT1
	call SpearPillar_EventScript_SNVis_SP_GRUNT2
	call SpearPillar_EventScript_SNVis_SP_MARS
	call SpearPillar_EventScript_SNVis_SP_JUPITER
	call SpearPillar_EventScript_SNVis_SP_CYRUS
	call SpearPillar_EventScript_SNVis_DIALGA
	call SpearPillar_EventScript_SNVis_PALKIA
	call SpearPillar_EventScript_KRiftVisible
	end

SpearPillar_EventScript_SNVis_SP_GRUNT1:
	setflag FLAG_SN_HIDE_SP_GRUNT1
	goto_if_lt VAR_SINNOH_STORY, 32, SpearPillar_EventScript_SNVis_SP_GRUNT1_End
	goto_if_ge VAR_SINNOH_STORY, 33, SpearPillar_EventScript_SNVis_SP_GRUNT1_End
	goto_if_defeated TRAINER_DYLAN_1, SpearPillar_EventScript_SNVis_SP_GRUNT1_End
	clearflag FLAG_SN_HIDE_SP_GRUNT1
SpearPillar_EventScript_SNVis_SP_GRUNT1_End:
	return

SpearPillar_EventScript_SNVis_SP_GRUNT2:
	setflag FLAG_SN_HIDE_SP_GRUNT2
	goto_if_lt VAR_SINNOH_STORY, 32, SpearPillar_EventScript_SNVis_SP_GRUNT2_End
	goto_if_ge VAR_SINNOH_STORY, 33, SpearPillar_EventScript_SNVis_SP_GRUNT2_End
	goto_if_defeated TRAINER_DYLAN_2, SpearPillar_EventScript_SNVis_SP_GRUNT2_End
	clearflag FLAG_SN_HIDE_SP_GRUNT2
SpearPillar_EventScript_SNVis_SP_GRUNT2_End:
	return

SpearPillar_EventScript_SNVis_SP_MARS:
	setflag FLAG_SN_HIDE_SP_MARS
	goto_if_lt VAR_SINNOH_STORY, 32, SpearPillar_EventScript_SNVis_SP_MARS_End
	goto_if_ge VAR_SINNOH_STORY, 33, SpearPillar_EventScript_SNVis_SP_MARS_End
	goto_if_defeated TRAINER_DYLAN_3, SpearPillar_EventScript_SNVis_SP_MARS_End
	clearflag FLAG_SN_HIDE_SP_MARS
SpearPillar_EventScript_SNVis_SP_MARS_End:
	return

SpearPillar_EventScript_SNVis_SP_JUPITER:
	setflag FLAG_SN_HIDE_SP_JUPITER
	goto_if_lt VAR_SINNOH_STORY, 32, SpearPillar_EventScript_SNVis_SP_JUPITER_End
	goto_if_ge VAR_SINNOH_STORY, 33, SpearPillar_EventScript_SNVis_SP_JUPITER_End
	goto_if_defeated TRAINER_DYLAN_4, SpearPillar_EventScript_SNVis_SP_JUPITER_End
	clearflag FLAG_SN_HIDE_SP_JUPITER
SpearPillar_EventScript_SNVis_SP_JUPITER_End:
	return

SpearPillar_EventScript_SNVis_SP_CYRUS:
	setflag FLAG_SN_HIDE_SP_CYRUS
	goto_if_lt VAR_SINNOH_STORY, 32, SpearPillar_EventScript_SNVis_SP_CYRUS_End
	goto_if_ge VAR_SINNOH_STORY, 33, SpearPillar_EventScript_SNVis_SP_CYRUS_End
	goto_if_ge VAR_SN_K_DISTORTION, 1, SpearPillar_EventScript_SNVis_SP_CYRUS_End
	clearflag FLAG_SN_HIDE_SP_CYRUS
SpearPillar_EventScript_SNVis_SP_CYRUS_End:
	return

SpearPillar_EventScript_SNVis_DIALGA:
	setflag FLAG_SN_HIDE_DIALGA
	goto_if_unset FLAG_SYS_GAME_CLEAR, SpearPillar_EventScript_SNVis_DIALGA_End
	checkitem ITEM_ADAMANT_ORB
	goto_if_eq VAR_RESULT, FALSE, SpearPillar_EventScript_SNVis_DIALGA_End
	goto_if_set FLAG_SN_DONE_DIALGA, SpearPillar_EventScript_SNVis_DIALGA_End
	clearflag FLAG_SN_HIDE_DIALGA
SpearPillar_EventScript_SNVis_DIALGA_End:
	return

SpearPillar_EventScript_SNVis_PALKIA:
	setflag FLAG_SN_HIDE_PALKIA
	goto_if_unset FLAG_SYS_GAME_CLEAR, SpearPillar_EventScript_SNVis_PALKIA_End
	checkitem ITEM_LUSTROUS_ORB
	goto_if_eq VAR_RESULT, FALSE, SpearPillar_EventScript_SNVis_PALKIA_End
	goto_if_set FLAG_SN_DONE_PALKIA, SpearPillar_EventScript_SNVis_PALKIA_End
	clearflag FLAG_SN_HIDE_PALKIA
SpearPillar_EventScript_SNVis_PALKIA_End:
	return

SpearPillar_EventScript_SNSP_GRUNT1::
	trainerbattle_single TRAINER_DYLAN_1, SpearPillar_EventScript_SNSP_GRUNT1_Intro, SpearPillar_EventScript_SNSP_GRUNT1_Defeat, SpearPillar_EventScript_SNSP_GRUNT1_Won
	end

SpearPillar_EventScript_SNSP_GRUNT1_Won:
	lock
	msgbox SpearPillar_EventScript_SNSP_GRUNT1_Post, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_SN_HIDE_SP_GRUNT1
	fadescreen FADE_FROM_BLACK
	release
	end
SpearPillar_EventScript_SNSP_GRUNT1_Intro:
	.string "You won’t get past us!$"

SpearPillar_EventScript_SNSP_GRUNT1_Defeat:
	.string "No way...!$"

SpearPillar_EventScript_SNSP_GRUNT1_Post:
	.string "Our boss will create a new world!$"

SpearPillar_EventScript_SNSP_GRUNT2::
	trainerbattle_single TRAINER_DYLAN_2, SpearPillar_EventScript_SNSP_GRUNT2_Intro, SpearPillar_EventScript_SNSP_GRUNT2_Defeat, SpearPillar_EventScript_SNSP_GRUNT2_Won
	end

SpearPillar_EventScript_SNSP_GRUNT2_Won:
	lock
	msgbox SpearPillar_EventScript_SNSP_GRUNT2_Post, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_SN_HIDE_SP_GRUNT2
	fadescreen FADE_FROM_BLACK
	release
	end
SpearPillar_EventScript_SNSP_GRUNT2_Intro:
	.string "Not one step further!$"

SpearPillar_EventScript_SNSP_GRUNT2_Defeat:
	.string "No way...!$"

SpearPillar_EventScript_SNSP_GRUNT2_Post:
	.string "Gah... The boss won’t like this...$"

SpearPillar_EventScript_SNSP_MARS::
	trainerbattle_single TRAINER_DYLAN_3, SpearPillar_EventScript_SNSP_MARS_Intro, SpearPillar_EventScript_SNSP_MARS_Defeat, SpearPillar_EventScript_SNSP_MARS_Won
	end

SpearPillar_EventScript_SNSP_MARS_Won:
	lock
	msgbox SpearPillar_EventScript_SNSP_MARS_Post, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_SN_HIDE_SP_MARS
	fadescreen FADE_FROM_BLACK
	release
	end
SpearPillar_EventScript_SNSP_MARS_Intro:
	.string "Mars: Where do you think you’re going?\n"
	.string "I won’t let you disturb our boss.\p"
	.string "If you’re not going to listen, you’ll\n"
	.string "have to go through me first.\p"
	.string "After all, you’ve made me look bad more\n"
	.string "times than I care to remember!$"

SpearPillar_EventScript_SNSP_MARS_Defeat:
	.string "No way...!$"

SpearPillar_EventScript_SNSP_MARS_Post:
	.string "Mars: I’m surprised you made it here.\n"
	.string "You can stay if you won’t meddle.$"

SpearPillar_EventScript_SNSP_JUPITER::
	trainerbattle_single TRAINER_DYLAN_4, SpearPillar_EventScript_SNSP_JUPITER_Intro, SpearPillar_EventScript_SNSP_JUPITER_Defeat, SpearPillar_EventScript_SNSP_JUPITER_Won
	end

SpearPillar_EventScript_SNSP_JUPITER_Won:
	lock
	msgbox SpearPillar_EventScript_SNSP_JUPITER_Post, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_SN_HIDE_SP_JUPITER
	fadescreen FADE_FROM_BLACK
	release
	end
SpearPillar_EventScript_SNSP_JUPITER_Intro:
	.string "Jupiter: And I’ll be next.\p"
	.string "You might be tough, but this time, the\n"
	.string "gloves are coming off!$"

SpearPillar_EventScript_SNSP_JUPITER_Defeat:
	.string "No way...!$"

SpearPillar_EventScript_SNSP_JUPITER_Post:
	.string "Jupiter: Be quiet and watch what our\n"
	.string "boss is about to do.$"

SpearPillar_EventScript_SNCyrus::
	lock
	faceplayer
	msgbox SpearPillar_EventScript_SNCyrus_T1, MSGBOX_DEFAULT
	closemessage
	goto SpearPillar_EventScript_KRiftOpens

SpearPillar_EventScript_SNCyrus_T1:
	.string "Cyrus: ... ...\p"
	.string "Everything is ready for the creation\n"
	.string "of a new world.\p"
	.string "Now, all will end. And everything will\n"
	.string "begin.\p"
	.string "With this, the Red Chain made from the\n"
	.string "crystals of the three lake POKéMON...\p"
	.string "And this, the Red Chain I replicated\n"
	.string "with technological means...\p"
	.string "With these Red Chains I will pry open\n"
	.string "the portal to another dimension.\p"
	.string "I command that you unleash your power\n"
	.string "for me...$"

SpearPillar_EventScript_SNCyrus_T2:
	.string "Cyrus: I’ve waited so long for this\n"
	.string "moment, DIALGA and PALKIA.\p"
	.string "Shaping this world is a double spiral of\n"
	.string "time and space.\p"
	.string "Yes, the very things that you have the\n"
	.string "ability to control!\p"
	.string "You will do my bidding! I will have your\n"
	.string "abilities as mine!\p"
	.string "With the power I wield, I will create an\n"
	.string "entirely new world!$"

SpearPillar_EventScript_SNCyrus_T4:
	.string "Cyrus: Interesting.\p"
	.string "So, there is a POKéMON that can only\n"
	.string "appear as a shadow.$"

SpearPillar_EventScript_SNDIALGA::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_DIALGA, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	setwildbattle SPECIES_DIALGA, 70
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, SpearPillar_EventScript_SNDIALGA_Ran
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, SpearPillar_EventScript_SNDIALGA_Ran
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, SpearPillar_EventScript_SNDIALGA_Beaten
	setflag FLAG_SN_DONE_DIALGA
	setflag FLAG_SN_HIDE_DIALGA
	goto Common_EventScript_RemoveStaticPokemon
	end

SpearPillar_EventScript_SNDIALGA_Beaten:
	@ it comes back, as in Platinum
	setflag FLAG_SN_HIDE_DIALGA
	goto Common_EventScript_RemoveStaticPokemon
	end

SpearPillar_EventScript_SNDIALGA_Ran:
	setvar VAR_0x8004, SPECIES_DIALGA
	goto Common_EventScript_LegendaryFlewAway
	end

SpearPillar_EventScript_SNPALKIA::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_PALKIA, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	setwildbattle SPECIES_PALKIA, 70
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, SpearPillar_EventScript_SNPALKIA_Ran
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, SpearPillar_EventScript_SNPALKIA_Ran
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, SpearPillar_EventScript_SNPALKIA_Beaten
	setflag FLAG_SN_DONE_PALKIA
	setflag FLAG_SN_HIDE_PALKIA
	goto Common_EventScript_RemoveStaticPokemon
	end

SpearPillar_EventScript_SNPALKIA_Beaten:
	@ it comes back, as in Platinum
	setflag FLAG_SN_HIDE_PALKIA
	goto Common_EventScript_RemoveStaticPokemon
	end

SpearPillar_EventScript_SNPALKIA_Ran:
	setvar VAR_0x8004, SPECIES_PALKIA
	goto Common_EventScript_LegendaryFlewAway
	end

SpearPillar_EventScript_SNSPGrunts::
	goto_if_set FLAG_SN_HIDE_SP_GRUNT1, SpearPillar_EventScript_SNSPGrunts_End
	lockall
	applymovement LOCALID_SN_SP_GRUNT_F, Common_Movement_WalkInPlaceRight
	applymovement LOCALID_SN_SP_GRUNT_M, Common_Movement_WalkInPlaceLeft
	waitmovement 0
	setvar VAR_0x8004, PARTY_SIZE
	specialvar VAR_RESULT, CountPartyAliveNonEggMons_IgnoreVar0x8004Slot
	goto_if_lt VAR_RESULT, 2, SpearPillar_EventScript_SNSPGruntsOnlyOne
	msgbox SpearPillar_Text_SNGruntsIntro, MSGBOX_DEFAULT
	closemessage
	trainerbattle_two_trainers_sn TRAINER_DYLAN_1, SpearPillar_EventScript_SNSPGrunts_DA, TRAINER_DYLAN_2, SpearPillar_EventScript_SNSPGrunts_DB
	msgbox SpearPillar_EventScript_SNSPGrunts_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_SN_SP_GRUNT_F
	removeobject LOCALID_SN_SP_GRUNT_M
	setflag FLAG_SN_HIDE_SP_GRUNT1
	setflag FLAG_SN_HIDE_SP_GRUNT2
	fadescreen FADE_FROM_BLACK
	releaseall
SpearPillar_EventScript_SNSPGrunts_End:
	end

SpearPillar_EventScript_SNSPGruntsOnlyOne:
	msgbox SpearPillar_Text_SNGruntsOnlyOne, MSGBOX_DEFAULT
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkDown
	waitmovement 0
	applymovement LOCALID_SN_SP_GRUNT_F, Common_Movement_FaceDown
	applymovement LOCALID_SN_SP_GRUNT_M, Common_Movement_FaceDown
	waitmovement 0
	releaseall
	end

SpearPillar_Text_SNGruntsIntro:
	.string "Our boss is about to do something\n"
	.string "spectacular!\p"
	.string "Don’t get in the way! Of course you\n"
	.string "will, won’t you?\p"
	.string "That’s why the two of us will team up to\n"
	.string "take you down in an epic duel!$"

SpearPillar_Text_SNGruntsOnlyOne:
	.string "Our boss is about to do something\n"
	.string "spectacular!\p"
	.string "Don’t get in the way! Of course you\n"
	.string "will, won’t you?\p"
	.string "That’s why the two of us will team up to\n"
	.string "take you down in an epic duel!\p"
	.string "What? You only have one POKéMON? Bah,\n"
	.string "come back when you’re ready!$"

SpearPillar_EventScript_SNSPGrunts_DA:
	.string "Grunt: No way...!$"

SpearPillar_EventScript_SNSPGrunts_DB:
	.string "Grunt: We lost...?!$"

SpearPillar_EventScript_SNSPGrunts_After:
	.string "We are not capable of slowing you.\p"
	.string "We will let you pass so you can get\n"
	.string "pulverized by our bosses!$"

SpearPillar_EventScript_SNSPCommanders::
	goto_if_set FLAG_SN_HIDE_SP_MARS, SpearPillar_EventScript_SNSPCommanders_End
	lockall
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_SN_SP_MARS, Common_Movement_ExclamationMark
	applymovement LOCALID_SN_SP_JUPITER, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox SpearPillar_EventScript_SNSPCommanders_T1, MSGBOX_DEFAULT
	msgbox SpearPillar_EventScript_SNSPCommanders_T2, MSGBOX_DEFAULT
	closemessage
	playbgm MUS_DP_RIVAL, FALSE
	msgbox SpearPillar_EventScript_SNSPCommanders_T3, MSGBOX_DEFAULT
	closemessage
	clearflag FLAG_SN_HIDE_SP_BARRY
	addobject LOCALID_SN_SP_BARRY
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_eq VAR_0x8004, 11, SpearPillar_EventScript_SNSPCommanders_BarryBelow
	applymovement LOCALID_SN_SP_BARRY, SpearPillar_EventScript_SNSPCommanders_MBarrySide
	waitmovement 0
	goto_if_lt VAR_0x8004, 11, SpearPillar_EventScript_SNSPCommanders_FaceRight
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	applymovement LOCALID_SN_SP_BARRY, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	goto SpearPillar_EventScript_SNSPCommanders_Talk
SpearPillar_EventScript_SNSPCommanders_FaceRight:
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	applymovement LOCALID_SN_SP_BARRY, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	goto SpearPillar_EventScript_SNSPCommanders_Talk
SpearPillar_EventScript_SNSPCommanders_BarryBelow:
	applymovement LOCALID_SN_SP_BARRY, SpearPillar_EventScript_SNSPCommanders_MBarryBelow
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
SpearPillar_EventScript_SNSPCommanders_Talk:
	msgbox SpearPillar_EventScript_SNSPCommanders_T4, MSGBOX_DEFAULT
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_SN_SP_BARRY, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox SpearPillar_EventScript_SNSPCommanders_T5, MSGBOX_DEFAULT
	msgbox SpearPillar_EventScript_SNSPCommanders_T6, MSGBOX_DEFAULT
	closemessage
	switch VAR_STARTER_MON
	case 1, SpearPillar_EventScript_SNSPCommanders_P1
	case 2, SpearPillar_EventScript_SNSPCommanders_P2
	setfollowernpc LOCALID_SN_SP_BARRY, FNPC_ALL_LAND, 0, PARTNER_BARRY_CHIMCHAR
	goto SpearPillar_EventScript_SNSPCommanders_Battle
SpearPillar_EventScript_SNSPCommanders_P1:
	setfollowernpc LOCALID_SN_SP_BARRY, FNPC_ALL_LAND, 0, PARTNER_BARRY_PIPLUP
	goto SpearPillar_EventScript_SNSPCommanders_Battle
SpearPillar_EventScript_SNSPCommanders_P2:
	setfollowernpc LOCALID_SN_SP_BARRY, FNPC_ALL_LAND, 0, PARTNER_BARRY_TURTWIG
SpearPillar_EventScript_SNSPCommanders_Battle:
	trainerbattle_two_trainers_sn TRAINER_DYLAN_3, SpearPillar_EventScript_SNSPCommanders_DA, TRAINER_DYLAN_4, SpearPillar_EventScript_SNSPCommanders_DB
	getplayerxy VAR_0x8004, VAR_0x8005
	addvar VAR_0x8005, 1
	destroyfollowernpc
	setobjectxyperm LOCALID_SN_SP_BARRY, VAR_0x8004, VAR_0x8005
	clearflag FLAG_SN_HIDE_SP_BARRY
	addobject LOCALID_SN_SP_BARRY
SpearPillar_EventScript_SNSPCommanders_Won:
	msgbox SpearPillar_EventScript_SNSPCommanders_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_SN_SP_MARS
	removeobject LOCALID_SN_SP_JUPITER
	setflag FLAG_SN_HIDE_SP_MARS
	setflag FLAG_SN_HIDE_SP_JUPITER
	fadescreen FADE_FROM_BLACK
	applymovement LOCALID_SN_SP_BARRY, Common_Movement_FacePlayer
	waitmovement 0
	msgbox SpearPillar_EventScript_SNSPCommanders_T7, MSGBOX_DEFAULT
	special HealPlayerParty
	playfanfare MUS_HEAL
	waitfanfare
	msgbox SpearPillar_EventScript_SNSPCommanders_T8, MSGBOX_DEFAULT
	msgbox SpearPillar_EventScript_SNSPCommanders_T9, MSGBOX_DEFAULT
	closemessage
	fadedefaultbgm
	releaseall
SpearPillar_EventScript_SNSPCommanders_End:
	end

SpearPillar_EventScript_SNSPBarryTalk::
	lock
	faceplayer
	msgbox SpearPillar_EventScript_SNSPCommanders_T9, MSGBOX_DEFAULT
	release
	end

SpearPillar_EventScript_SNSPCommanders_MBarryBelow:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

SpearPillar_EventScript_SNSPCommanders_MBarrySide:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

SpearPillar_EventScript_SNSPCommanders_T1:
	.string "Mars: Where do you think you’re going?\n"
	.string "I won’t let you disturb our boss.\p"
	.string "If you’re not going to listen, you’ll\n"
	.string "have to go through me first.\p"
	.string "After all, you’ve made me look bad more\n"
	.string "times than I care to remember!$"

SpearPillar_EventScript_SNSPCommanders_T2:
	.string "Jupiter: And I’ll be next.\p"
	.string "You might be tough, but this time, the\n"
	.string "gloves are coming off!$"

SpearPillar_EventScript_SNSPCommanders_T3:
	.string "BARRY: Hold on one second!\p"
	.string "Don’t you start the party without me!$"

SpearPillar_EventScript_SNSPCommanders_T4:
	.string "BARRY: Remember me? I’m here to get my\n"
	.string "revenge!$"

SpearPillar_EventScript_SNSPCommanders_T5:
	.string "Jupiter: Huh?$"

SpearPillar_EventScript_SNSPCommanders_T6:
	.string "Jupiter: Ha! If it isn’t that little boy.\p"
	.string "The little crybaby from Lake Acuity.\p"
	.string "Did you toughen up a bit? Sure, let’s\n"
	.string "battle two-on-two!$"

SpearPillar_EventScript_SNSPCommanders_T7:
	.string "BARRY: ...Heh. My POKéMON are tough,\n"
	.string "right?\p"
	.string "I can get even tougher!\p"
	.string "...But, you know, that’s it for us. We’ve\n"
	.string "hit the wall...\p"
	.string "{PLAYER}, I’ll help you with this!$"

SpearPillar_EventScript_SNSPCommanders_T8:
	.string "BARRY fully healed {PLAYER}’s POKéMON!$"

SpearPillar_EventScript_SNSPCommanders_T9:
	.string "BARRY: Hey, {PLAYER}! This is it! It’s\n"
	.string "your show now!$"

SpearPillar_EventScript_SNSPCommanders_DA:
	.string "Mars: Oh, come on! Not again!$"

SpearPillar_EventScript_SNSPCommanders_DB:
	.string "Jupiter: Gah... you two are tough.$"

SpearPillar_EventScript_SNSPCommanders_After:
	.string "Jupiter: Fine. Go on ahead... Our boss\n"
	.string "will finish you off anyway!$"

SpearPillar_EventScript_SNVis_SP_BARRY:
	setflag FLAG_SN_HIDE_SP_BARRY
	goto SpearPillar_EventScript_SNVis_SP_BARRY_End
	clearflag FLAG_SN_HIDE_SP_BARRY
SpearPillar_EventScript_SNVis_SP_BARRY_End:
	return

@ Kanto scene: Rift

SpearPillar_EventScript_KRiftVisible::
	setflag FLAG_SN_HIDE_K_SP_CYNTHIA
	goto_if_lt VAR_SN_K_DISTORTION, 1, SpearPillar_EventScript_KRiftVisibleEnd
	goto_if_ge VAR_SN_K_DISTORTION, 4, SpearPillar_EventScript_KRiftVisibleEnd
	clearflag FLAG_SN_HIDE_K_SP_CYNTHIA

SpearPillar_EventScript_KRiftVisibleEnd::
	return

SpearPillar_EventScript_KRiftOpens::
	playmoncry SPECIES_HOUNDOOM, CRY_MODE_ENCOUNTER
	addobject LOCALID_KANTO_SP_ARCHER
	playbgm MUS_RG_ENCOUNTER_ROCKET, FALSE
	msgbox SpearPillar_Text_KRift1, MSGBOX_DEFAULT
	closemessage
	waitmoncry
	applymovement LOCALID_KANTO_SP_CYRUS, Common_Movement_FacePlayer
	waitmovement 0
	applymovement LOCALID_KANTO_SP_CYRUS, Common_Movement_ExclamationMark
	waitmovement 0
	sn_walkto LOCALID_KANTO_SP_ARCHER, 13, 13, SN_SPEED_FASTER, 0, 0, 0
	waitmovement 0
	applymovement LOCALID_KANTO_SP_ARCHER, Common_Movement_FaceUp
	waitmovement 0
	msgbox SpearPillar_Text_KRift2, MSGBOX_DEFAULT
	playse SE_M_THUNDERBOLT
	closemessage
	fadescreen FADE_TO_WHITE
	fadescreen FADE_FROM_WHITE
	msgbox SpearPillar_Text_KRift3, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_KANTO_SP_CYRUS, Common_Movement_FaceLeft
	waitmovement 0
	msgbox SpearPillar_Text_KRift4, MSGBOX_DEFAULT
	playse SE_M_FAINT_ATTACK
	closemessage
	sn_walkto LOCALID_KANTO_SP_ARCHER, 11, 17, SN_SPEED_FASTER, 0, 0, 0
	waitmovement 0
	msgbox SpearPillar_Text_KRift5, MSGBOX_DEFAULT
	closemessage
	sn_walkto LOCALID_KANTO_SP_ARCHER, 14, 21, SN_SPEED_FASTER, 0, 0, 0
	waitmovement LOCALID_KANTO_SP_ARCHER
	removeobject LOCALID_KANTO_SP_ARCHER
	applymovement LOCALID_KANTO_SP_CYRUS, Common_Movement_FacePlayer
	waitmovement 0
	msgbox SpearPillar_EventScript_SNCyrus_T2, MSGBOX_DEFAULT
	closemessage
	playse SE_M_EARTHQUAKE
	fadescreen FADE_TO_WHITE
	addobject LOCALID_KANTO_SP_DIALGA
	addobject LOCALID_KANTO_SP_PALKIA
	playbgm MUS_DP_LEGEND_APPEARS, FALSE
	fadescreen FADE_FROM_WHITE
	playmoncry SPECIES_DIALGA, CRY_MODE_ENCOUNTER
	waitmoncry
	playmoncry SPECIES_PALKIA, CRY_MODE_ENCOUNTER
	waitmoncry
	msgbox SpearPillar_Text_KRift6, MSGBOX_DEFAULT
	closemessage
	closemessage
	fadescreen FADE_TO_BLACK
	playbgm MUS_PL_GIRATINA_APPEARS_1, FALSE
	playmoncry SPECIES_GIRATINA, CRY_MODE_ENCOUNTER
	waitmoncry
	fadescreen FADE_FROM_BLACK
	applymovement LOCALID_KANTO_SP_CYRUS, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox SpearPillar_EventScript_SNCyrus_T4, MSGBOX_DEFAULT
	closemessage
	playse SE_M_FAINT_ATTACK
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_KANTO_SP_CYRUS
	removeobject LOCALID_KANTO_SP_DIALGA
	removeobject LOCALID_KANTO_SP_PALKIA
	setflag FLAG_SN_HIDE_SP_CYRUS
	playmoncry SPECIES_GIRATINA, CRY_MODE_ROAR_1
	waitmoncry
	fadescreen FADE_FROM_BLACK
	msgbox SpearPillar_Text_KRift7, MSGBOX_DEFAULT
	closemessage
	setobjectxyperm LOCALID_KANTO_SP_CYNTHIA, 14, 21
	addobject LOCALID_KANTO_SP_CYNTHIA
	fadedefaultbgm
	msgbox SpearPillar_Text_KRift8, MSGBOX_DEFAULT
	closemessage
	sn_walktoplayer LOCALID_KANTO_SP_CYNTHIA, SN_SPEED_FAST, 0, 0
	waitmovement 0
	sn_playerface LOCALID_KANTO_SP_CYNTHIA
	waitmovement 0
	msgbox SpearPillar_Text_KRift9, MSGBOX_DEFAULT
	msgbox SpearPillar_Text_KRift10, MSGBOX_DEFAULT
	closemessage
	addobject LOCALID_KANTO_SP_LANCE
	addobject LOCALID_KANTO_SP_BARRY
	sn_walkto LOCALID_KANTO_SP_LANCE, 13, 16, SN_SPEED_FAST, 0, 0, 0
	sn_walkto LOCALID_KANTO_SP_BARRY, 15, 16, SN_SPEED_FAST, 0, 0, 1
	waitmovement 0
	waitmovement LOCALID_KANTO_SP_LANCE
	msgbox SpearPillar_Text_KRift11, MSGBOX_DEFAULT
	msgbox SpearPillar_Text_KRift12, MSGBOX_DEFAULT
	closemessage
	sn_playerface LOCALID_KANTO_SP_CYNTHIA
	waitmovement 0
	msgbox SpearPillar_Text_KRift13, MSGBOX_DEFAULT
	setvar VAR_SN_K_DISTORTION, 1
	closemessage
	goto SpearPillar_EventScript_KRiftEnter

SpearPillar_EventScript_KRift::
	lock
	faceplayer
	special HealPlayerParty
	msgbox SpearPillar_Text_KRift14, MSGBOX_YESNO
	closemessage
	goto_if_eq VAR_RESULT, NO, SpearPillar_EventScript_KRiftWait
	closemessage
	goto SpearPillar_EventScript_KRiftEnter

SpearPillar_EventScript_KRiftWait::
	msgbox SpearPillar_Text_KRift15, MSGBOX_DEFAULT
	closemessage
	closemessage
	release
	end

SpearPillar_EventScript_KRiftEnter::
	playse SE_WARP_IN
	fadescreen FADE_TO_WHITE
	warp MAP_DISTORTION_WORLD, 23, 46
	waitstate
	releaseall
	end

SpearPillar_Text_KRift1:
	.string "Archer: I’ll be taking that Chain!$"

SpearPillar_Text_KRift2:
	.string "Archer: Nobody move! With this, I can\n"
	.string "bring Giovanni home! Open, I order you!\p"
	.string "OPEN!$"

SpearPillar_Text_KRift3:
	.string "Archer: Aaargh! It burns! It won’t... it\n"
	.string "won’t listen to me!$"

SpearPillar_Text_KRift4:
	.string "Cyrus: Naturally. The Red Chain answers\n"
	.string "only to a will without desire. Yours\p"
	.string "drips with longing. Be gone.$"

SpearPillar_Text_KRift5:
	.string "Archer: Giovanni... forgive me...$"

SpearPillar_Text_KRift6:
	.string "Cyrus: Yes... Yes! Time and space, bent\n"
	.string "to a single mind! The new world begins...$"

SpearPillar_Text_KRift7:
	.string "The giant shadow swallowed Cyrus\n"
	.string "whole! Where he stood, a hole is torn in\p"
	.string "the air itself.$"

SpearPillar_Text_KRift8:
	.string "Cynthia: {PLAYER}!$"

SpearPillar_Text_KRift9:
	.string "Cynthia: I’m too late to stop him... but\n"
	.string "not too late to bring him back.$"

SpearPillar_Text_KRift10:
	.string "That shadow was the third dragon, the\n"
	.string "one the old stories are afraid to name.\p"
	.string "It lives on the other side of our world,\n"
	.string "where time doesn’t flow and space isn’t\p"
	.string "fixed.$"

SpearPillar_Text_KRift11:
	.string "Lance: The Commanders have\n"
	.string "surrendered. Archer slipped past us.\p"
	.string "...What in the name of all Dragons is\n"
	.string "that hole?$"

SpearPillar_Text_KRift12:
	.string "Barry: Whoa! You’re going IN there?\n"
	.string "Then I’m coming, t...\p"
	.string "...No. Somebody has to keep this side\n"
	.string "safe. Go, {PLAYER}! I’ve got your back!$"

SpearPillar_Text_KRift13:
	.string "Cynthia: If that hole isn’t closed, both\n"
	.string "worlds will fall apart. Come with me!$"

SpearPillar_Text_KRift14:
	.string "Cynthia: Your POKéMON are rested. The\n"
	.string "rift is still open. Shall we go back in?$"

SpearPillar_Text_KRift15:
	.string "Cynthia: Prepare well, but hurry. The\n"
	.string "hole is getting wider.$"
@ End of scene: Rift

@ Kanto scene: Return

SpearPillar_EventScript_KReturn::
	lockall
	applymovement LOCALID_PLAYER, Common_Movement_FaceDown
	addobject LOCALID_KANTO_SP_LANCE
	addobject LOCALID_KANTO_SP_BARRY
	applymovement LOCALID_KANTO_SP_BARRY, Common_Movement_ExclamationMark
	waitmovement 0
	sn_walkto LOCALID_KANTO_SP_BARRY, 15, 16, SN_SPEED_FASTER, 0, 0, 0
	sn_walkto LOCALID_KANTO_SP_LANCE, 13, 16, SN_SPEED_NORMAL, 0, 0, 1
	waitmovement 0
	waitmovement LOCALID_KANTO_SP_BARRY
	msgbox SpearPillar_Text_KReturn1, MSGBOX_DEFAULT
	msgbox SpearPillar_Text_KReturn2, MSGBOX_DEFAULT
	msgbox SpearPillar_Text_KReturn3, MSGBOX_DEFAULT
	msgbox SpearPillar_Text_KReturn4, MSGBOX_DEFAULT
	msgbox SpearPillar_Text_KReturn5, MSGBOX_DEFAULT
	msgbox SpearPillar_Text_KReturn6, MSGBOX_DEFAULT
	msgbox SpearPillar_Text_KReturn7, MSGBOX_DEFAULT
	setvar VAR_SN_K_DISTORTION, 5
	clearflag FLAG_SN_HIDE_K_LH_LANCE
	closemessage
	sn_walkto LOCALID_KANTO_SP_BARRY, 15, 21, SN_SPEED_FASTER, 0, 0, 0
	waitmovement LOCALID_KANTO_SP_BARRY
	removeobject LOCALID_KANTO_SP_BARRY
	sn_walkto LOCALID_KANTO_SP_LANCE, 13, 21, SN_SPEED_NORMAL, 0, 0, 0
	waitmovement LOCALID_KANTO_SP_LANCE
	removeobject LOCALID_KANTO_SP_LANCE
	releaseall
	end

SpearPillar_Text_KReturn1:
	.string "Barry: You’re back! You’re actually\n"
	.string "back! I was about to fine you a hundred\p"
	.string "million for taking so long!$"

SpearPillar_Text_KReturn2:
	.string "Some old guy in a black coat walked out\n"
	.string "of the hole before you. He fixed his\p"
	.string "hat, said Good evening, and just... left.\n"
	.string "Like he was leaving a restaurant!$"

SpearPillar_Text_KReturn3:
	.string "Lance: Giovanni. He looked straight at\n"
	.string "me, and I couldn’t move a finger. After\p"
	.string "three years on the other side, he only\n"
	.string "smiled.$"

SpearPillar_Text_KReturn4:
	.string "Archer will find him before we do. Team\n"
	.string "Rocket has its leader back. ...That is my\p"
	.string "burden, {PLAYER}, not yours. You saved\n"
	.string "two worlds today.$"

SpearPillar_Text_KReturn5:
	.string "Barry: So what about that Cyrus guy?\p"
	.string "He stayed there? By himself? ...That’s\n"
	.string "kind of sad.$"

SpearPillar_Text_KReturn6:
	.string "Lance: You still have one Badge to win.\n"
	.string "Sunyshore City lies to the east, by the\p"
	.string "sea. I’ll be there as well: the\n"
	.string "lighthouse is the best place to watch\p"
	.string "for ships.$"

SpearPillar_Text_KReturn7:
	.string "Barry: Then I’ll go train! Next time we\n"
	.string "meet will be at the League, and I’ll be\p"
	.string "waiting for you there! Don’t be late!$"
@ End of scene: Return

@ Kanto scene: Red

SpearPillar_EventScript_KRed::
	lockall
	msgbox SpearPillar_Text_KRed1, MSGBOX_DEFAULT
	closemessage
	delay 30
	sn_playerface LOCALID_KANTO_SP_RED
	waitmovement 0
	delay 30
	msgbox SpearPillar_Text_KRed2, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_PIKACHU, CRY_MODE_ENCOUNTER
	waitmoncry
	trainerbattle_no_intro TRAINER_KANTO_RED, SpearPillar_Text_KRed3
	delay 60
	msgbox SpearPillar_Text_KRed4, MSGBOX_DEFAULT
	closemessage
	delay 30
	call_if_unset FLAG_SN_K_RED_BEATEN, SpearPillar_EventScript_KRedGift
	call_if_set FLAG_SYS_NATIONAL_DEX, SpearPillar_EventScript_KRedCard
	playmoncry SPECIES_PIKACHU, CRY_MODE_NORMAL
	waitmoncry
	msgbox SpearPillar_Text_KRed5, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_KANTO_SP_RED
	setflag FLAG_SN_HIDE_K_SP_RED
	fadescreenswapbuffers FADE_FROM_BLACK
	releaseall
	end

SpearPillar_EventScript_KRedGift::
	msgbox SpearPillar_Text_KRed6, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_LIGHT_BALL
	setflag FLAG_SN_K_RED_BEATEN
	return

SpearPillar_Text_KRed1:
	.string "......$"

SpearPillar_Text_KRed2:
	.string "......\p"
	.string "......!$"

SpearPillar_Text_KRed3:
	.string "......$"

SpearPillar_Text_KRed4:
	.string "......\p"
	.string "......$"

SpearPillar_Text_KRed5:
	.string "Red tips his cap. For a moment, it looks\n"
	.string "as if he is smiling.$"

SpearPillar_Text_KRed6:
	.string "Red holds out his hand. There is\n"
	.string "something in it, still warm.$"
@ End of scene: Red

@ Kanto scene: RedCard

SpearPillar_EventScript_KRedCard::
	checkitem ITEM_CARD_KEY
	goto_if_eq VAR_RESULT, TRUE, SpearPillar_EventScript_KRedCard_End
	goto_if_set FLAG_SN_ROCKET_LAB_OPEN, SpearPillar_EventScript_KRedCard_End
	msgbox SpearPillar_Text_KRedCard1, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_CARD_KEY
	msgbox SpearPillar_Text_KRedCard2, MSGBOX_DEFAULT
	closemessage
	closemessage

SpearPillar_EventScript_KRedCard_End::
	return

SpearPillar_Text_KRedCard1:
	.string "Red gives you a black card with a red R\n"
	.string "on it. There is a note on the back.$"

SpearPillar_Text_KRedCard2:
	.string "Red. If you are reading this, I have\n"
	.string "really quit.\p"
	.string "Behind the cliff in the south of Route\n"
	.string "228 is what we started on Cinnabar. I\p"
	.string "never dared to open that door again.\p"
	.string "Whoever goes in must not go in as its\n"
	.string "master. G.$"
@ End of scene: RedCard
