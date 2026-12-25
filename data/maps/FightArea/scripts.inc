FightArea_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FightArea_OnTransitionSN
	.byte 0

FightArea_EventScript_PtNpc1::
	msgbox FightArea_Text_PtNpc1, MSGBOX_NPC
	end

FightArea_Text_PtNpc1:
	.string "Whenever I go to a new place, I get\n"
	.string "excited over what I might discover.\p"
	.string "But places I've visited before...\p"
	.string "Even those places thrill me with new\n"
	.string "discoveries!$"

FightArea_EventScript_PtNpc2::
	msgbox FightArea_Text_PtNpc2, MSGBOX_NPC
	end

FightArea_Text_PtNpc2:
	.string "Because of the volcano, the land\n"
	.string "around here is craggy.\p"
	.string "The rough terrain and all the ups and\n"
	.string "downs make it hard to hike.$"

FightArea_EventScript_PtNpc3::
	msgbox FightArea_Text_PtNpc3, MSGBOX_NPC
	end

FightArea_Text_PtNpc3:
	.string "The way the Battle Tower looms...\p"
	.string "It really is a wall that stands before\n"
	.string "every Trainer.$"

FightArea_EventScript_PtNpc4::
	msgbox FightArea_Text_PtNpc4, MSGBOX_NPC
	end

FightArea_Text_PtNpc4:
	.string "I've battled many Trainers over the\n"
	.string "years.\p"
	.string "I've gained some confidence in my\n"
	.string "skill levels, too.\p"
	.string "But the world is still a huge place.\n"
	.string "It's not easy to win in life!$"

FightArea_EventScript_PtNpc5::
	msgbox FightArea_Text_PtNpc5, MSGBOX_NPC
	end

FightArea_Text_PtNpc5:
	.string "The POKéMON LEAGUE's Elite Four come\n"
	.string "here sometimes!$"

FightArea_EventScript_PtNpc6::
	msgbox FightArea_Text_PtNpc6, MSGBOX_NPC
	end

FightArea_Text_PtNpc6:
	.string "Your POKéMON are from SINNOH, aren't\n"
	.string "they?\p"
	.string "They're not what we're used to seeing\n"
	.string "around here.$"

FightArea_EventScript_PtNpc7::
	lock
	faceplayer
	msgbox FightArea_Text_PtNpc7, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FightArea_EventScript_PtNpc7_No
	msgbox FightArea_Text_PtNpc7_Yes, MSGBOX_DEFAULT
	closemessage
	warp MAP_SNOWPOINT_CITY, 5, 57
	waitstate
	release
	end

FightArea_EventScript_PtNpc7_No:
	msgbox FightArea_Text_PtNpc7_No, MSGBOX_DEFAULT
	release
	end

FightArea_Text_PtNpc7:
	.string "What's up? Do you want to sail to\n"
	.string "SNOWPOINT CITY?$"

FightArea_Text_PtNpc7_Yes:
	.string "Aye, right! It's anchors aweigh, then!$"

FightArea_Text_PtNpc7_No:
	.string "Oh, right. You'd rather just fly\n"
	.string "everywhere in some big hurry.$"

FightArea_EventScript_PtNpc8::
	msgbox FightArea_Text_PtNpc8, MSGBOX_NPC
	end

FightArea_Text_PtNpc8:
	.string "There's no end to becoming tough!\p"
	.string "I just made that up, but it sounds\n"
	.string "kind of cool, huh?$"

FightArea_OnTransitionSN:
	call FightArea_EventScript_SNVis_FA_MULTI
	call FightArea_EventScript_SNVis_FA_PALMER
	call FightArea_EventScript_SNVis_FA_BUCK
	end

FightArea_EventScript_SNVis_FIGHT_BARRY_End:
	return

FightArea_EventScript_SNFisher::
	lock
	faceplayer
	goto_if_set FLAG_SN_RECEIVED_SUPER_ROD, FightArea_EventScript_SNFisher_Done
	msgbox FightArea_EventScript_SNFisher_Ask, MSGBOX_YESNO
	giveitem ITEM_SUPER_ROD
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_SN_RECEIVED_SUPER_ROD
FightArea_EventScript_SNFisher_Done:
	msgbox FightArea_EventScript_SNFisher_After, MSGBOX_DEFAULT
	release
	end
FightArea_EventScript_SNFisher_Ask:
	.string "Hmm! A Super Rod is really good!\p"
	.string "Wouldn’t you agree?$"

FightArea_EventScript_SNFisher_After:
	.string "What’s that? Any advice for fishing?\p"
	.string "Well, I’ll tell you. It’s all about the\n"
	.string "rod and technique!$"

FightArea_EventScript_SNVis_FA_MULTI:
	setflag FLAG_SN_HIDE_FA_MULTI
	goto_if_set FLAG_SN_FIGHT_MULTI_DONE, FightArea_EventScript_SNVis_FA_MULTI_End
	clearflag FLAG_SN_HIDE_FA_MULTI
FightArea_EventScript_SNVis_FA_MULTI_End:
	return

FightArea_EventScript_SNVis_FA_PALMER:
	setflag FLAG_SN_HIDE_FA_PALMER
	goto FightArea_EventScript_SNVis_FA_PALMER_End
	clearflag FLAG_SN_HIDE_FA_PALMER
FightArea_EventScript_SNVis_FA_PALMER_End:
	return

FightArea_EventScript_SNVis_FA_BUCK:
	setflag FLAG_SN_HIDE_FA_BUCK
	goto_if_unset FLAG_SN_FIGHT_MULTI_DONE, FightArea_EventScript_SNVis_FA_BUCK_End
	goto_if_set FLAG_SN_FA_MET_BUCK, FightArea_EventScript_SNVis_FA_BUCK_End
	clearflag FLAG_SN_HIDE_FA_BUCK
FightArea_EventScript_SNVis_FA_BUCK_End:
	return

FightArea_EventScript_SNMulti::
	lock
	faceplayer
	msgbox FightArea_EventScript_SNMulti_B1, MSGBOX_DEFAULT
	msgbox FightArea_EventScript_SNMulti_B2, MSGBOX_DEFAULT
	msgbox FightArea_EventScript_SNMulti_F1, MSGBOX_DEFAULT
	msgbox FightArea_EventScript_SNMulti_V1, MSGBOX_DEFAULT
	msgbox FightArea_EventScript_SNMulti_B3, MSGBOX_DEFAULT
	msgbox FightArea_EventScript_SNMulti_F2, MSGBOX_DEFAULT
	msgbox FightArea_EventScript_SNMulti_V2, MSGBOX_DEFAULT
	msgbox FightArea_EventScript_SNMulti_B4, MSGBOX_DEFAULT
	closemessage
	switch VAR_STARTER_MON
	case 1, FightArea_EventScript_SNMulti_P1
	case 2, FightArea_EventScript_SNMulti_P2
	setfollowernpc LOCALID_SN_FIGHTAREA_BARRY, FNPC_ALL_LAND, 0, PARTNER_BARRY_CHIMCHAR
	goto FightArea_EventScript_SNMulti_Battle
FightArea_EventScript_SNMulti_P1:
	setfollowernpc LOCALID_SN_FIGHTAREA_BARRY, FNPC_ALL_LAND, 0, PARTNER_BARRY_PIPLUP
	goto FightArea_EventScript_SNMulti_Battle
FightArea_EventScript_SNMulti_P2:
	setfollowernpc LOCALID_SN_FIGHTAREA_BARRY, FNPC_ALL_LAND, 0, PARTNER_BARRY_TURTWIG
FightArea_EventScript_SNMulti_Battle:
	trainerbattle_two_trainers_sn TRAINER_ANGELINA, FightArea_EventScript_SNMulti_DF, TRAINER_KAI, FightArea_EventScript_SNMulti_DV
	destroyfollowernpc
	setobjectxyperm LOCALID_SN_FIGHTAREA_BARRY, 49, 10
	clearflag FLAG_SN_HIDE_FA_MULTI
	addobject LOCALID_SN_FIGHTAREA_BARRY
	msgbox FightArea_EventScript_SNMulti_F3, MSGBOX_DEFAULT
	msgbox FightArea_EventScript_SNMulti_V3, MSGBOX_DEFAULT
	msgbox FightArea_EventScript_SNMulti_V4, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_SN_FA_FLINT
	removeobject LOCALID_SN_FA_VOLKNER
	fadescreen FADE_FROM_BLACK
	msgbox FightArea_EventScript_SNMulti_B5, MSGBOX_DEFAULT
	closemessage
	playse SE_BANG
	clearflag FLAG_SN_HIDE_FA_PALMER
	addobject LOCALID_SN_FA_PALMER
	msgbox FightArea_EventScript_SNMulti_Thud, MSGBOX_DEFAULT
	msgbox FightArea_EventScript_SNMulti_P0, MSGBOX_DEFAULT
	msgbox FightArea_EventScript_SNMulti_B6, MSGBOX_DEFAULT
	msgbox FightArea_EventScript_SNMulti_P1T, MSGBOX_DEFAULT
	msgbox FightArea_EventScript_SNMulti_P2T, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_SN_FA_PALMER
	setflag FLAG_SN_HIDE_FA_PALMER
	fadescreen FADE_FROM_BLACK
	msgbox FightArea_EventScript_SNMulti_B7, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_SN_FIGHT_MULTI_DONE
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_SN_FIGHTAREA_BARRY
	setflag FLAG_SN_HIDE_FA_MULTI
	clearflag FLAG_SN_HIDE_FA_BUCK
	addobject LOCALID_SN_FA_BUCK
	fadescreen FADE_FROM_BLACK
	release
	end

FightArea_EventScript_SNMulti_Palmer::
	msgbox FightArea_EventScript_SNMulti_P2T, MSGBOX_NPC
	end

FightArea_EventScript_SNMulti_Buck::
	lock
	faceplayer
	msgbox FightArea_EventScript_SNMulti_K1, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_SN_FA_MET_BUCK
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_SN_FA_BUCK
	setflag FLAG_SN_HIDE_FA_BUCK
	fadescreen FADE_FROM_BLACK
	release
	end

FightArea_EventScript_SNMulti_B1:
	.string "BARRY: Oh, hey, {PLAYER}! What took you\n"
	.string "so long?\p"
	.string "I’m fining you $100 million!\p"
	.string "Actually, never mind the fine. Come\n"
	.string "with me, will ya?$"

FightArea_EventScript_SNMulti_B2:
	.string "BARRY: {PLAYER}, I tried to get into the\n"
	.string "Battle Frontier,\p"
	.string "which happens to be right here.\p"
	.string "Then these guys came along and got in\n"
	.string "my face about it.\p"
	.string "Like, they’re saying they want to test\n"
	.string "me if I’m good enough and all that.\p"
	.string "Like, as if I need to prove anything.\n"
	.string "So, let’s team up.\p"
	.string "Like we did at the Spear Pillar. Let’s\n"
	.string "show those guys how good we are!$"

FightArea_EventScript_SNMulti_F1:
	.string "Flint: Yo, Trainer! It’s been too long,\n"
	.string "amigo!\p"
	.string "Now I don’t know what your pal speedy\n"
	.string "there’s been spouting...\p"
	.string "But we’re not doing this out of spite\n"
	.string "or anything bad natured like that.\p"
	.string "The Battle Frontier behind us is where\n"
	.string "the best Trainers gather.\p"
	.string "We’re being kind enough to let you see\n"
	.string "if you’re up to the challenge!\p"
	.string "You really ought to be grateful!$"

FightArea_EventScript_SNMulti_V1:
	.string "Volkner: You only want to go into the\n"
	.string "Frontier, don’t you?\p"
	.string "I’m sorry about my friend. He’s off on\n"
	.string "his own thing...$"

FightArea_EventScript_SNMulti_B3:
	.string "BARRY: Yeah, that’s what I’m talking\n"
	.string "about!\p"
	.string "So there’s an Elite Four and a Gym\n"
	.string "Leader. We can whoop ’em!$"

FightArea_EventScript_SNMulti_F2:
	.string "Flint: This situation just cooks! The\n"
	.string "drama and tension sizzles!\p"
	.string "Flint, the fiery master of fire\n"
	.string "POKéMON, is going to put you to the\l"
	.string "test!\p"
	.string "Let Flint see how hot your spirit\n"
	.string "burns!$"

FightArea_EventScript_SNMulti_V2:
	.string "Volkner: I don’t know how I managed to\n"
	.string "get myself into this, but...\p"
	.string "Show me the skills that got you\n"
	.string "through the POKéMON League!$"

FightArea_EventScript_SNMulti_B4:
	.string "BARRY: Come on, let’s show them how\n"
	.string "tough we really are!$"

FightArea_EventScript_SNMulti_DF:
	.string "Flint: Burned out...$"

FightArea_EventScript_SNMulti_DV:
	.string "Volkner: Now that was electrifying!$"

FightArea_EventScript_SNMulti_F3:
	.string "Flint: ... ...\p"
	.string "... ...\p"
	.string "... ...$"

FightArea_EventScript_SNMulti_V3:
	.string "Volkner: Hey! Don’t burn out on us! Now\n"
	.string "you’re just getting in the way.$"

FightArea_EventScript_SNMulti_V4:
	.string "Volkner: Hahaha! That was a blast!\p"
	.string "Our combination came up short, but\n"
	.string "you’re also a lot tougher as well.\p"
	.string "Promise me we’ll do this again. I’ll see\n"
	.string "to taking this husk home.$"

FightArea_EventScript_SNMulti_B5:
	.string "BARRY: See? I got a lot tougher, yeah?\p"
	.string "OK, I’m off to the Fronti...$"

FightArea_EventScript_SNMulti_Thud:
	.string "Thud!!$"

FightArea_EventScript_SNMulti_P0:
	.string "What’s this all about?!$"

FightArea_EventScript_SNMulti_B6:
	.string "BARRY: What the...\p"
	.string "...Daddy?!$"

FightArea_EventScript_SNMulti_P1T:
	.string "Palmer: Huh? Ah!\p"
	.string "If it isn’t BARRY! You’ve grown all\n"
	.string "sturdy!\p"
	.string "And {PLAYER}, too! I haven’t seen you in\n"
	.string "a long time, either!$"

FightArea_EventScript_SNMulti_P2T:
	.string "BARRY, your mother told me you’d gone\n"
	.string "off to the Battle Zone.\p"
	.string "So I had to come running looking for\n"
	.string "you.\p"
	.string "So, are you two going to take the\n"
	.string "Battle Frontier challenge?\p"
	.string "The Frontier has five facilities that\n"
	.string "are all dedicated to battling.\p"
	.string "Each one has a unique set of rules, so\n"
	.string "they’re all different.\p"
	.string "Of course, you have to be good to win\n"
	.string "at any of them.\p"
	.string "Anyway, I’m satisfied to see that\n"
	.string "you’re both doing well.\p"
	.string "I’ll go back to my usual place in the\n"
	.string "Battle Tower.\p"
	.string "I’ll be looking forward to your\n"
	.string "challenge.$"

FightArea_EventScript_SNMulti_B7:
	.string "BARRY: My dad is cool, huh? I mean, when\n"
	.string "it gets right down to it.\p"
	.string "You think so too, right?\p"
	.string "He’s a Frontier Brain, after all. He’s\n"
	.string "the Tower Tycoon!\p"
	.string "I want to be cool like my dad!\p"
	.string "{PLAYER}, that’s the one reason I\n"
	.string "decided to become a Trainer!$"

FightArea_EventScript_SNMulti_K1:
	.string "Hey, hey. I just watched you two\n"
	.string "battle.\p"
	.string "You’re something special, aren’t you?\n"
	.string "Beating an Elite Four like that.\p"
	.string "Oh, right, howdy. The name’s Buck.\p"
	.string "I’m usually training at the Survival\n"
	.string "Area or Stark Mountain.\p"
	.string "You should come up there. You’ll get\n"
	.string "toughened up for sure!$"

@ Kanto scene: Blue

FightArea_EventScript_KBlue::
	lockall
	sn_playerface LOCALID_KANTO_FA_BLUE
	waitmovement 0
	call_if_set FLAG_SYS_NATIONAL_DEX, FightArea_EventScript_KBirds
	goto_if_set FLAG_DAILY_SN_K_BLUE, FightArea_EventScript_KBlueDone
	msgbox FightArea_Text_KBlue1, MSGBOX_DEFAULT
	msgbox FightArea_Text_KBlue2, MSGBOX_YESNO
	closemessage
	goto_if_eq VAR_RESULT, NO, FightArea_EventScript_KBlueNo
	closemessage
	trainerbattle_no_intro TRAINER_KANTO_BLUE_3, FightArea_Text_KBlue3
	setflag FLAG_DAILY_SN_K_BLUE

FightArea_EventScript_KBlueDone::
	call_if_unset FLAG_SN_GIFT_KANTO, FightArea_EventScript_GiftKanto
	goto_if_set FLAG_SN_HIDE_K_SP_RED, FightArea_EventScript_KBlueAfterRed
	msgbox FightArea_Text_KBlue4, MSGBOX_DEFAULT
	closemessage
	goto FightArea_EventScript_KBlueEnd

FightArea_EventScript_KBlueAfterRed::
	msgbox FightArea_Text_KBlue5, MSGBOX_DEFAULT
	msgbox FightArea_Text_KBlue6, MSGBOX_DEFAULT

FightArea_EventScript_KBlueEnd::
	msgbox FightArea_Text_KBlue7, MSGBOX_DEFAULT
	releaseall
	closemessage
	end

FightArea_EventScript_KBlueNo::
	msgbox FightArea_Text_KBlue8, MSGBOX_DEFAULT
	releaseall
	closemessage
	end

FightArea_Text_KBlue1:
	.string "Blue: Hey, Champ! I’ve been warming up\n"
	.string "on the locals. They’re not bad, but\p"
	.string "they’re not you.$"

FightArea_Text_KBlue2:
	.string "Blue: So? Ready to give me my rematch?$"

FightArea_Text_KBlue3:
	.string "Blue: Aargh! So close! ...Okay, not that\n"
	.string "close.$"

FightArea_Text_KBlue4:
	.string "Blue: Have you been up Mt. Coronet yet?\n"
	.string "To the very top, where the pillars are?\p"
	.string "If he’s there, don’t expect a chat.$"

FightArea_Text_KBlue5:
	.string "Blue: So you beat him, too. Hah! I knew\n"
	.string "it. Did he say anything? No? ...Yeah.\p"
	.string "That’s him, all right.$"

FightArea_Text_KBlue6:
	.string "He never stays away for long. If you\n"
	.string "defend your title at the League, I bet\p"
	.string "he’ll come back up there to see how\n"
	.string "you’re doing.$"

FightArea_Text_KBlue7:
	.string "Come back tomorrow and I’ll battle you\n"
	.string "again. Smell ya later!$"

FightArea_Text_KBlue8:
	.string "Blue: Scared? You? Go on, get your team\n"
	.string "ready. I’ve got all day.$"
@ End of scene: Blue

FightArea_EventScript_GiftKanto:
	msgbox FightArea_Text_GiftKanto1, MSGBOX_DEFAULT
	msgbox FightArea_Text_GiftKanto2, MSGBOX_DEFAULT
	call Sinnoh_EventScript_GiftKanto
	goto_if_unset FLAG_SN_GIFT_KANTO, FightArea_EventScript_GiftKanto_Later
	msgbox FightArea_Text_GiftKanto3, MSGBOX_DEFAULT
FightArea_EventScript_GiftKanto_Later:
	return

FightArea_Text_GiftKanto1:
	.string "Blue: Hey, hold on. Gramps sent me three\n"
	.string "POKéMON from Kanto. He says I should\p"
	.string "give one to a Trainer I trust.$"

FightArea_Text_GiftKanto2:
	.string "Don’t make that face! It just means\n"
	.string "you’re the only one around here. Go on,\p"
	.string "pick one.$"

FightArea_Text_GiftKanto3:
	.string "Blue: Good pick. Raise it well, or I’ll\n"
	.string "never let you forget it. The other two?\p"
	.string "I heard about a trophy garden...$"

@ Kanto scene: Birds

FightArea_EventScript_KBirds::
	goto_if_eq VAR_SN_K_BIRDS, 1, FightArea_EventScript_KBirds_One
	goto_if_eq VAR_SN_K_BIRDS, 2, FightArea_EventScript_KBirds_Two
	goto_if_ge VAR_SN_K_BIRDS, 3, FightArea_EventScript_KBirds_Three
	msgbox FightArea_Text_KBirds1, MSGBOX_DEFAULT
	msgbox FightArea_Text_KBirds2, MSGBOX_DEFAULT
	setvar VAR_SN_K_BIRDS, 1
	closemessage
	closemessage
	return

FightArea_EventScript_KBirds_One::
	goto_if_unset FLAG_SN_DONE_ARTICUNO, FightArea_EventScript_KBirds_OneWait
	msgbox FightArea_Text_KBirds3, MSGBOX_DEFAULT
	setvar VAR_SN_K_BIRDS, 2
	closemessage
	closemessage
	return

FightArea_EventScript_KBirds_OneWait::
	msgbox FightArea_Text_KBirds4, MSGBOX_DEFAULT
	closemessage
	closemessage
	return

FightArea_EventScript_KBirds_Two::
	goto_if_unset FLAG_SN_DONE_ZAPDOS, FightArea_EventScript_KBirds_TwoWait
	msgbox FightArea_Text_KBirds5, MSGBOX_DEFAULT
	setvar VAR_SN_K_BIRDS, 3
	closemessage
	closemessage
	return

FightArea_EventScript_KBirds_TwoWait::
	msgbox FightArea_Text_KBirds6, MSGBOX_DEFAULT
	closemessage
	closemessage
	return

FightArea_EventScript_KBirds_Three::
	goto_if_unset FLAG_SN_DONE_MOLTRES, FightArea_EventScript_KBirds_ThreeWait
	return

FightArea_EventScript_KBirds_ThreeWait::
	msgbox FightArea_Text_KBirds7, MSGBOX_DEFAULT
	closemessage
	closemessage
	return

FightArea_Text_KBirds1:
	.string "Blue: Gramps told you about the birds,\n"
	.string "right? I’m not seeing things. I’ve got a\p"
	.string "photo and everything!\p"
	.string "Articuno, Zapdos and Moltres. Someone\n"
	.string "must have let them out of a Rocket\p"
	.string "cargo.$"

FightArea_Text_KBirds2:
	.string "I tracked the first one. ARTICUNO, on\n"
	.string "Route 217, in the open snow south of\p"
	.string "the cabins. I froze my socks off, so\n"
	.string "you go this time!$"

FightArea_Text_KBirds3:
	.string "Blue: You met ARTICUNO?! Ha! I knew you\n"
	.string "had it in you.\p"
	.string "Next one: ZAPDOS. The people at the\n"
	.string "Valley Windworks say their meters go\p"
	.string "crazy every night. Guess why.$"

FightArea_Text_KBirds4:
	.string "Blue: ARTICUNO is still on Route 217, in\n"
	.string "the open snow. Take a coat!$"

FightArea_Text_KBirds5:
	.string "Blue: Two down! You’re almost as good as\n"
	.string "me.\p"
	.string "The last one is close to here: MOLTRES.\n"
	.string "It’s bathing in the lava outside Stark\p"
	.string "Mountain. Don’t let it burn your cap!$"

FightArea_Text_KBirds6:
	.string "Blue: ZAPDOS is by the Valley Windworks.\n"
	.string "Follow the noise, and don’t touch the\p"
	.string "fence!$"

FightArea_Text_KBirds7:
	.string "Blue: MOLTRES likes the lava pool\n"
	.string "outside Stark Mountain. You can’t miss\p"
	.string "it. It’s on fire.$"
@ End of scene: Birds
