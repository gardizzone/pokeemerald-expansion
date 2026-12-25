SunyshoreCity_VistaLighthouse_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SunyshoreCity_VistaLighthouse_OnTransitionSN
	.byte 0

SunyshoreCity_VistaLighthouse_Text_PtNpc1_0:
	.string "The Vista Lighthouse represents\n"
	.string "safety and protection to us Sailors.$"

SunyshoreCity_VistaLighthouse_EventScript_PtNpc1::
	lock
	faceplayer
	msgbox SunyshoreCity_VistaLighthouse_Text_PtNpc1_0, MSGBOX_DEFAULT
	release
	end

SunyshoreCity_VistaLighthouse_Text_PtNpc2_0:
	.string "I love how far away you can see with\n"
	.string "the binoculars.\p"
	.string "I’m going to go that far away with my\n"
	.string "POKéMON one day!$"

SunyshoreCity_VistaLighthouse_EventScript_PtNpc2::
	lock
	faceplayer
	msgbox SunyshoreCity_VistaLighthouse_Text_PtNpc2_0, MSGBOX_DEFAULT
	release
	end

SunyshoreCity_VistaLighthouse_Text_PtNpc3:
	.string "... ...\p"
	.string "...So, you’re the latest challenger up\n"
	.string "against the Sunyshore Gym...$"

SunyshoreCity_VistaLighthouse_EventScript_PtSign1::
	msgbox SunyshoreCity_VistaLighthouse_Text_PtSign1, MSGBOX_SIGN
	end

SunyshoreCity_VistaLighthouse_Text_PtSign1:
	.string "{PLAYER} took a look through the\n"
	.string "binoculars.\p"
	.string "Far across the sea, the POKéMON LEAGUE\n"
	.string "can be seen!$"

SunyshoreCity_VistaLighthouse_OnTransitionSN:
	call SunyshoreCity_VistaLighthouse_EventScript_SNVis_LH_VOLKNER
	end

SunyshoreCity_VistaLighthouse_EventScript_SNVis_LH_VOLKNER:
	setflag FLAG_SN_HIDE_LH_VOLKNER
	goto_if_set FLAG_SN_MET_VOLKNER, SunyshoreCity_VistaLighthouse_EventScript_SNVis_LH_VOLKNER_End
	goto_if_set FLAG_BADGE08_GET, SunyshoreCity_VistaLighthouse_EventScript_SNVis_LH_VOLKNER_End
	clearflag FLAG_SN_HIDE_LH_VOLKNER
SunyshoreCity_VistaLighthouse_EventScript_SNVis_LH_VOLKNER_End:
	return

SunyshoreCity_VistaLighthouse_EventScript_SNVolkner::
	lock
	faceplayer
	msgbox SunyshoreCity_VistaLighthouse_EventScript_SNVolkner_T1, MSGBOX_DEFAULT
	msgbox SunyshoreCity_VistaLighthouse_EventScript_SNVolkner_T2, MSGBOX_DEFAULT
	msgbox SunyshoreCity_VistaLighthouse_EventScript_SNVolkner_T3, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_SN_MET_VOLKNER
	sn_walkto LOCALID_SN_LH_VOLKNER, 6, 7, SN_SPEED_NORMAL, 0, 0, 0
	waitmovement LOCALID_SN_LH_VOLKNER
	removeobject LOCALID_SN_LH_VOLKNER
	setflag FLAG_SN_HIDE_LH_VOLKNER
	release
	end

SunyshoreCity_VistaLighthouse_EventScript_SNVolkner_T1:
	.string "... ...\p"
	.string "...So, you’re the latest challenger up\n"
	.string "against the Sunyshore Gym...$"

SunyshoreCity_VistaLighthouse_EventScript_SNVolkner_T2:
	.string "All right, I’ve decided!\p"
	.string "If I find you to be weak, I’m going to\n"
	.string "challenge the POKéMON League.\p"
	.string "I’m all done with renovating the Gym, so\n"
	.string "I don’t need to be here.\p"
	.string "More than anything, I want to have\n"
	.string "battles that can thrill me again.$"

SunyshoreCity_VistaLighthouse_EventScript_SNVolkner_T3:
	.string "As the toughest Gym Leader in Sinnoh,\n"
	.string "I’m going to unleash everything in\p"
	.string "my arsenal on you.$"

@ Kanto scene: Lance

SunyshoreCity_VistaLighthouse_EventScript_KLanceStop::
	goto_if_unset FLAG_SN_MET_VOLKNER, SunyshoreCity_VistaLighthouse_EventScript_KLanceStopEnd
	goto_if_set FLAG_SN_HIDE_K_LH_LANCE, SunyshoreCity_VistaLighthouse_EventScript_KLanceStopEnd
	lockall
	msgbox SunyshoreCity_VistaLighthouse_Text_KLance1, MSGBOX_DEFAULT
	closemessage
	sn_walktoplayer LOCALID_KANTO_LH_LANCE, SN_SPEED_NORMAL, 0, 0
	waitmovement 0
	sn_playerface LOCALID_KANTO_LH_LANCE
	waitmovement 0
	goto SunyshoreCity_VistaLighthouse_EventScript_KLanceTalk

SunyshoreCity_VistaLighthouse_EventScript_KLanceStopEnd::
	end

SunyshoreCity_VistaLighthouse_EventScript_KLance::
	lockall
	sn_playerface LOCALID_KANTO_LH_LANCE
	waitmovement 0
	goto_if_ge VAR_SN_K_STARK, 2, SunyshoreCity_VistaLighthouse_EventScript_KLanceRematch

SunyshoreCity_VistaLighthouse_EventScript_KLanceTalk::
	msgbox SunyshoreCity_VistaLighthouse_Text_KLance2, MSGBOX_DEFAULT
	msgbox SunyshoreCity_VistaLighthouse_Text_KLance3, MSGBOX_DEFAULT
	msgbox SunyshoreCity_VistaLighthouse_Text_KLance4, MSGBOX_DEFAULT
	msgbox SunyshoreCity_VistaLighthouse_Text_KLance5, MSGBOX_YESNO
	closemessage
	goto_if_eq VAR_RESULT, NO, SunyshoreCity_VistaLighthouse_EventScript_KLanceNo
	msgbox SunyshoreCity_VistaLighthouse_Text_KLance6, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_KANTO_LANCE_1, SunyshoreCity_VistaLighthouse_Text_KLance7
	msgbox SunyshoreCity_VistaLighthouse_Text_KLance8, MSGBOX_DEFAULT
	msgbox SunyshoreCity_VistaLighthouse_Text_KLance9, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_DRAGON_FANG
	setvar VAR_SN_K_LANCE, 1
	msgbox SunyshoreCity_VistaLighthouse_Text_KLance10, MSGBOX_DEFAULT
	msgbox SunyshoreCity_VistaLighthouse_Text_KLance11, MSGBOX_DEFAULT
	closemessage
	sn_walkto LOCALID_KANTO_LH_LANCE, 6, 7, SN_SPEED_NORMAL, 0, 0, 0
	waitmovement LOCALID_KANTO_LH_LANCE
	removeobject LOCALID_KANTO_LH_LANCE
	setflag FLAG_SN_HIDE_K_LH_LANCE
	releaseall
	end

SunyshoreCity_VistaLighthouse_EventScript_KLanceNo::
	msgbox SunyshoreCity_VistaLighthouse_Text_KLance12, MSGBOX_DEFAULT
	releaseall
	closemessage
	end

SunyshoreCity_VistaLighthouse_EventScript_KLanceRematch::
	goto_if_set FLAG_DAILY_SN_K_LANCE, SunyshoreCity_VistaLighthouse_EventScript_KLanceDone
	msgbox SunyshoreCity_VistaLighthouse_Text_KLance13, MSGBOX_DEFAULT
	msgbox SunyshoreCity_VistaLighthouse_Text_KLance14, MSGBOX_YESNO
	closemessage
	goto_if_eq VAR_RESULT, NO, SunyshoreCity_VistaLighthouse_EventScript_KLanceNo
	closemessage
	trainerbattle_no_intro TRAINER_KANTO_LANCE_2, SunyshoreCity_VistaLighthouse_Text_KLance15
	setflag FLAG_DAILY_SN_K_LANCE

SunyshoreCity_VistaLighthouse_EventScript_KLanceDone::
	call_if_unset FLAG_SN_GIFT_JOHTO, SunyshoreCity_VistaLighthouse_EventScript_GiftJohto
	call Sinnoh_EventScript_LanceTickets
	msgbox SunyshoreCity_VistaLighthouse_Text_KLance16, MSGBOX_DEFAULT
	msgbox SunyshoreCity_VistaLighthouse_Text_KLance17, MSGBOX_DEFAULT
	releaseall
	closemessage
	end

SunyshoreCity_VistaLighthouse_Text_KLance1:
	.string "Lance: {PLAYER}. Wait.$"

SunyshoreCity_VistaLighthouse_Text_KLance2:
	.string "Lance: From up here you can see every\n"
	.string "ship that leaves Sinnoh. Giovanni isn’t\p"
	.string "on any of them. He’s still here, waiting\n"
	.string "for something.$"

SunyshoreCity_VistaLighthouse_Text_KLance3:
	.string "I came to this region to put an end to\n"
	.string "Team Rocket. Instead, I’ve been\p"
	.string "watching you do it. The windworks, the\n"
	.string "lakes, that other world...$"

SunyshoreCity_VistaLighthouse_Text_KLance4:
	.string "I am a Champion, {PLAYER}. I have to\n"
	.string "know what kind of Trainer I’ve been\p"
	.string "trusting with all this. Words won’t tell\n"
	.string "me.$"

SunyshoreCity_VistaLighthouse_Text_KLance5:
	.string "Lance: Show me the bond you have with\n"
	.string "your POKéMON. Will you battle me?$"

SunyshoreCity_VistaLighthouse_Text_KLance6:
	.string "Lance: Then hold nothing back. The\n"
	.string "Dragons won’t!$"

SunyshoreCity_VistaLighthouse_Text_KLance7:
	.string "Lance: ...Well fought. My Dragons bow to\n"
	.string "you.$"

SunyshoreCity_VistaLighthouse_Text_KLance8:
	.string "Lance: I see it now. You don’t command\n"
	.string "your POKéMON, and you don’t lean on\p"
	.string "them either. You walk beside them.\n"
	.string "That’s rare, even among Champions.$"

SunyshoreCity_VistaLighthouse_Text_KLance9:
	.string "Take this. It belonged to the clan that\n"
	.string "raised me. We give it to people whose\p"
	.string "strength we respect.$"

SunyshoreCity_VistaLighthouse_Text_KLance10:
	.string "Lance: Volkner is waiting for a battle\n"
	.string "that will wake him up. Give him one. And\p"
	.string "then climb to the League. There is\n"
	.string "nobody else I’d rather see there.$"

SunyshoreCity_VistaLighthouse_Text_KLance11:
	.string "If the black coats come back, I’ll be\n"
	.string "ready. Until then, {PLAYER}!$"

SunyshoreCity_VistaLighthouse_Text_KLance12:
	.string "Lance: I understand. Rest your team.\n"
	.string "I’ll be here, watching the sea.$"

SunyshoreCity_VistaLighthouse_Text_KLance13:
	.string "Lance: Champion {PLAYER}. The sea is\n"
	.string "calm, and my Dragons are restless. You\p"
	.string "know what that means.$"

SunyshoreCity_VistaLighthouse_Text_KLance14:
	.string "Lance: Shall we battle, one Champion\n"
	.string "against another?$"

SunyshoreCity_VistaLighthouse_Text_KLance15:
	.string "Lance: Ha! Magnificent, as always!$"

SunyshoreCity_VistaLighthouse_Text_KLance16:
	.string "Lance: Archer and Ariana are on their\n"
	.string "way to Kanto, under guard. Petrel tried\p"
	.string "to leave as my grandmother. It was a\n"
	.string "good try.$"

SunyshoreCity_VistaLighthouse_Text_KLance17:
	.string "Come back tomorrow, if you like. My\n"
	.string "Dragons look forward to it, and so do I.$"
@ End of scene: Lance

SunyshoreCity_VistaLighthouse_EventScript_GiftJohto:
	msgbox SunyshoreCity_VistaLighthouse_Text_GiftJohto1, MSGBOX_DEFAULT
	msgbox SunyshoreCity_VistaLighthouse_Text_GiftJohto2, MSGBOX_DEFAULT
	call Sinnoh_EventScript_GiftJohto
	goto_if_unset FLAG_SN_GIFT_JOHTO, SunyshoreCity_VistaLighthouse_EventScript_GiftJohto_Later
	msgbox SunyshoreCity_VistaLighthouse_Text_GiftJohto3, MSGBOX_DEFAULT
SunyshoreCity_VistaLighthouse_EventScript_GiftJohto_Later:
	return

SunyshoreCity_VistaLighthouse_Text_GiftJohto1:
	.string "Lance: One more thing, {PLAYER}. We\n"
	.string "rescued three young POKéMON from\p"
	.string "Johto from the last Rocket crates.$"

SunyshoreCity_VistaLighthouse_Text_GiftJohto2:
	.string "They need a Trainer, not a Champion’s\n"
	.string "office. Would you take one of them with\p"
	.string "you?$"

SunyshoreCity_VistaLighthouse_Text_GiftJohto3:
	.string "Lance: I can see it likes you already.\n"
	.string "The other two will be safe with me.$"
