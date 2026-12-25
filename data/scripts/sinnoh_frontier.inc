@ Battle Castle, Battle Hall and Battle Arcade. Their three lobbies and their three battle rooms share these scripts:
@ the current facility is in VAR_FRONTIER_FACILITY. See also src/sinnoh_frontier.c

	@ Expands into gStringVar4 the text for the current facility
	.macro sf_expandtext castle:req, hall:req, arcade:req
	callnative SinnohFrontier_ExpandText
	.4byte \castle
	.4byte \hall
	.4byte \arcade
	.endm

	@ Applies the movement for the current facility
	.macro sf_applymovement localId:req, castle:req, hall:req, arcade:req
	call_if_eq VAR_FRONTIER_FACILITY, FRONTIER_FACILITY_CASTLE, .Lsf_castle_\@
	call_if_eq VAR_FRONTIER_FACILITY, FRONTIER_FACILITY_HALL, .Lsf_hall_\@
	call_if_eq VAR_FRONTIER_FACILITY, FRONTIER_FACILITY_ARCADE, .Lsf_arcade_\@
	waitmovement 0
	goto .Lsf_end_\@
.Lsf_castle_\@:
	applymovement \localId, \castle
	return
.Lsf_hall_\@:
	applymovement \localId, \hall
	return
.Lsf_arcade_\@:
	applymovement \localId, \arcade
	return
.Lsf_end_\@:
	.endm

@ Lobbies

SinnohFrontier_Lobby_OnWarp::
	map_script_2 VAR_TEMP_1, 0, SinnohFrontier_EventScript_FaceNorth
	.2byte 0

SinnohFrontier_EventScript_FaceNorth::
	setvar VAR_TEMP_1, 1
	turnobject LOCALID_PLAYER, DIR_NORTH
	end

SinnohFrontier_Lobby_OnFrame::
	map_script_2 VAR_TEMP_CHALLENGE_STATUS, 0, SinnohFrontier_EventScript_GetStatus
	map_script_2 VAR_TEMP_CHALLENGE_STATUS, CHALLENGE_STATUS_SAVING, SinnohFrontier_EventScript_QuitWithoutSaving
	map_script_2 VAR_TEMP_CHALLENGE_STATUS, CHALLENGE_STATUS_PAUSED, SinnohFrontier_EventScript_Resume
	map_script_2 VAR_TEMP_CHALLENGE_STATUS, CHALLENGE_STATUS_WON, SinnohFrontier_EventScript_Won
	map_script_2 VAR_TEMP_CHALLENGE_STATUS, CHALLENGE_STATUS_LOST, SinnohFrontier_EventScript_Lost
	.2byte 0

SinnohFrontier_EventScript_GetStatus::
	frontier_getstatus
	end


SinnohFrontier_EventScript_QuitWithoutSaving::
	lock
	msgbox SinnohFrontier_Text_1, MSGBOX_DEFAULT
	closemessage
	callnative SinnohFrontier_ResetStreak
	frontier_set FRONTIER_DATA_CHALLENGE_STATUS, 0
	setvar VAR_TEMP_CHALLENGE_STATUS, 255
	release
	end

SinnohFrontier_EventScript_Won::
	lock
	frontier_isbrain
	goto_if_eq VAR_RESULT, TRUE, SinnohFrontier_EventScript_WonBrain
	sf_expandtext SinnohFrontier_Text_2, SinnohFrontier_Text_3, SinnohFrontier_Text_4
	msgbox gStringVar4, MSGBOX_DEFAULT
	goto SinnohFrontier_EventScript_GivePoints
SinnohFrontier_EventScript_WonBrain::
	sf_expandtext SinnohFrontier_Text_5, SinnohFrontier_Text_6, SinnohFrontier_Text_7
	msgbox gStringVar4, MSGBOX_DEFAULT
SinnohFrontier_EventScript_GivePoints::
	msgbox SinnohFrontier_Text_8, MSGBOX_DEFAULT
	frontier_givepoints
	msgbox BattleFrontier_Text_ObtainedXBattlePoints, MSGBOX_GETPOINTS
	goto SinnohFrontier_EventScript_EndChallenge

SinnohFrontier_EventScript_Lost::
	lock
	msgbox SinnohFrontier_Text_9, MSGBOX_DEFAULT
SinnohFrontier_EventScript_EndChallenge::
	message SinnohFrontier_Text_10
	waitmessage
	special LoadPlayerParty
	special HealPlayerParty
	setvar VAR_0x8005, 0
	callnative SinnohFrontier_Save
	playse SE_SAVE
	waitse
	msgbox SinnohFrontier_Text_11, MSGBOX_DEFAULT
	closemessage
	setvar VAR_TEMP_CHALLENGE_STATUS, 255
	callnative UpdateFollowingPokemon
	release
	end

SinnohFrontier_EventScript_Resume::
	lock
	msgbox SinnohFrontier_Text_12, MSGBOX_DEFAULT
	message SinnohFrontier_Text_13
	waitmessage
	setvar VAR_0x8005, CHALLENGE_STATUS_SAVING
	callnative SinnohFrontier_Save
	playse SE_SAVE
	waitse
	frontier_set FRONTIER_DATA_PAUSED, FALSE
	goto SinnohFrontier_EventScript_WarpToRoom

@ The lobbies set VAR_FRONTIER_FACILITY before calling this
SinnohFrontier_EventScript_Attendant::
	lock
	faceplayer
	special SavePlayerParty
	sf_expandtext SinnohFrontier_Text_14, SinnohFrontier_Text_15, SinnohFrontier_Text_16
	msgbox gStringVar4, MSGBOX_DEFAULT
SinnohFrontier_EventScript_AskChallenge::
	message SinnohFrontier_Text_17
	waitmessage
	dynmultichoice 17, 4, FALSE, 4, 0, DYN_MULTICHOICE_CB_NONE, SinnohFrontier_Text_18, SinnohFrontier_Text_19, SinnohFrontier_Text_20, SinnohFrontier_Text_21
	switch VAR_RESULT
	case 0, SinnohFrontier_EventScript_Singles
	case 1, SinnohFrontier_EventScript_Doubles
	case 2, SinnohFrontier_EventScript_Info
	goto SinnohFrontier_EventScript_Cancel

SinnohFrontier_EventScript_Info::
	sf_expandtext SinnohFrontier_Text_22, SinnohFrontier_Text_23, SinnohFrontier_Text_24
	msgbox gStringVar4, MSGBOX_DEFAULT
	msgbox SinnohFrontier_Text_25, MSGBOX_DEFAULT
	goto SinnohFrontier_EventScript_AskChallenge

SinnohFrontier_EventScript_Singles::
	setvar VAR_FRONTIER_BATTLE_MODE, FRONTIER_MODE_SINGLES
	goto SinnohFrontier_EventScript_CheckParty

SinnohFrontier_EventScript_Doubles::
	setvar VAR_FRONTIER_BATTLE_MODE, FRONTIER_MODE_DOUBLES
SinnohFrontier_EventScript_CheckParty::
	goto_if_eq VAR_FRONTIER_FACILITY, FRONTIER_FACILITY_HALL, SinnohFrontier_EventScript_CheckHallParty
	setvar VAR_RESULT, FRONTIER_LVL_50
	frontier_checkineligible
	goto_if_eq VAR_0x8004, TRUE, SinnohFrontier_EventScript_NotEnoughMons
	msgbox SinnohFrontier_Text_26, MSGBOX_DEFAULT
	fadescreen FADE_TO_BLACK
	callnative RemoveFollowingPokemon
	setvar VAR_0x8004, FRONTIER_LVL_50
	choosepartyforbattlefrontier FRONTIER_PARTY_SIZE
	goto SinnohFrontier_EventScript_PartyChosen

SinnohFrontier_EventScript_CheckHallParty::
	callnative SinnohFrontier_CheckHallParty
	goto_if_eq VAR_RESULT, FALSE, SinnohFrontier_EventScript_NotEnoughHallMons
	msgbox SinnohFrontier_Text_27, MSGBOX_DEFAULT
	fadescreen FADE_TO_BLACK
	callnative RemoveFollowingPokemon
	setvar VAR_0x8004, FRONTIER_LVL_50
	goto_if_eq VAR_FRONTIER_BATTLE_MODE, FRONTIER_MODE_DOUBLES, SinnohFrontier_EventScript_ChooseTwo
	choosepartyforbattlefrontier 1
	goto SinnohFrontier_EventScript_HallPartyChosen
SinnohFrontier_EventScript_ChooseTwo::
	choosepartyforbattlefrontier 2
SinnohFrontier_EventScript_HallPartyChosen::
	goto_if_eq VAR_RESULT, 0, SinnohFrontier_EventScript_LoadPartyCancel
	callnative SinnohFrontier_CheckHallSpecies
	goto_if_eq VAR_RESULT, FALSE, SinnohFrontier_EventScript_PartyChosenOk
	msgbox SinnohFrontier_Text_28, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, SinnohFrontier_EventScript_LoadPartyCancel
	callnative SinnohFrontier_ResetStreak
	goto SinnohFrontier_EventScript_PartyChosenOk

SinnohFrontier_EventScript_PartyChosen::
	goto_if_eq VAR_RESULT, 0, SinnohFrontier_EventScript_LoadPartyCancel
SinnohFrontier_EventScript_PartyChosenOk::
	msgbox SinnohFrontier_Text_29, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, SinnohFrontier_EventScript_LoadPartyCancel
	frontier_set FRONTIER_DATA_SELECTED_MON_ORDER
	setvar VAR_TEMP_CHALLENGE_STATUS, 0
	callnative SinnohFrontier_InitChallenge
	special LoadPlayerParty
	closemessage
	delay 2
	call Common_EventScript_SaveGame
	setvar VAR_TEMP_CHALLENGE_STATUS, 255
	goto_if_eq VAR_RESULT, 0, SinnohFrontier_EventScript_SaveFailed
SinnohFrontier_EventScript_WarpToRoom::
	msgbox SinnohFrontier_Text_30, MSGBOX_DEFAULT
	closemessage
	setvar VAR_TEMP_CHALLENGE_STATUS, 0
	switch VAR_FRONTIER_FACILITY
	case FRONTIER_FACILITY_CASTLE, SinnohFrontier_EventScript_WarpToCastle
	case FRONTIER_FACILITY_HALL, SinnohFrontier_EventScript_WarpToHall
	warp MAP_SINNOH_FRONTIER_BATTLE_ARCADE_ROOM, 4, 6
	waitstate
	end
SinnohFrontier_EventScript_WarpToCastle::
	warp MAP_SINNOH_FRONTIER_BATTLE_CASTLE_ROOM, 5, 5
	waitstate
	end
SinnohFrontier_EventScript_WarpToHall::
	warp MAP_SINNOH_FRONTIER_BATTLE_HALL_ROOM, 7, 6
	waitstate
	end

SinnohFrontier_EventScript_SaveFailed::
	frontier_set FRONTIER_DATA_CHALLENGE_STATUS, 0
SinnohFrontier_EventScript_LoadPartyCancel::
	special LoadPlayerParty
	callnative UpdateFollowingPokemon
SinnohFrontier_EventScript_Cancel::
	msgbox SinnohFrontier_Text_11, MSGBOX_DEFAULT
	release
	end

SinnohFrontier_EventScript_NotEnoughMons::
	msgbox SinnohFrontier_Text_31, MSGBOX_DEFAULT
	release
	end

SinnohFrontier_EventScript_NotEnoughHallMons::
	goto_if_eq VAR_FRONTIER_BATTLE_MODE, FRONTIER_MODE_DOUBLES, SinnohFrontier_EventScript_NotEnoughHallMonsDoubles
	msgbox SinnohFrontier_Text_32, MSGBOX_DEFAULT
	release
	end
SinnohFrontier_EventScript_NotEnoughHallMonsDoubles::
	msgbox SinnohFrontier_Text_33, MSGBOX_DEFAULT
	release
	end

SinnohFrontier_EventScript_ShowRecords::
	lockall
	callnative SinnohFrontier_ShowRecords
	waitbuttonpress
	callnative SinnohFrontier_HideRecords
	releaseall
	end

@ Battle rooms

SinnohFrontier_Room_OnTransition::
	setflag FLAG_HIDE_SINNOH_FRONTIER_OPPONENT
	end

SinnohFrontier_Room_OnWarp::
	map_script_2 VAR_TEMP_1, 0, SinnohFrontier_EventScript_TurnPlayer
	.2byte 0

SinnohFrontier_EventScript_TurnPlayer::
	setvar VAR_TEMP_1, 1
	turnobject LOCALID_PLAYER, DIR_EAST
	end

SinnohFrontier_Room_OnFrame::
	map_script_2 VAR_TEMP_0, 0, SinnohFrontier_EventScript_EnterRoom
	.2byte 0

SinnohFrontier_EventScript_EnterRoom::
	lockall
	setvar VAR_TEMP_0, 1
	callnative SinnohFrontier_EnterRoom
	call SinnohFrontier_EventScript_FaceHost
	frontier_get FRONTIER_DATA_BATTLE_NUM
	goto_if_ne VAR_RESULT, 0, SinnohFrontier_EventScript_NextBattle
	sf_expandtext SinnohFrontier_Text_34, SinnohFrontier_Text_35, SinnohFrontier_Text_36
	msgbox gStringVar4, MSGBOX_DEFAULT
SinnohFrontier_EventScript_NextBattle::
	callnative SinnohFrontier_IsRoundOver
	goto_if_eq VAR_RESULT, TRUE, SinnohFrontier_EventScript_RoundWon
	frontier_getbrainstatus
	copyvar VAR_TEMP_F, VAR_RESULT
	call_if_ne VAR_TEMP_F, FRONTIER_BRAIN_NOT_READY, SinnohFrontier_EventScript_AnnounceBrain
	goto_if_eq VAR_FRONTIER_FACILITY, FRONTIER_FACILITY_CASTLE, SinnohFrontier_EventScript_Castle
SinnohFrontier_EventScript_AskReady::
	callnative SinnohFrontier_IsRoundOver
	goto_if_ne VAR_TEMP_F, FRONTIER_BRAIN_NOT_READY, SinnohFrontier_EventScript_AskReadyBrain
	message SinnohFrontier_Text_37
	waitmessage
	goto SinnohFrontier_EventScript_ReadyMenu
SinnohFrontier_EventScript_AskReadyBrain::
	message SinnohFrontier_Text_38
	waitmessage
SinnohFrontier_EventScript_ReadyMenu::
	multichoice 20, 6, MULTI_GO_ON_REST_RETIRE, TRUE
	switch VAR_RESULT
	case 1, SinnohFrontier_EventScript_Rest
	case 2, SinnohFrontier_EventScript_Retire
	goto_if_eq VAR_FRONTIER_FACILITY, FRONTIER_FACILITY_ARCADE, SinnohFrontier_EventScript_Arcade
	goto SinnohFrontier_EventScript_Hall

SinnohFrontier_EventScript_AnnounceBrain::
	playse SE_PIN
	sf_expandtext SinnohFrontier_Text_39, SinnohFrontier_Text_40, SinnohFrontier_Text_41
	msgbox gStringVar4, MSGBOX_DEFAULT
	return

SinnohFrontier_EventScript_Rest::
	msgbox SinnohFrontier_Text_42, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, SinnohFrontier_EventScript_BackToMenu
	message SinnohFrontier_Text_43
	waitmessage
	setvar VAR_0x8005, CHALLENGE_STATUS_PAUSED
	callnative SinnohFrontier_Save
	playse SE_SAVE
	waitse
	fadescreen FADE_TO_BLACK
	frontier_reset
	end

SinnohFrontier_EventScript_Retire::
	sf_expandtext SinnohFrontier_Text_44, SinnohFrontier_Text_45, SinnohFrontier_Text_46
	msgbox gStringVar4, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, SinnohFrontier_EventScript_BackToMenu
	callnative SinnohFrontier_ResetStreak
	goto SinnohFrontier_EventScript_WarpToLobbyLost

SinnohFrontier_EventScript_BackToMenu::
	goto_if_eq VAR_FRONTIER_FACILITY, FRONTIER_FACILITY_CASTLE, SinnohFrontier_EventScript_CastleMenu
	goto SinnohFrontier_EventScript_AskReady

@ Battle Hall
SinnohFrontier_EventScript_Hall::
	goto_if_ne VAR_TEMP_F, FRONTIER_BRAIN_NOT_READY, SinnohFrontier_EventScript_HallPrepare
	message SinnohFrontier_Text_47
	waitmessage
	callnative SinnohFrontier_ChooseHallType
	waitstate
	goto_if_eq VAR_RESULT, FALSE, SinnohFrontier_EventScript_AskReady
	msgbox SinnohFrontier_Text_48, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, SinnohFrontier_EventScript_Hall
SinnohFrontier_EventScript_HallPrepare::
	callnative SinnohFrontier_PrepareOpponent
	goto SinnohFrontier_EventScript_Battle

@ Battle Arcade
SinnohFrontier_EventScript_Arcade::
	callnative SinnohFrontier_PrepareOpponent
	msgbox SinnohFrontier_Text_49, MSGBOX_DEFAULT
	message SinnohFrontier_Text_50
	waitmessage
	callnative SinnohFrontier_PlayArcadeBoard
	waitstate
	copyvar VAR_TEMP_E, VAR_RESULT
	msgbox gStringVar4, MSGBOX_DEFAULT
	goto_if_eq VAR_TEMP_E, ARCADE_EFFECT_NO_BATTLE, SinnohFrontier_EventScript_Skip
	msgbox SinnohFrontier_Text_51, MSGBOX_DEFAULT
	goto SinnohFrontier_EventScript_Battle
SinnohFrontier_EventScript_Skip::
	callnative SinnohFrontier_SkipBattle
	goto SinnohFrontier_EventScript_NextBattle

@ Battle Castle
SinnohFrontier_EventScript_Castle::
	callnative SinnohFrontier_PrepareOpponent
SinnohFrontier_EventScript_CastleMenu::
	message SinnohFrontier_Text_52
	waitmessage
	setvar VAR_TEMP_D, CASTLE_MENU_MAIN
	call SinnohFrontier_EventScript_CastleShowMenu
	switch VAR_RESULT
	case CASTLE_CHOICE_BATTLE, SinnohFrontier_EventScript_Battle
	case CASTLE_CHOICE_SELF, SinnohFrontier_EventScript_CastleSelf
	case CASTLE_CHOICE_OPPONENT, SinnohFrontier_EventScript_CastleOpponent
	case CASTLE_CHOICE_PASS, SinnohFrontier_EventScript_CastlePass
	case CASTLE_CHOICE_REST, SinnohFrontier_EventScript_Rest
	case CASTLE_CHOICE_RETIRE, SinnohFrontier_EventScript_Retire
	goto SinnohFrontier_EventScript_CastleMenu

@ Shows the menu VAR_TEMP_D along with the Castle Points
SinnohFrontier_EventScript_CastleShowMenu::
	callnative SinnohFrontier_ShowCastlePoints
	copyvar VAR_0x8004, VAR_TEMP_D
	callnative SinnohFrontier_PushCastleMenu
	dynmultistack 13, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	callnative SinnohFrontier_HideCastlePoints
	return

SinnohFrontier_EventScript_CastlePass::
	msgbox SinnohFrontier_Text_53, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, SinnohFrontier_EventScript_CastleMenu
	callnative SinnohFrontier_CastlePass
	goto_if_ne VAR_RESULT, CASTLE_BUY_OK, SinnohFrontier_EventScript_CastleNotEnough
	msgbox SinnohFrontier_Text_54, MSGBOX_DEFAULT
	callnative SinnohFrontier_SkipBattle
	goto SinnohFrontier_EventScript_NextBattle

SinnohFrontier_EventScript_CastleNotEnough::
	msgbox SinnohFrontier_Text_55, MSGBOX_DEFAULT
	goto SinnohFrontier_EventScript_CastleMenu

SinnohFrontier_EventScript_CastleSelf::
	message SinnohFrontier_Text_56
	waitmessage
	setvar VAR_TEMP_D, CASTLE_MENU_SELF
	call SinnohFrontier_EventScript_CastleShowMenu
	copyvar VAR_TEMP_E, VAR_RESULT
	switch VAR_RESULT
	case CASTLE_CHOICE_HEAL_HP, SinnohFrontier_EventScript_CastleHeal
	case CASTLE_CHOICE_HEAL_PP, SinnohFrontier_EventScript_CastleHeal
	case CASTLE_CHOICE_HEAL_ALL, SinnohFrontier_EventScript_CastleHeal
	case CASTLE_CHOICE_BERRIES, SinnohFrontier_EventScript_CastleBerries
	case CASTLE_CHOICE_ITEMS, SinnohFrontier_EventScript_CastleItems
	case CASTLE_CHOICE_RANK_HEAL, SinnohFrontier_EventScript_CastleRankUp
	case CASTLE_CHOICE_RANK_RENTAL, SinnohFrontier_EventScript_CastleRankUp
	goto SinnohFrontier_EventScript_CastleMenu

@ Asks to choose a Pokémon, its slot is in VAR_0x8004
SinnohFrontier_EventScript_CastleChooseMon::
	closemessage
	fadescreen FADE_TO_BLACK
	special ChoosePartyMon
	return

SinnohFrontier_EventScript_CastleHeal::
	call SinnohFrontier_EventScript_CastleChooseMon
	goto_if_ge VAR_0x8004, PARTY_SIZE, SinnohFrontier_EventScript_CastleSelf
	copyvar VAR_0x8006, VAR_TEMP_E
	callnative SinnohFrontier_CastleHeal
	goto_if_eq VAR_RESULT, CASTLE_BUY_NOT_ENOUGH, SinnohFrontier_EventScript_CastleNotEnough
	goto_if_eq VAR_RESULT, CASTLE_BUY_NO_EFFECT, SinnohFrontier_EventScript_CastleNoNeed
	playfanfare MUS_HEAL
	message SinnohFrontier_Text_57
	waitmessage
	waitfanfare
	goto SinnohFrontier_EventScript_CastleSelf
SinnohFrontier_EventScript_CastleNoNeed::
	msgbox SinnohFrontier_Text_58, MSGBOX_DEFAULT
	goto SinnohFrontier_EventScript_CastleSelf

SinnohFrontier_EventScript_CastleBerries::
	setvar VAR_TEMP_D, CASTLE_MENU_BERRIES
	goto SinnohFrontier_EventScript_CastleRent
SinnohFrontier_EventScript_CastleItems::
	setvar VAR_TEMP_D, CASTLE_MENU_ITEMS
SinnohFrontier_EventScript_CastleRent::
	message SinnohFrontier_Text_59
	waitmessage
	call SinnohFrontier_EventScript_CastleShowMenu
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, SinnohFrontier_EventScript_CastleSelf
	copyvar VAR_TEMP_E, VAR_RESULT
	call SinnohFrontier_EventScript_CastleChooseMon
	goto_if_ge VAR_0x8004, PARTY_SIZE, SinnohFrontier_EventScript_CastleRent
	copyvar VAR_0x8006, VAR_TEMP_D
	copyvar VAR_0x8007, VAR_TEMP_E
	callnative SinnohFrontier_CastleRent
	goto_if_eq VAR_RESULT, CASTLE_BUY_NOT_ENOUGH, SinnohFrontier_EventScript_CastleNotEnough
	goto_if_eq VAR_RESULT, CASTLE_BUY_NO_EFFECT, SinnohFrontier_EventScript_CastleNoNeed
	playse SE_SUCCESS
	msgbox SinnohFrontier_Text_60, MSGBOX_DEFAULT
	goto SinnohFrontier_EventScript_CastleSelf

SinnohFrontier_EventScript_CastleRankUp::
	copyvar VAR_0x8006, VAR_TEMP_E
	callnative SinnohFrontier_CastleRankUp
	goto_if_ne VAR_RESULT, CASTLE_BUY_OK, SinnohFrontier_EventScript_CastleNotEnough
	playse SE_SUCCESS
	msgbox SinnohFrontier_Text_61, MSGBOX_DEFAULT
	goto SinnohFrontier_EventScript_CastleMenu

SinnohFrontier_EventScript_CastleOpponent::
	message SinnohFrontier_Text_62
	waitmessage
	setvar VAR_TEMP_D, CASTLE_MENU_OPPONENT
	call SinnohFrontier_EventScript_CastleShowMenu
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, SinnohFrontier_EventScript_CastleMenu
	copyvar VAR_TEMP_E, VAR_RESULT
	goto_if_eq VAR_RESULT, CASTLE_CHOICE_RANK_CHECK, SinnohFrontier_EventScript_CastleRankUp
	copyvar VAR_0x8006, VAR_RESULT
	callnative SinnohFrontier_CastleCheckOpponent
	goto_if_eq VAR_RESULT, CASTLE_BUY_NOT_ENOUGH, SinnohFrontier_EventScript_CastleNotEnough
	goto_if_eq VAR_RESULT, CASTLE_BUY_NEED_IDENTITY, SinnohFrontier_EventScript_CastleNeedIdentity
	msgbox gStringVar4, MSGBOX_DEFAULT
	goto SinnohFrontier_EventScript_CastleOpponent
SinnohFrontier_EventScript_CastleNeedIdentity::
	msgbox SinnohFrontier_Text_63, MSGBOX_DEFAULT
	goto SinnohFrontier_EventScript_CastleOpponent

@ Battles
SinnohFrontier_EventScript_Battle::
	closemessage
	applymovement LOCALID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	call_if_eq VAR_FRONTIER_FACILITY, FRONTIER_FACILITY_CASTLE, SinnohFrontier_EventScript_HideDarach
	addobject LOCALID_SINNOH_FRONTIER_OPPONENT
	sf_applymovement LOCALID_SINNOH_FRONTIER_OPPONENT, SinnohFrontier_Movement_CastleEnter, SinnohFrontier_Movement_HallEnter, SinnohFrontier_Movement_ArcadeEnter
	call_if_ne VAR_TEMP_F, FRONTIER_BRAIN_NOT_READY, SinnohFrontier_EventScript_BrainIntro
	callnative SinnohFrontier_BufferOpponentIntro
	call_if_ne VAR_TEMP_F, FRONTIER_BRAIN_NOT_READY, SinnohFrontier_EventScript_BrainChallenge
	msgbox gStringVar4, MSGBOX_DEFAULT
	closemessage
	callnative SinnohFrontier_BeforeBattle
	dofacilitytrainerbattle FACILITY_BATTLE_SINNOH
	waitstate
	callnative SinnohFrontier_AfterBattle
	goto_if_eq VAR_RESULT, FALSE, SinnohFrontier_EventScript_WarpToLobbyLost
	goto_if_ne VAR_TEMP_F, FRONTIER_BRAIN_NOT_READY, SinnohFrontier_EventScript_BrainDefeated
	sf_applymovement LOCALID_SINNOH_FRONTIER_OPPONENT, SinnohFrontier_Movement_CastleExit, SinnohFrontier_Movement_HallExit, SinnohFrontier_Movement_ArcadeExit
	removeobject LOCALID_SINNOH_FRONTIER_OPPONENT
	call SinnohFrontier_EventScript_FaceHost
	goto_if_eq VAR_FRONTIER_FACILITY, FRONTIER_FACILITY_CASTLE, SinnohFrontier_EventScript_CastlePoints
	callnative SinnohFrontier_IsRoundOver
	goto_if_eq VAR_RESULT, TRUE, SinnohFrontier_EventScript_RoundWon
	sf_expandtext SinnohFrontier_Text_64, SinnohFrontier_Text_65, SinnohFrontier_Text_66
	msgbox gStringVar4, MSGBOX_DEFAULT
	playfanfare MUS_HEAL
	waitfanfare
	goto SinnohFrontier_EventScript_NextBattle

@ The Castle Valet is the host too
SinnohFrontier_EventScript_HideDarach::
	goto_if_eq VAR_TEMP_F, FRONTIER_BRAIN_NOT_READY, SinnohFrontier_EventScript_HideDarachEnd
	removeobject LOCALID_SINNOH_FRONTIER_HOST
SinnohFrontier_EventScript_HideDarachEnd::
	return

SinnohFrontier_EventScript_FaceHost::
	sf_applymovement LOCALID_PLAYER, Common_Movement_FaceUp, Common_Movement_FaceDown, Common_Movement_FaceDown
	return

SinnohFrontier_EventScript_CastlePoints::
	switch VAR_0x8004
	case 0, SinnohFrontier_EventScript_CastleFantastic
	case 1, SinnohFrontier_EventScript_CastleRemarkable
	case 2, SinnohFrontier_EventScript_CastleHardFought
	msgbox SinnohFrontier_Text_67, MSGBOX_DEFAULT
	goto SinnohFrontier_EventScript_CastleGetPoints
SinnohFrontier_EventScript_CastleFantastic::
	msgbox SinnohFrontier_Text_68, MSGBOX_DEFAULT
	goto SinnohFrontier_EventScript_CastleGetPoints
SinnohFrontier_EventScript_CastleRemarkable::
	msgbox SinnohFrontier_Text_69, MSGBOX_DEFAULT
	goto SinnohFrontier_EventScript_CastleGetPoints
SinnohFrontier_EventScript_CastleHardFought::
	msgbox SinnohFrontier_Text_70, MSGBOX_DEFAULT
SinnohFrontier_EventScript_CastleGetPoints::
	playse SE_SUCCESS
	msgbox SinnohFrontier_Text_71, MSGBOX_DEFAULT
	goto SinnohFrontier_EventScript_NextBattle

@ Frontier Brains, their status is in VAR_TEMP_F
SinnohFrontier_EventScript_BrainIntro::
	frontier_get FRONTIER_DATA_HEARD_BRAIN_SPEECH
	goto_if_ne VAR_RESULT, FALSE, SinnohFrontier_EventScript_BrainIntroEnd
	goto_if_eq VAR_TEMP_F, FRONTIER_BRAIN_GOLD, SinnohFrontier_EventScript_BrainIntroGold
	goto_if_ne VAR_TEMP_F, FRONTIER_BRAIN_SILVER, SinnohFrontier_EventScript_BrainIntroEnd
	sf_expandtext SinnohFrontier_Text_72, SinnohFrontier_Text_73, SinnohFrontier_Text_74
	msgbox gStringVar4, MSGBOX_DEFAULT
	goto SinnohFrontier_EventScript_BrainIntroHeard
SinnohFrontier_EventScript_BrainIntroGold::
	sf_expandtext SinnohFrontier_Text_75, SinnohFrontier_Text_76, SinnohFrontier_Text_77
	msgbox gStringVar4, MSGBOX_DEFAULT
SinnohFrontier_EventScript_BrainIntroHeard::
	frontier_set FRONTIER_DATA_HEARD_BRAIN_SPEECH
SinnohFrontier_EventScript_BrainIntroEnd::
	return

SinnohFrontier_EventScript_BrainChallenge::
	sf_expandtext SinnohFrontier_Text_78, SinnohFrontier_Text_79, SinnohFrontier_Text_80
	return

SinnohFrontier_EventScript_BrainDefeated::
	goto_if_eq VAR_TEMP_F, FRONTIER_BRAIN_SILVER, SinnohFrontier_EventScript_BrainDefeatedSilver
	goto_if_eq VAR_TEMP_F, FRONTIER_BRAIN_GOLD, SinnohFrontier_EventScript_BrainDefeatedGold
	goto SinnohFrontier_EventScript_WarpToLobbyWon
SinnohFrontier_EventScript_BrainDefeatedSilver::
	sf_expandtext SinnohFrontier_Text_81, SinnohFrontier_Text_82, SinnohFrontier_Text_83
	msgbox gStringVar4, MSGBOX_DEFAULT
	frontier_givesymbol
	playfanfare MUS_OBTAIN_SYMBOL
	sf_expandtext SinnohFrontier_Text_84, SinnohFrontier_Text_85, SinnohFrontier_Text_86
	message gStringVar4
	waitmessage
	waitfanfare
	sf_expandtext SinnohFrontier_Text_87, SinnohFrontier_Text_88, SinnohFrontier_Text_89
	msgbox gStringVar4, MSGBOX_DEFAULT
	goto SinnohFrontier_EventScript_WarpToLobbyWon
SinnohFrontier_EventScript_BrainDefeatedGold::
	sf_expandtext SinnohFrontier_Text_90, SinnohFrontier_Text_91, SinnohFrontier_Text_92
	msgbox gStringVar4, MSGBOX_DEFAULT
	frontier_givesymbol
	playfanfare MUS_OBTAIN_SYMBOL
	sf_expandtext SinnohFrontier_Text_93, SinnohFrontier_Text_94, SinnohFrontier_Text_95
	message gStringVar4
	waitmessage
	waitfanfare
	sf_expandtext SinnohFrontier_Text_96, SinnohFrontier_Text_97, SinnohFrontier_Text_98
	msgbox gStringVar4, MSGBOX_DEFAULT
	goto SinnohFrontier_EventScript_WarpToLobbyWon

SinnohFrontier_EventScript_RoundWon::
	goto_if_ne VAR_FRONTIER_FACILITY, FRONTIER_FACILITY_CASTLE, SinnohFrontier_EventScript_WarpToLobbyWon
	msgbox SinnohFrontier_Text_99, MSGBOX_DEFAULT
SinnohFrontier_EventScript_WarpToLobbyWon::
	frontier_set FRONTIER_DATA_CHALLENGE_STATUS, CHALLENGE_STATUS_WON
	goto SinnohFrontier_EventScript_WarpToLobby
SinnohFrontier_EventScript_WarpToLobbyLost::
	frontier_set FRONTIER_DATA_CHALLENGE_STATUS, CHALLENGE_STATUS_LOST
SinnohFrontier_EventScript_WarpToLobby::
	closemessage
	special LoadPlayerParty
	switch VAR_FRONTIER_FACILITY
	case FRONTIER_FACILITY_CASTLE, SinnohFrontier_EventScript_WarpToCastleLobby
	case FRONTIER_FACILITY_HALL, SinnohFrontier_EventScript_WarpToHallLobby
	warp MAP_SINNOH_FRONTIER_BATTLE_ARCADE_LOBBY, 12, 5
	waitstate
	end
SinnohFrontier_EventScript_WarpToCastleLobby::
	warp MAP_SINNOH_FRONTIER_BATTLE_CASTLE_LOBBY, 5, 9
	waitstate
	end
SinnohFrontier_EventScript_WarpToHallLobby::
	warp MAP_SINNOH_FRONTIER_BATTLE_HALL_LOBBY, 5, 13
	waitstate
	end

SinnohFrontier_Movement_CastleEnter:
	walk_down
	walk_left
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	face_left
	step_end

SinnohFrontier_Movement_CastleExit:
	walk_up
	walk_up
	walk_up
	walk_right
	walk_right
	walk_right
	walk_up
	step_end

SinnohFrontier_Movement_HallEnter:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

SinnohFrontier_Movement_HallExit:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

SinnohFrontier_Movement_ArcadeEnter:
	walk_down
	walk_right
	walk_right
	walk_down
	walk_down
	walk_down
	face_left
	step_end

SinnohFrontier_Movement_ArcadeExit:
	walk_up
	walk_up
	walk_up
	walk_left
	walk_left
	walk_up
	step_end

SinnohFrontier_Text_1:
	.string "Excuse me!\p"
	.string "You didn’t save before you quit your\n"
	.string "challenge last time.\p"
	.string "Because of that, you have been\n"
	.string "disqualified from your challenge!$"

SinnohFrontier_Text_2:
	.string "Congratulations on clearing seven\n"
	.string "consecutive battles!$"

SinnohFrontier_Text_3:
	.string "Congratulations on clearing ten\n"
	.string "consecutive battles!$"

SinnohFrontier_Text_4:
	.string "You have cleared your seventh battle!\n"
	.string "Congratulations!$"

SinnohFrontier_Text_5:
	.string "To defeat even the Castle Valet... Lady\n"
	.string "Caitlin must be thrilled!$"

SinnohFrontier_Text_6:
	.string "To defeat even the Hall Matron... What a\n"
	.string "star you are!$"

SinnohFrontier_Text_7:
	.string "To defeat even the Arcade Star... It\n"
	.string "can’t have been only luck!$"

SinnohFrontier_Text_8:
	.string "For your stupendous win streak, please\n"
	.string "accept these Battle Points.$"

SinnohFrontier_Text_9:
	.string "Thank you for playing!$"

SinnohFrontier_Text_10:
	.string "Your record will be saved. Please wait.$"

SinnohFrontier_Text_11:
	.string "We hope to see you again!$"

SinnohFrontier_Text_12:
	.string "We’ve missed you!$"

SinnohFrontier_Text_13:
	.string "You must save the game before you\n"
	.string "resume your challenge. Please wait.$"

SinnohFrontier_Text_14:
	.string "Welcome to the Battle Castle!$"

SinnohFrontier_Text_15:
	.string "Welcome to the Battle Hall!$"

SinnohFrontier_Text_16:
	.string "Welcome to the Battle Arcade!$"

SinnohFrontier_Text_17:
	.string "Which challenge would you like to take?$"

SinnohFrontier_Text_18:
	.string "SINGLE BATTLE$"

SinnohFrontier_Text_19:
	.string "DOUBLE BATTLE$"

SinnohFrontier_Text_20:
	.string "INFO$"

SinnohFrontier_Text_21:
	.string "CANCEL$"

SinnohFrontier_Text_22:
	.string "At the Battle Castle, you are provided\n"
	.string "with Castle Points, CP, that you must\p"
	.string "manage.\p"
	.string "The CP are used for healing POKéMON,\n"
	.string "renting items or Berries, checking the\p"
	.string "opponent, and so on. Your POKéMON\n"
	.string "aren’t healed between the battles.\p"
	.string "CP are earned by winning matches. The\n"
	.string "amount varies by how you win.\p"
	.string "You enter three different POKéMON. The\n"
	.string "items they hold are kept in storage,\p"
	.string "and those above Lv. 50 are lowered to\n"
	.string "Lv. 50.\p"
	.string "If you manage to win seven matches in a\n"
	.string "row, you will earn Battle Points, BP.\p"
	.string "If you lose, your entire stock of CP is\n"
	.string "cleaned out to zero!$"

SinnohFrontier_Text_23:
	.string "For the Single Battle challenge, you\n"
	.string "enter one POKéMON of at least Lv. 30.\p"
	.string "The Double Battle challenge requires\n"
	.string "you to enter two of the same kind of\p"
	.string "POKéMON that are at least Lv. 30 each.\n"
	.string "Those above Lv. 50 are lowered to Lv.\p"
	.string "50.\p"
	.string "Before each battle, you will be asked\n"
	.string "to choose the type of the POKéMON you\p"
	.string "want to battle. Each win raises the\n"
	.string "rank of that type.\p"
	.string "Winning-streak records are kept for\n"
	.string "individual kinds of POKéMON. That makes\p"
	.string "it possible for any kind of POKéMON to\n"
	.string "aim for no. 1.\p"
	.string "If you manage to win ten matches in a\n"
	.string "row, you will earn Battle Points, BP.$"

SinnohFrontier_Text_24:
	.string "At the Battle Arcade, a game board is\n"
	.string "activated before every match.\p"
	.string "Depending on what comes up on the game\n"
	.string "board, an event takes place. Some\p"
	.string "events will be good for the challenger,\n"
	.string "while others won’t be.\p"
	.string "The orange panels are for the foe, the\n"
	.string "blue ones for you, the green ones are\p"
	.string "for the field and the white ones are\n"
	.string "special.\p"
	.string "You enter three different POKéMON. The\n"
	.string "items they hold are kept in storage,\p"
	.string "and those above Lv. 50 are lowered to\n"
	.string "Lv. 50.\p"
	.string "If you manage to win seven matches in a\n"
	.string "row, you will earn Battle Points, BP.$"

SinnohFrontier_Text_25:
	.string "If you want to interrupt your\n"
	.string "challenge, please save the game with\p"
	.string "REST.\p"
	.string "If you don’t save, you will be\n"
	.string "disqualified from your challenge.$"

SinnohFrontier_Text_26:
	.string "Please select the three POKéMON you\n"
	.string "wish to enter.$"

SinnohFrontier_Text_27:
	.string "Please choose the POKéMON you wish to\n"
	.string "enter.$"

SinnohFrontier_Text_28:
	.string "There is an ongoing winning streak\n"
	.string "saved for {STR_VAR_1}.\p"
	.string "Delete this record and start a new\n"
	.string "challenge with {STR_VAR_2}?$"

SinnohFrontier_Text_29:
	.string "You must save the game before I show\n"
	.string "you in. Is that okay?$"

SinnohFrontier_Text_30:
	.string "Right this way, please!$"

SinnohFrontier_Text_31:
	.string "Excuse me!\p"
	.string "You don’t have three different POKéMON\n"
	.string "that can enter. Eggs and some special\p"
	.string "POKéMON are ineligible.\p"
	.string "Please come see me when you are ready.$"

SinnohFrontier_Text_32:
	.string "Excuse me!\p"
	.string "You don’t have a single eligible\n"
	.string "POKéMON of at least Lv. 30!\p"
	.string "Please come see me when you are ready.$"

SinnohFrontier_Text_33:
	.string "Excuse me!\p"
	.string "For Double Battles, you must have two\n"
	.string "of the same kind of POKéMON that are\p"
	.string "at least Lv. 30 each.\p"
	.string "Please come see me when you are ready.$"

SinnohFrontier_Text_34:
	.string "Darach: Welcome to the Battle Castle.\n"
	.string "My name is Darach.\p"
	.string "I will be your host on behalf of Lady\n"
	.string "Caitlin, the owner of the castle.\p"
	.string "As per the rules, I must ask for your\n"
	.string "POKéMON’s held items. They will be\p"
	.string "returned to you when you leave.\p"
	.string "I also have for you 10 Castle Points,\n"
	.string "CP, that can only be used here.$"

SinnohFrontier_Text_35:
	.string "Welcome to the stage of the Battle\n"
	.string "Hall!\p"
	.string "Let everyone see how brightly your\n"
	.string "favorite POKéMON can shine!$"

SinnohFrontier_Text_36:
	.string "First, I’ll need to hold on to any items\n"
	.string "held by your POKéMON.\p"
	.string "Welcome to the Battle Arcade!$"

SinnohFrontier_Text_37:
	.string "Battle no. {STR_VAR_1} is next! Are you\n"
	.string "ready?$"

SinnohFrontier_Text_38:
	.string "Your next match is against our Frontier\n"
	.string "Brain. Are you ready?$"

SinnohFrontier_Text_39:
	.string "Darach: {PLAYER}, congratulations!\p"
	.string "You are to be commended on your\n"
	.string "mastery for keeping the streak alive.\p"
	.string "Our owner, recognizing your worth,\n"
	.string "demands you battle the Castle Valet.\p"
	.string "You are prepared, yes?$"

SinnohFrontier_Text_40:
	.string "Excuse me! Please hold on a moment.\p"
	.string "In recognition of your remarkable\n"
	.string "winning streak, our Frontier Brain is\p"
	.string "demanding a match with you.\p"
	.string "Actually, you have no choice. You must\n"
	.string "battle our Hall Matron!$"

SinnohFrontier_Text_41:
	.string "Congratulations, Trainer!\p"
	.string "In recognition of your outstanding\n"
	.string "skill, our Frontier Brain is demanding a\p"
	.string "match with you.\p"
	.string "So, your next match is against the\n"
	.string "Arcade Star; no ifs or buts!$"

SinnohFrontier_Text_42:
	.string "Would you like to save and take a break\n"
	.string "from playing?$"

SinnohFrontier_Text_43:
	.string "Saving... Don’t turn off the power.$"

SinnohFrontier_Text_44:
	.string "Do you wish to retire from this Battle\n"
	.string "Castle challenge?$"

SinnohFrontier_Text_45:
	.string "Would you like to retire from this\n"
	.string "Battle Hall challenge?$"

SinnohFrontier_Text_46:
	.string "Would you like to retire from this\n"
	.string "challenge?$"

SinnohFrontier_Text_47:
	.string "Please choose the type of POKéMON you\n"
	.string "will battle.$"

SinnohFrontier_Text_48:
	.string "Will you battle the {STR_VAR_1}-type,\n"
	.string "Rank {STR_VAR_2} POKéMON?$"

SinnohFrontier_Text_49:
	.string "Without further ado... Let’s activate\n"
	.string "the game board!$"

SinnohFrontier_Text_50:
	.string "Press the A Button to stop it!$"

SinnohFrontier_Text_51:
	.string "OK! Let the battle commence!$"

SinnohFrontier_Text_52:
	.string "Darach: Please choose what you wish to\n"
	.string "do.$"

SinnohFrontier_Text_53:
	.string "Would you like to take a pass and avoid\n"
	.string "battling this Trainer? It will cost 50\p"
	.string "CP.$"

SinnohFrontier_Text_54:
	.string "Caitlin: ...Pass? ...How uncouth!$"

SinnohFrontier_Text_55:
	.string "Darach: I’m terribly sorry. You have\n"
	.string "insufficient CP.$"

SinnohFrontier_Text_56:
	.string "Darach: You may heal a POKéMON or rent\n"
	.string "an item for it.$"

SinnohFrontier_Text_57:
	.string "{STR_VAR_1} was restored to health!$"

SinnohFrontier_Text_58:
	.string "Darach: {STR_VAR_1} has no need of\n"
	.string "that.$"

SinnohFrontier_Text_59:
	.string "Darach: Which one would you like to\n"
	.string "rent?$"

SinnohFrontier_Text_60:
	.string "{STR_VAR_1} was given the {STR_VAR_2}\n"
	.string "to hold.$"

SinnohFrontier_Text_61:
	.string "Darach: Very well. You may now use more\n"
	.string "services of the castle.$"

SinnohFrontier_Text_62:
	.string "Darach: You may check on your\n"
	.string "opponent’s POKéMON.$"

SinnohFrontier_Text_63:
	.string "Darach: You must check the identity of\n"
	.string "the POKéMON first.$"

SinnohFrontier_Text_64:
	.string "...$"

SinnohFrontier_Text_65:
	.string "Your POKéMON will be fully restored.$"

SinnohFrontier_Text_66:
	.string "Good going! We’ll heal your POKéMON now.$"

SinnohFrontier_Text_67:
	.string "Darach: {PLAYER}, good effort...$"

SinnohFrontier_Text_68:
	.string "Darach: {PLAYER}, bravo. A fantastic\n"
	.string "victory, to be sure.$"

SinnohFrontier_Text_69:
	.string "Darach: {PLAYER}, well done. A quite\n"
	.string "remarkable victory it was.$"

SinnohFrontier_Text_70:
	.string "Darach: {PLAYER}, good show. A\n"
	.string "hard-fought win, yes?$"

SinnohFrontier_Text_71:
	.string "Lady Caitlin has instructed me to award\n"
	.string "you {STR_VAR_1} CP.$"

SinnohFrontier_Text_72:
	.string "Darach: Welcome.\p"
	.string "I am Darach, as you know, and I am the\n"
	.string "Castle Valet.\p"
	.string "Lady Caitlin, my employer, is not one to\n"
	.string "accept defeat willingly.\p"
	.string "However, for a reason I’m not at liberty\n"
	.string "to disclose, she cannot battle.\p"
	.string "Consequently, I will do battle in her\n"
	.string "ladyship’s place.\p"
	.string "...Let me assure you that you won’t be\n"
	.string "shortchanged by facing me.$"

SinnohFrontier_Text_73:
	.string "Argenta: My Battle Hall allows Trainers\n"
	.string "to mount challenges with their one\p"
	.string "favorite POKéMON.\p"
	.string "I imagine there were tense moments\n"
	.string "getting here with your chosen one.\p"
	.string "But understand that one shines the\n"
	.string "brightest when a challenge is overcome.\p"
	.string "I am Argenta, and I am your final and\n"
	.string "most daunting challenge.\p"
	.string "I dare you to overcome my challenge.$"

SinnohFrontier_Text_74:
	.string "Dahlia: No need to worry. Let chance do\n"
	.string "what it does.\p"
	.string "Like surprises from the game board,\n"
	.string "life goes through twists and turns.\p"
	.string "No need to worry. Things will go as they\n"
	.string "will.\p"
	.string "But, enough of that. I know one thing\n"
	.string "for certain.\p"
	.string "You have arrived here not merely\n"
	.string "because you were lucky.\p"
	.string "Let us not waste any time. I wish to\n"
	.string "test your skills myself!$"

SinnohFrontier_Text_75:
	.string "Darach: Your mastery of POKéMON is as\n"
	.string "breathtaking as ever.\p"
	.string "{PLAYER}, you certainly are to be\n"
	.string "commended.\p"
	.string "...However, if I may say so, I noticed\n"
	.string "something about the way you battle.\p"
	.string "After all, I have had the opportunity\n"
	.string "to watch you closely firsthand.\p"
	.string "So, what is it that I noticed?\p"
	.string "As a Trainer myself, it is but proper\n"
	.string "etiquette to show you in a battle.$"

SinnohFrontier_Text_76:
	.string "Argenta: Well! My goodness, your\n"
	.string "POKéMON... It’s got star power beyond\p"
	.string "belief.\p"
	.string "Even from inside its POKé BALL, I can\n"
	.string "feel its charismatic brilliance.\p"
	.string "But I’m the Hall Matron. I’ll be the\n"
	.string "judge of that.\p"
	.string "I must battle it for myself and see if\n"
	.string "that brilliance is genuine.\p"
	.string "That is why we must battle now.$"

SinnohFrontier_Text_77:
	.string "Dahlia: No need to worry. Let chance do\n"
	.string "what it does.\p"
	.string "Like surprises from the game board,\n"
	.string "life goes through twists and turns.\p"
	.string "But, enough of that. You are proving\n"
	.string "yourself incredible.\p"
	.string "Are you incredible because you are so\n"
	.string "lucky you shrug off bad luck entirely?\p"
	.string "Or, are you so incredibly talented to\n"
	.string "not be swayed by luck, good or bad?\p"
	.string "I wish to see for myself what brought\n"
	.string "you to me today!$"

SinnohFrontier_Text_78:
	.string "Darach: Very well... Shall we begin? En\n"
	.string "garde!$"

SinnohFrontier_Text_79:
	.string "Argenta: What POKéMON do you want up\n"
	.string "on stage? I can’t wait!$"

SinnohFrontier_Text_80:
	.string "Dahlia: Always be smiling! Luck comes to\n"
	.string "those who are happy!$"

SinnohFrontier_Text_81:
	.string "Darach: {PLAYER}, you are truly in\n"
	.string "possession of a superlative talent!\p"
	.string "I drew on every reserve of experience\n"
	.string "and etiquette handed down through our\p"
	.string "heritage of glorious servitude.\p"
	.string "But even then, I failed to fend off\n"
	.string "your inspired and inspiring challenge.$"

SinnohFrontier_Text_82:
	.string "Argenta: A good Trainer doesn’t force\n"
	.string "their favorite on anyone.\p"
	.string "A good one keeps with their favorite\n"
	.string "without drama or fanfare.\p"
	.string "That is how I see it, at least.\p"
	.string "And, by the way I see it, you’re an\n"
	.string "excellent Trainer!$"

SinnohFrontier_Text_83:
	.string "Dahlia: How fabulous of you!\p"
	.string "Your love of POKéMON shone through,\n"
	.string "and, in turn, your POKéMON believed in\p"
	.string "you.\p"
	.string "That is why you handled everything\n"
	.string "thrown your way splendidly.\p"
	.string "A most wonderful victory it was!$"

SinnohFrontier_Text_84:
	.string "{PLAYER} received the Silver Print of\n"
	.string "the Battle Castle!$"

SinnohFrontier_Text_85:
	.string "{PLAYER} received the Silver Print of\n"
	.string "the Battle Hall!$"

SinnohFrontier_Text_86:
	.string "{PLAYER} received the Silver Print of\n"
	.string "the Battle Arcade!$"

SinnohFrontier_Text_87:
	.string "Darach: I shall see to appeasing Lady\n"
	.string "Caitlin’s displeasure at my loss.\p"
	.string "{PLAYER}, please do return to our Battle\n"
	.string "Castle. We will be delighted and honored\p"
	.string "to have you back!$"

SinnohFrontier_Text_88:
	.string "Argenta: Be sure to visit the Battle\n"
	.string "Hall again with a favorite POKéMON.\p"
	.string "Until then, bye-bye!$"

SinnohFrontier_Text_89:
	.string "Dahlia: We shall meet again, if chance\n"
	.string "wills it!$"

SinnohFrontier_Text_90:
	.string "Darach: I am humbled...\p"
	.string "What I’d perceived to be a weakness\n"
	.string "was only illusory...\p"
	.string "Or, perhaps you corrected it in the\n"
	.string "course of our battle.\p"
	.string "Regardless, your performance was\n"
	.string "stunning again.$"

SinnohFrontier_Text_91:
	.string "Argenta: You must never forget there\n"
	.string "is a place where everyone can shine.\p"
	.string "That goes for any and every kind of\n"
	.string "POKéMON, too.\p"
	.string "Spread that message in your own words.\n"
	.string "It’s one everyone should hear.$"

SinnohFrontier_Text_92:
	.string "Dahlia: Truly, it was so very fabulous\n"
	.string "of all of you!\p"
	.string "Bad luck, you cast aside, and good luck,\n"
	.string "you netted.\p"
	.string "That you did so is evidence of your\n"
	.string "abilities.\p"
	.string "By defeating me, Dahlia, you have\n"
	.string "proven your mastery brilliantly!$"

SinnohFrontier_Text_93:
	.string "{PLAYER} received the Gold Print of the\n"
	.string "Battle Castle!$"

SinnohFrontier_Text_94:
	.string "{PLAYER} received the Gold Print of the\n"
	.string "Battle Hall!$"

SinnohFrontier_Text_95:
	.string "{PLAYER} received the Gold Print of the\n"
	.string "Battle Arcade!$"

SinnohFrontier_Text_96:
	.string "Darach: Though she cannot say it, Lady\n"
	.string "Caitlin appears quite taken by your\p"
	.string "style.\p"
	.string "For her sake at the very least, please\n"
	.string "do return to our Battle Castle!$"

SinnohFrontier_Text_97:
	.string "Argenta: And now, having lost, this lady\n"
	.string "has nothing left to say at all, but...\p"
	.string "Bye-bye!$"

SinnohFrontier_Text_98:
	.string "Dahlia: I am sincerely happy for having\n"
	.string "this battle against you!$"

SinnohFrontier_Text_99:
	.string "Darach: Congratulations on clearing\n"
	.string "seven consecutive battles.$"
