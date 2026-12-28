PokmonLeague_MapScripts::
	.byte 0

PokmonLeague_EventScript_PtSign1::
	msgbox PokmonLeague_Text_PtSign1, MSGBOX_SIGN
	end

PokmonLeague_Text_PtSign1:
	.string "Victory Road Ahead$"

PokmonLeague_EventScript_PtSign2::
	msgbox PokmonLeague_Text_PtSign2, MSGBOX_SIGN
	end

PokmonLeague_Text_PtSign2:
	.string "POKéMON LEAGUE Ahead$"

@ Kanto scene: Blue

PokmonLeague_EventScript_KBlue::
	lockall
	addobject LOCALID_KANTO_LEAGUE_BLUE
	msgbox PokmonLeague_Text_KBlue1, MSGBOX_DEFAULT
	closemessage
	sn_walktoplayer LOCALID_KANTO_LEAGUE_BLUE, SN_SPEED_NORMAL, 0, 0
	waitmovement 0
	sn_playerface LOCALID_KANTO_LEAGUE_BLUE
	waitmovement 0
	msgbox PokmonLeague_Text_KBlue2, MSGBOX_DEFAULT
	msgbox PokmonLeague_Text_KBlue3, MSGBOX_DEFAULT
	msgbox PokmonLeague_Text_KBlue4, MSGBOX_DEFAULT
	msgbox PokmonLeague_Text_KBlue5, MSGBOX_DEFAULT
	msgbox PokmonLeague_Text_KBlue6, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_KANTO_BLUE_2, PokmonLeague_Text_KBlue7
	special HealPlayerParty
	msgbox PokmonLeague_Text_KBlue8, MSGBOX_DEFAULT
	msgbox PokmonLeague_Text_KBlue9, MSGBOX_DEFAULT
	msgbox PokmonLeague_Text_KBlue10, MSGBOX_DEFAULT
	setvar VAR_SN_K_LEAGUE, 1
	closemessage
	sn_walkto LOCALID_KANTO_LEAGUE_BLUE, 14, 35, SN_SPEED_FAST, 0, 0, 0
	waitmovement LOCALID_KANTO_LEAGUE_BLUE
	removeobject LOCALID_KANTO_LEAGUE_BLUE
	releaseall
	end

PokmonLeague_Text_KBlue1:
	.string "Blue: Took you long enough!$"

PokmonLeague_Text_KBlue2:
	.string "Blue: I got through Victory Road an\n"
	.string "hour ago. I even had time for a nap.$"

PokmonLeague_Text_KBlue3:
	.string "So this is it. The Sinnoh League. You\n"
	.string "know, back home I was the Champion\p"
	.string "once. For about ten minutes.$"

PokmonLeague_Text_KBlue4:
	.string "Then a certain somebody walked in,\n"
	.string "didn’t say a word, and took it all away.\p"
	.string "I’ve been chasing that back of his ever\n"
	.string "since.$"

PokmonLeague_Text_KBlue5:
	.string "These POKéMON here? I raised them from\n"
	.string "zero, in Sinnoh, just like you did. No\p"
	.string "excuses this time. For either of us!$"

PokmonLeague_Text_KBlue6:
	.string "Before you get to challenge anybody up\n"
	.string "there, you go through me!$"

PokmonLeague_Text_KBlue7:
	.string "Blue: What?! Again?! ...No. That was a\n"
	.string "good one.$"

PokmonLeague_Text_KBlue8:
	.string "Blue: Hah... You know what’s funny? I’m\n"
	.string "not even angry. I used to think that\p"
	.string "losing meant I was nobody.$"

PokmonLeague_Text_KBlue9:
	.string "There, I patched up your POKéMON. Can’t\n"
	.string "have people saying I tired you out.$"

PokmonLeague_Text_KBlue10:
	.string "Now get up there and win. If somebody\n"
	.string "had to beat me, it had better be the\p"
	.string "next Champion! Smell ya later!$"
@ End of scene: Blue
