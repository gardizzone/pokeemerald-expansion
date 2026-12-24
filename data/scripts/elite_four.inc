PokemonLeague_EliteFour_SetAdvanceToNextRoomMetatiles::
	applymovement LOCALID_PLAYER, Common_Movement_Delay32
	waitmovement 0
	playse SE_DOOR
	setmetatile 6, 1, METATILE_HnsLeague_OpenDoor_Frame, FALSE
	setmetatile 6, 2, METATILE_HnsLeague_OpenDoor_Opening, FALSE
	special DrawWholeMapView
	return

PokemonLeague_EliteFour_EventScript_WalkInCloseDoor::
	applymovement LOCALID_PLAYER, Common_Movement_WalkUp6
	waitmovement 0
	playse SE_TRUCK_DOOR
	setmetatile 5, 11, METATILE_HnsLeague_Entry_1, TRUE
	setmetatile 6, 11, METATILE_HnsLeague_Entry_2, TRUE
	setmetatile 7, 11, METATILE_HnsLeague_Entry_3, TRUE
	setmetatile 5, 12, METATILE_HnsLeague_Entry_4, TRUE
	setmetatile 6, 12, METATILE_HnsLeague_Entry_5, TRUE
	setmetatile 7, 12, METATILE_HnsLeague_Entry_6, TRUE
	special DrawWholeMapView
	return

@ Essentially unused, only necessary when re-entering an Elite Four room after defeating the member, which isnt normally possible
PokemonLeague_EliteFour_EventScript_ResetAdvanceToNextRoom::
	setmetatile 6, 1, METATILE_HnsLeague_OpenDoor_Frame, FALSE
	setmetatile 6, 2, METATILE_HnsLeague_OpenDoor_Opening, FALSE
	setmetatile 5, 11, METATILE_HnsLeague_Entry_1, TRUE
	setmetatile 6, 11, METATILE_HnsLeague_Entry_2, TRUE
	setmetatile 7, 11, METATILE_HnsLeague_Entry_3, TRUE
	setmetatile 5, 12, METATILE_HnsLeague_Entry_4, TRUE
	setmetatile 6, 12, METATILE_HnsLeague_Entry_5, TRUE
	setmetatile 7, 12, METATILE_HnsLeague_Entry_6, TRUE
	return

PokemonLeague_EliteFour_EventScript_CloseDoor::
	setmetatile 5, 11, METATILE_HnsLeague_Entry_1, TRUE
	setmetatile 6, 11, METATILE_HnsLeague_Entry_2, TRUE
	setmetatile 7, 11, METATILE_HnsLeague_Entry_3, TRUE
	setmetatile 5, 12, METATILE_HnsLeague_Entry_4, TRUE
	setmetatile 6, 12, METATILE_HnsLeague_Entry_5, TRUE
	setmetatile 7, 12, METATILE_HnsLeague_Entry_6, TRUE
	return
