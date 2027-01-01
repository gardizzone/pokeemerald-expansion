Route213_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route213_OnTransitionSN
	.byte 0

Route213_EventScript_Sheltin::
	trainerbattle_single TRAINER_PAUL, Route213_Text_SheltinIntro, Route213_Text_SheltinDefeat
	msgbox Route213_Text_SheltinPost, MSGBOX_AUTOCLOSE
	end

Route213_Text_SheltinIntro:
	.string "I swim the whole year round. I'm not\n"
	.string "losing a battle at sea!$"

Route213_Text_SheltinDefeat:
	.string "I lost at sea! But I swim here the\n"
	.string "whole year round!$"

Route213_Text_SheltinPost:
	.string "When you're out at sea, Water-type\n"
	.string "POKéMON look more lively.$"

Route213_EventScript_Evan::
	trainerbattle_single TRAINER_GEORGIA, Route213_Text_EvanIntro, Route213_Text_EvanDefeat
	msgbox Route213_Text_EvanPost, MSGBOX_AUTOCLOSE
	end

Route213_Text_EvanIntro:
	.string "Brr... I'm starting to get chilly. I\n"
	.string "could use a win to get warmed up.$"

Route213_Text_EvanDefeat:
	.string "The chill of the sea, and the coldness\n"
	.string "of defeat...\p"
	.string "It's a double whammy.$"

Route213_Text_EvanPost:
	.string "Look at my lips... They're the color of\n"
	.string "prunes!$"

Route213_EventScript_Mary::
	trainerbattle_single TRAINER_KATE_AND_JOY, Route213_Text_MaryIntro, Route213_Text_MaryDefeat
	msgbox Route213_Text_MaryPost, MSGBOX_AUTOCLOSE
	end

Route213_Text_MaryIntro:
	.string "Hello, there! Aren't you going to swim?$"

Route213_Text_MaryDefeat:
	.string "What's saltier? My tears or the sea...$"

Route213_Text_MaryPost:
	.string "There aren't many sea routes that you\n"
	.string "can swim in SINNOH.\p"
	.string "It makes me want to take a vacation in\n"
	.string "the Hoenn region.$"

Route213_EventScript_Haley::
	trainerbattle_single TRAINER_VICTOR, Route213_Text_HaleyIntro, Route213_Text_HaleyDefeat
	msgbox Route213_Text_HaleyPost, MSGBOX_AUTOCLOSE
	end

Route213_Text_HaleyIntro:
	.string "Hi, wave-riding Trainer! How about a\n"
	.string "battle on the sea?$"

Route213_Text_HaleyDefeat:
	.string "You sure schooled me there.$"

Route213_Text_HaleyPost:
	.string "Maybe I should switch to surfing,\n"
	.string "too...$"

Route213_EventScript_Jared::
	trainerbattle_single TRAINER_COLTON, Route213_Text_JaredIntro, Route213_Text_JaredDefeat
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route213_EventScript_Jared_Rematch
	msgbox Route213_Text_JaredPost, MSGBOX_AUTOCLOSE
	end

Route213_EventScript_Jared_Rematch:
	trainerbattle_rematch TRAINER_COLTON, Route213_Text_JaredIntro, Route213_Text_JaredDefeat
	msgbox Route213_Text_JaredPost, MSGBOX_AUTOCLOSE
	end

Route213_Text_JaredIntro:
	.string "Isn't this nice? I love my inflatable\n"
	.string "tube!$"

Route213_Text_JaredDefeat:
	.string "It's not easy trying to move holding\n"
	.string "on to this inflatable tube.$"

Route213_Text_JaredPost:
	.string "Mom blew up my inflatable tube for me.\n"
	.string "I ran out of breath just opening it!$"

Route213_EventScript_Chelsea::
	trainerbattle_single TRAINER_VICTORIA, Route213_Text_ChelseaIntro, Route213_Text_ChelseaDefeat
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route213_EventScript_Chelsea_Rematch
	msgbox Route213_Text_ChelseaPost, MSGBOX_AUTOCLOSE
	end

Route213_EventScript_Chelsea_Rematch:
	trainerbattle_rematch TRAINER_VICTORIA, Route213_Text_ChelseaIntro, Route213_Text_ChelseaDefeat
	msgbox Route213_Text_ChelseaPost, MSGBOX_AUTOCLOSE
	end

Route213_Text_ChelseaIntro:
	.string "Ehehe... I can battle, too!$"

Route213_Text_ChelseaDefeat:
	.string "Losing made me all hungry now.$"

Route213_Text_ChelseaPost:
	.string "That cloud looks like giant ice cream!\n"
	.string "I bet it tastes yummy!$"

Route213_EventScript_Cyndy::
	trainerbattle_single TRAINER_VANESSA, Route213_Text_CyndyIntro, Route213_Text_CyndyDefeat
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route213_EventScript_Cyndy_Rematch
	msgbox Route213_Text_CyndyPost, MSGBOX_AUTOCLOSE
	end

Route213_EventScript_Cyndy_Rematch:
	trainerbattle_rematch TRAINER_VANESSA, Route213_Text_CyndyIntro, Route213_Text_CyndyDefeat
	msgbox Route213_Text_CyndyPost, MSGBOX_AUTOCLOSE
	end

Route213_Text_CyndyIntro:
	.string "Let me demonstrate my technique. It's\n"
	.string "how this grown-up battles.$"

Route213_Text_CyndyDefeat:
	.string "Oh, my gosh! You attack that\n"
	.string "savagely?$"

Route213_Text_CyndyPost:
	.string "You're so much more of a Trainer than\n"
	.string "you look!$"

Route213_EventScript_Kenneth::
	trainerbattle_single TRAINER_VICKY, Route213_Text_KennethIntro, Route213_Text_KennethDefeat
	msgbox Route213_Text_KennethPost, MSGBOX_AUTOCLOSE
	end

Route213_Text_KennethIntro:
	.string "Waah! Now! Just now! I was just about\n"
	.string "to reel it in!$"

Route213_Text_KennethDefeat:
	.string "You need to have more respect for a\n"
	.string "grown-up...$"

Route213_Text_KennethPost:
	.string "Go on. Don't be shy about going up to\n"
	.string "people to hear what they have to\l"
	.string "say...\p"
	.string "Just don't you talk to me.$"

Route213_EventScript_Paul::
	trainerbattle_single TRAINER_QUINCY, Route213_Text_PaulIntro, Route213_Text_PaulDefeat
	msgbox Route213_Text_PaulPost, MSGBOX_AUTOCLOSE
	end

Route213_Text_PaulIntro:
	.string "Traveling alone, are you? That's\n"
	.string "impressive! How about we battle?$"

Route213_Text_PaulDefeat:
	.string "You're good, pip-squeak!$"

Route213_Text_PaulPost:
	.string "Maybe I'll go work out down at the\n"
	.string "restaurant again.\p"
	.string "That place gets different people in\n"
	.string "every day, and they all like battles.$"

Route213_EventScript_PtNpc1::
	msgbox Route213_Text_PtNpc1, MSGBOX_NPC
	end

Route213_Text_PtNpc1:
	.string "There's a fancy hotel in a fancy place\n"
	.string "with a fancy restaurant.\p"
	.string "The fancy restaurant's filled with\n"
	.string "fancy people who think of themselves\l"
	.string "as being too fancy to battle alone.$"

Route213_EventScript_PtNpc2::
	msgbox Route213_Text_PtNpc2, MSGBOX_NPC
	end

Route213_Text_PtNpc2:
	.string "I'd rather be in a pool than the sea.\p"
	.string "The salty tang of the sea tastes like\n"
	.string "my tears after a hard day at work...$"

Route213_EventScript_PtNpc3::
	msgbox Route213_Text_PtNpc3, MSGBOX_NPC
	end

Route213_Text_PtNpc3:
	.string "There's something on top of this big\n"
	.string "cliff here!\p"
	.string "My instincts tell me that, but how am I\n"
	.string "supposed to climb up?$"

Route213_EventScript_PtSign1::
	msgbox Route213_Text_PtSign1, MSGBOX_SIGN
	end

Route213_Text_PtSign1:
	.string "Rt. 213 PASTORIA CITY$"

Route213_EventScript_PtSign2::
	msgbox Route213_Text_PtSign2, MSGBOX_SIGN
	end

Route213_Text_PtSign2:
	.string "Dr. Footstep's House Footprints\n"
	.string "Reveal All$"

Route213_EventScript_PtSign3::
	msgbox Route213_Text_PtSign3, MSGBOX_SIGN
	end

Route213_Text_PtSign3:
	.string "Hotel Grand Lake Another World on\n"
	.string "LAKE VALOR$"

Route213_OnTransitionSN:
	call Route213_EventScript_SNVis_BOMB
	end

@ The Galactic Bomb chase

Route213_EventScript_SNVis_BOMB:
	call Sinnoh_EventScript_ChaseState
	setflag FLAG_SN_HIDE_BOMB
	setflag FLAG_SN_HIDE_CHASE_213W
	setflag FLAG_SN_HIDE_CHASE_LOOKER
	call_if_eq VAR_SN_CHASE, 1, Route213_EventScript_SNShowWest
	call_if_eq VAR_SN_CHASE, 2, Route213_EventScript_SNShowEast
	return
Route213_EventScript_SNShowWest:
	clearflag FLAG_SN_HIDE_CHASE_213W
	return
Route213_EventScript_SNShowEast:
	clearflag FLAG_SN_HIDE_BOMB
	return

Route213_EventScript_SNChaseWest::
	lockall
	msgbox Route213_Text_SNWest1, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SN_CHASE_GRUNT_W, Common_Movement_ExclamationMark
	waitmovement 0
	sn_playerface LOCALID_SN_CHASE_GRUNT_W
	applymovement LOCALID_SN_CHASE_GRUNT_W, Common_Movement_FacePlayer
	waitmovement 0
	msgbox Route213_Text_SNWest2, MSGBOX_DEFAULT
	closemessage
	sn_walkto LOCALID_SN_CHASE_GRUNT_W, 21, 9, SN_SPEED_FASTER, 0, 0, 0
	waitmovement LOCALID_SN_CHASE_GRUNT_W
	removeobject LOCALID_SN_CHASE_GRUNT_W
	setflag FLAG_SN_HIDE_CHASE_213W
	setvar VAR_SN_CHASE, 2
	clearflag FLAG_SN_HIDE_BOMB
	addobject LOCALID_SN_BOMB_GRUNT
	releaseall
	end

Route213_EventScript_SNChaseEast::
	lockall
	msgbox Route213_Text_SNEast1, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SN_BOMB_GRUNT, Common_Movement_ExclamationMark
	waitmovement 0
	sn_playerface LOCALID_SN_BOMB_GRUNT
	applymovement LOCALID_SN_BOMB_GRUNT, Common_Movement_FacePlayer
	waitmovement 0
	msgbox Route213_Text_SNEast2, MSGBOX_DEFAULT
	closemessage
	sn_walkto LOCALID_SN_BOMB_GRUNT, 53, 29, SN_SPEED_FASTER, 0, 0, 0
	waitmovement LOCALID_SN_BOMB_GRUNT
	removeobject LOCALID_SN_BOMB_GRUNT
	setflag FLAG_SN_HIDE_BOMB
	setvar VAR_SN_CHASE, 3
	clearflag FLAG_SN_HIDE_CHASE_LOOKER
	addobject LOCALID_SN_BOMB_LOOKER
	sn_walktoplayer LOCALID_SN_BOMB_LOOKER, SN_SPEED_FAST, 0, 0
	waitmovement LOCALID_SN_BOMB_LOOKER
	sn_playerface LOCALID_SN_BOMB_LOOKER
	waitmovement 0
	msgbox Route213_Text_SNLooker1, MSGBOX_DEFAULT
	msgbox Route213_Text_SNLooker2, MSGBOX_DEFAULT
	closemessage
	sn_walkto LOCALID_SN_BOMB_LOOKER, 53, 29, SN_SPEED_FASTER, 0, 0, 0
	waitmovement LOCALID_SN_BOMB_LOOKER
	removeobject LOCALID_SN_BOMB_LOOKER
	setflag FLAG_SN_HIDE_CHASE_LOOKER
	releaseall
	end

Route213_Text_SNWest1:
	.string "Grunt: We needed the energy from the\n"
	.string "Valley Windworks to make this...\p"
	.string "It would take a scientific genius to\n"
	.string "make something like this.\p"
	.string "Therefore our boss, who made this,\n"
	.string "is a scientific genius!$"

Route213_Text_SNWest2:
	.string "Graw! You were eavesdropping! I was\n"
	.string "just thinking out loud!\p"
	.string "But I’m not going to waste my energy\n"
	.string "knocking you around...$"

Route213_Text_SNEast1:
	.string "Grunt: But, boy, this Galactic Bomb\n"
	.string "packs a pretty big wallop.\p"
	.string "With this baby here, there’s not\n"
	.string "much we can’t blow up.\p"
	.string "I wonder what they have planned for\n"
	.string "this?$"

Route213_Text_SNEast2:
	.string "Graw! You were eavesdropping! I was\n"
	.string "just thinking out loud!\p"
	.string "You’re a persistent pest... I’m\n"
	.string "getting tired of running away...\p"
	.string "The lake! If I reach the lake, the\n"
	.string "Commander will deal with you!$"

Route213_Text_SNLooker1:
	.string "Looker: Hello, my friend! The cargo\n"
	.string "that Team Galactic brought is\p"
	.string "worrisome, so I have come.\p"
	.string "...You say the cargo, it was a bomb?\n"
	.string "And there was an explosion at the\p"
	.string "Great Marsh?\p"
	.string "Furthermore, you are pursuing a man\n"
	.string "with funny bowl-cut hair, in an\p"
	.string "outfit that is very strange?\p"
	.string "In other words, that is Team\n"
	.string "Galactic!$"

Route213_Text_SNLooker2:
	.string "Oh, no, no, no! How did I miss it?\n"
	.string "Ah, Looker, this time you have made\p"
	.string "a mistake of the ages!\p"
	.string "The man I have just seen running\n"
	.string "away, he was the bearer of the bomb!\p"
	.string "Ach! This will not do! Wait! Wait, I\n"
	.string "say!$"
@ End of the chase

Route213_EventScript_SNHoneyTree::
	lock
	goto_if_ne VAR_SN_HONEY_TREE, 10, Route213_EventScript_SNHoneyTree_Fresh
	special SinnohHoneyReady
	goto_if_eq VAR_RESULT, TRUE, Route213_EventScript_SNHoneyTree_Battle
	msgbox SN_HoneyTree_Text_Wait, MSGBOX_DEFAULT
	release
	end
Route213_EventScript_SNHoneyTree_Battle:
	setvar VAR_SN_HONEY_TREE, 0
	setwildbattle SPECIES_WURMPLE, 5
	special SinnohHoneyTreeMon
	msgbox SN_HoneyTree_Text_Mon, MSGBOX_DEFAULT
	closemessage
	dowildbattle
	release
	end
Route213_EventScript_SNHoneyTree_Fresh:
	msgbox SN_HoneyTree_Text_Scent, MSGBOX_DEFAULT
	checkitem ITEM_HONEY
	goto_if_eq VAR_RESULT, FALSE, Route213_EventScript_SNHoneyTree_End
	msgbox SN_HoneyTree_Text_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Route213_EventScript_SNHoneyTree_End
	removeitem ITEM_HONEY
	setvar VAR_SN_HONEY_TREE, 10
	special SinnohHoneySlather
	msgbox SN_HoneyTree_Text_Done, MSGBOX_DEFAULT
Route213_EventScript_SNHoneyTree_End:
	release
	end
