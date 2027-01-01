Route213_FootstepHouse_MapScripts::
	.byte 0

Route213_FootstepHouse_EventScript_PtNpc1::
	lock
	faceplayer
	hidefollower 0
	special SinnohFootprintRead
	goto_if_set FLAG_SN_MET_FOOTSTEP, Route213_FootstepHouse_EventScript_Again
	setflag FLAG_SN_MET_FOOTSTEP
	msgbox Route213_FootstepHouse_Text_First, MSGBOX_DEFAULT
	goto Route213_FootstepHouse_EventScript_Look

Route213_FootstepHouse_EventScript_Again:
	msgbox Route213_FootstepHouse_Text_Again, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Route213_FootstepHouse_EventScript_End
	msgbox Route213_FootstepHouse_Text_Walk, MSGBOX_DEFAULT
Route213_FootstepHouse_EventScript_Look:
	closemessage
	fadescreen FADE_TO_BLACK
	playse SE_BALL_TRAY_ENTER
	delay 50
	fadescreen FADE_FROM_BLACK
	special SinnohFootprintRead
	switch VAR_0x8004
	case 0, Route213_FootstepHouse_EventScript_Say00
	case 1, Route213_FootstepHouse_EventScript_Say01
	case 2, Route213_FootstepHouse_EventScript_Say02
	case 3, Route213_FootstepHouse_EventScript_Say03
	case 4, Route213_FootstepHouse_EventScript_Say04
	case 5, Route213_FootstepHouse_EventScript_Say10
	case 6, Route213_FootstepHouse_EventScript_Say11
	case 7, Route213_FootstepHouse_EventScript_Say12
	case 8, Route213_FootstepHouse_EventScript_Say13
	case 9, Route213_FootstepHouse_EventScript_Say14
	case 10, Route213_FootstepHouse_EventScript_Say20
	case 11, Route213_FootstepHouse_EventScript_Say21
	case 12, Route213_FootstepHouse_EventScript_Say22
	case 13, Route213_FootstepHouse_EventScript_Say23
	case 14, Route213_FootstepHouse_EventScript_Say24
	case 15, Route213_FootstepHouse_EventScript_Say30
	case 16, Route213_FootstepHouse_EventScript_Say31
	case 17, Route213_FootstepHouse_EventScript_Say32
	case 18, Route213_FootstepHouse_EventScript_Say33
	case 19, Route213_FootstepHouse_EventScript_Say34
	goto Route213_FootstepHouse_EventScript_End

Route213_FootstepHouse_EventScript_Say00:
	msgbox Route213_FootstepHouse_Text_Say00, MSGBOX_DEFAULT
	goto Route213_FootstepHouse_EventScript_Done

Route213_FootstepHouse_EventScript_Say01:
	msgbox Route213_FootstepHouse_Text_Say01, MSGBOX_DEFAULT
	goto Route213_FootstepHouse_EventScript_Done

Route213_FootstepHouse_EventScript_Say02:
	msgbox Route213_FootstepHouse_Text_Say02, MSGBOX_DEFAULT
	goto Route213_FootstepHouse_EventScript_Done

Route213_FootstepHouse_EventScript_Say03:
	msgbox Route213_FootstepHouse_Text_Say03, MSGBOX_DEFAULT
	goto Route213_FootstepHouse_EventScript_Done

Route213_FootstepHouse_EventScript_Say04:
	msgbox Route213_FootstepHouse_Text_Say04, MSGBOX_DEFAULT
	goto Route213_FootstepHouse_EventScript_Done

Route213_FootstepHouse_EventScript_Say10:
	msgbox Route213_FootstepHouse_Text_Say10, MSGBOX_DEFAULT
	goto Route213_FootstepHouse_EventScript_Done

Route213_FootstepHouse_EventScript_Say11:
	msgbox Route213_FootstepHouse_Text_Say11, MSGBOX_DEFAULT
	goto Route213_FootstepHouse_EventScript_Done

Route213_FootstepHouse_EventScript_Say12:
	msgbox Route213_FootstepHouse_Text_Say12, MSGBOX_DEFAULT
	goto Route213_FootstepHouse_EventScript_Done

Route213_FootstepHouse_EventScript_Say13:
	msgbox Route213_FootstepHouse_Text_Say13, MSGBOX_DEFAULT
	goto Route213_FootstepHouse_EventScript_Done

Route213_FootstepHouse_EventScript_Say14:
	msgbox Route213_FootstepHouse_Text_Say14, MSGBOX_DEFAULT
	goto Route213_FootstepHouse_EventScript_Done

Route213_FootstepHouse_EventScript_Say20:
	msgbox Route213_FootstepHouse_Text_Say20, MSGBOX_DEFAULT
	goto Route213_FootstepHouse_EventScript_Done

Route213_FootstepHouse_EventScript_Say21:
	msgbox Route213_FootstepHouse_Text_Say21, MSGBOX_DEFAULT
	goto Route213_FootstepHouse_EventScript_Done

Route213_FootstepHouse_EventScript_Say22:
	msgbox Route213_FootstepHouse_Text_Say22, MSGBOX_DEFAULT
	goto Route213_FootstepHouse_EventScript_Done

Route213_FootstepHouse_EventScript_Say23:
	msgbox Route213_FootstepHouse_Text_Say23, MSGBOX_DEFAULT
	goto Route213_FootstepHouse_EventScript_Done

Route213_FootstepHouse_EventScript_Say24:
	msgbox Route213_FootstepHouse_Text_Say24, MSGBOX_DEFAULT
	goto Route213_FootstepHouse_EventScript_Done

Route213_FootstepHouse_EventScript_Say30:
	msgbox Route213_FootstepHouse_Text_Say30, MSGBOX_DEFAULT
	goto Route213_FootstepHouse_EventScript_Done

Route213_FootstepHouse_EventScript_Say31:
	msgbox Route213_FootstepHouse_Text_Say31, MSGBOX_DEFAULT
	goto Route213_FootstepHouse_EventScript_Done

Route213_FootstepHouse_EventScript_Say32:
	msgbox Route213_FootstepHouse_Text_Say32, MSGBOX_DEFAULT
	goto Route213_FootstepHouse_EventScript_Done

Route213_FootstepHouse_EventScript_Say33:
	msgbox Route213_FootstepHouse_Text_Say33, MSGBOX_DEFAULT
	goto Route213_FootstepHouse_EventScript_Done

Route213_FootstepHouse_EventScript_Say34:
	msgbox Route213_FootstepHouse_Text_Say34, MSGBOX_DEFAULT
	goto Route213_FootstepHouse_EventScript_Done

Route213_FootstepHouse_EventScript_Done:
	goto_if_lt VAR_0x8005, 3, Route213_FootstepHouse_EventScript_Thinks
	goto_if_set FLAG_SN_FOOTSTEP_GIFT, Route213_FootstepHouse_EventScript_Thinks
	msgbox Route213_FootstepHouse_Text_Gift, MSGBOX_DEFAULT
	giveitem ITEM_SOOTHE_BELL
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_SN_FOOTSTEP_GIFT
	goto Route213_FootstepHouse_EventScript_End

Route213_FootstepHouse_EventScript_Thinks:
	msgbox Route213_FootstepHouse_Text_Thinks, MSGBOX_DEFAULT
Route213_FootstepHouse_EventScript_End:
	closemessage
	release
	end

Route213_FootstepHouse_Text_First:
	.string "Dr. Footstep: POKéMON are quite easy\n"
	.string "for me to read.\p"
	.string "I need only to see their footprints,\n"
	.string "and their innermost thoughts are\p"
	.string "revealed to me!\p"
	.string "Oh? You are skeptical of my claim?\p"
	.string "Then, let your {STR_VAR_1} walk in\n"
	.string "front of me, right here.\p"
	.string "From its footprints, I will\n"
	.string "determine how it feels about you.$"

Route213_FootstepHouse_Text_Again:
	.string "Dr. Footstep: Do you want to check\n"
	.string "the feelings of your POKéMON again?$"

Route213_FootstepHouse_Text_Walk:
	.string "Then, let your {STR_VAR_1} walk in\n"
	.string "front of me, right here.\p"
	.string "From its footprints, I will\n"
	.string "determine how it feels about you.$"

Route213_FootstepHouse_Text_Thinks:
	.string "Dr. Footstep: ...And that is what\n"
	.string "your {STR_VAR_1} thinks of you.$"

Route213_FootstepHouse_Text_Gift:
	.string "Dr. Footstep: ...And that is what\n"
	.string "your {STR_VAR_1} thinks of you.\p"
	.string "I must say, your {STR_VAR_1} and you\n"
	.string "share a very close bond.\p"
	.string "This is for you.$"

Route213_FootstepHouse_Text_Say00:
	.string "Aww... {PLAYER} only plays with\n"
	.string "other POKéMON...\p"
	.string "{STR_VAR_2} feels neglected...\p"
	.string "Maybe {PLAYER} doesn’t like\n"
	.string "{STR_VAR_2} very much?\p"
	.string "{STR_VAR_2} will try harder for\n"
	.string "{PLAYER}.\p"
	.string "Please be nicer to me!$"

Route213_FootstepHouse_Text_Say01:
	.string "Others say there are people who\n"
	.string "aren’t very nice to POKéMON.\p"
	.string "I wonder about {PLAYER}...\p"
	.string "Will {PLAYER} look after {STR_VAR_2}\n"
	.string "nicely?\p"
	.string "Will I get to go all over with this\n"
	.string "Trainer?\p"
	.string "Can we be... Friends?$"

Route213_FootstepHouse_Text_Say02:
	.string "This adventure with {PLAYER} is lots\n"
	.string "of fun.\p"
	.string "{STR_VAR_2} gets to go places where\n"
	.string "I can’t go by myself.\p"
	.string "I get to battle POKéMON I’ve never\n"
	.string "ever seen before.\p"
	.string "I’m gonna get stronger and stronger\n"
	.string "for {PLAYER}!$"

Route213_FootstepHouse_Text_Say03:
	.string "{STR_VAR_2} and {PLAYER} make a\n"
	.string "perfectly matched combo!\p"
	.string "I’ve seen all sorts of people so\n"
	.string "far...\p"
	.string "But {PLAYER} understands\n"
	.string "{STR_VAR_2}’s feelings most!\p"
	.string "I’m a little hungry... You can tell,\n"
	.string "right?$"

Route213_FootstepHouse_Text_Say04:
	.string "If I said there can be friendship\n"
	.string "between POKéMON and people, will\p"
	.string "{STR_VAR_1}’s friends understand?\p"
	.string "But if you see {PLAYER} and\n"
	.string "{STR_VAR_2}, you will understand.\p"
	.string "Because {PLAYER} and {STR_VAR_2} are\n"
	.string "friends!$"

Route213_FootstepHouse_Text_Say10:
	.string "Why does {PLAYER} use only other\n"
	.string "POKéMON?\p"
	.string "Am I not needed much?\p"
	.string "Would I have been better off if I\n"
	.string "remained in the wild?\p"
	.string "No, I should give this Trainer a\n"
	.string "little more of a chance...$"

Route213_FootstepHouse_Text_Say11:
	.string "Humans can’t understand the cries of\n"
	.string "POKéMON, nor our feelings.\p"
	.string "However, there are some among us\n"
	.string "that understand human speech...\p"
	.string "Hehehe, {PLAYER}, you’re not bad for\n"
	.string "a human.$"

Route213_FootstepHouse_Text_Say12:
	.string "If a POKéMON were to travel alone,\n"
	.string "it would be limited as to where\p"
	.string "it could go.\p"
	.string "But traveling with a human, a\n"
	.string "POKéMON would be able to travel\p"
	.string "farther afield\p"
	.string "to more distant cities and lands.\p"
	.string "Traveling with {PLAYER} has been\n"
	.string "rewarding and reassuring.\p"
	.string "And very entertaining...$"

Route213_FootstepHouse_Text_Say13:
	.string "Some wild POKéMON frown upon others\n"
	.string "for traveling with humans.\p"
	.string "They jeer that the caught POKéMON\n"
	.string "have “forgotten the wild.”\p"
	.string "But that view is mistaken.\p"
	.string "They have just never met a Trainer\n"
	.string "who could be a great partner.\p"
	.string "A great partner like {PLAYER}, in\n"
	.string "other words...$"

Route213_FootstepHouse_Text_Say14:
	.string "{PLAYER} is... A remarkable human\n"
	.string "and Trainer.\p"
	.string "That I can always perform the best\n"
	.string "any {STR_VAR_1} possibly can...\p"
	.string "I attribute that entirely to my\n"
	.string "partner {PLAYER}.\p"
	.string "When we travel, I can see wild\n"
	.string "POKéMON eyeing us enviously...$"

Route213_FootstepHouse_Text_Say20:
	.string "That {PLAYER}... What is that\n"
	.string "Trainer thinking?\p"
	.string "Why make me join the team, then call\n"
	.string "upon me for nothing?\p"
	.string "Am I considered useless? Is the\n"
	.string "Trainer regretting having me?\p"
	.string "Does the Trainer dare disrespect\n"
	.string "this {STR_VAR_1} so easily?$"

Route213_FootstepHouse_Text_Say21:
	.string "I have little understanding of\n"
	.string "{PLAYER} as a human...\p"
	.string "{PLAYER} may not be too bad,\n"
	.string "considering that I, an oft-shunned\p"
	.string "{STR_VAR_1}, am one of the team...\p"
	.string "That said, I don’t intend to be all\n"
	.string "cheerful around {PLAYER}...$"

Route213_FootstepHouse_Text_Say22:
	.string "Our kind prefers to lurk in dark and\n"
	.string "dank places...\p"
	.string "But being with {PLAYER}, even bright\n"
	.string "and festive places seem less\p"
	.string "threatening...\p"
	.string "{PLAYER} has a strange charisma...$"

Route213_FootstepHouse_Text_Say23:
	.string "Not for a moment did I think I would\n"
	.string "be traveling with a human...\p"
	.string "If my {STR_VAR_1} friends were to\n"
	.string "see me now, they would be shocked.\p"
	.string "Or would they be envious of me...?$"

Route213_FootstepHouse_Text_Say24:
	.string "That {PLAYER} is the most impressive\n"
	.string "of humans.\p"
	.string "It takes a lot to make me,\n"
	.string "{STR_VAR_2}, sunny and cheerful!\p"
	.string "As a show of affection, I should\n"
	.string "chomp down on the Trainer’s neck...\p"
	.string "Hahaha... Have no fear... I was\n"
	.string "merely joking...$"

Route213_FootstepHouse_Text_Say30:
	.string "Hnurrrr... Hunh? This is... Where?\p"
	.string "{PLAYER}’s house, is this? It’s not?\n"
	.string "Hnurrr...\p"
	.string "If you don’t need me for anything,\n"
	.string "can I go back to my Ball?\p"
	.string "Hnurrr...$"

Route213_FootstepHouse_Text_Say31:
	.string "Hnurrr... Me? Uhm... I like to sleep\n"
	.string "most the time.\p"
	.string "Oh, I like to eat, too. That’s next.\p"
	.string "But what I really like is to think.\n"
	.string "I’m a very deep thinker.\p"
	.string "When I think about the future of the\n"
	.string "{STR_VAR_1} species...\p"
	.string "...Hnurrr...hunh? Oh, I forget where\n"
	.string "the time goes.\p"
	.string "Hnurrrr...$"

Route213_FootstepHouse_Text_Say32:
	.string "Hnurrr... Me? Uhm... There are lots\n"
	.string "of kinds of moves.\p"
	.string "I like those Dark-type moves, oh,\n"
	.string "and Dragon-type moves, too...\p"
	.string "How would they be for this\n"
	.string "{STR_VAR_1}?\p"
	.string "Will they be for me? Or a no, no, no\n"
	.string "sort of thing?\p"
	.string "Hnurrr...$"

Route213_FootstepHouse_Text_Say33:
	.string "Hnurrr... I don’t know how to begin\n"
	.string "saying this...\p"
	.string "I liked living quietly before I met\n"
	.string "{PLAYER}. Sssh.\p"
	.string "But I’m getting to like traveling\n"
	.string "with {PLAYER}.\p"
	.string "I think I’m getting sort of funky.\n"
	.string "Do you think I’m sort of funky?\p"
	.string "No? No funk for me? Hnurrr...$"

Route213_FootstepHouse_Text_Say34:
	.string "Hnurrr... Me? Uhm... Other POKéMON,\n"
	.string "they say to me...\p"
	.string "“You’re not thinking, are you?” How\n"
	.string "insulting they should say so.\p"
	.string "It isn’t true what they say. Think,\n"
	.string "think, think, I do that.\p"
	.string "All the time, I think hard how to\n"
	.string "help {PLAYER}. I concentrate!\p"
	.string "Hnurrr...$"

