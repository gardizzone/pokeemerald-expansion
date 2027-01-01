@ The Galactic Bomb chase after the explosion at the Great Marsh.
@ VAR_SN_CHASE: 0 not started, 1 seek him on Route 213, 2 met at the Pastoria end, 3 met on the beach, 4 met by the hotel cafe,
@ 5 beaten at Valor Lakefront, 6 Saturn driven off the lake shore

Sinnoh_EventScript_ChaseState::
	goto_if_ge VAR_SN_CHASE, 6, Sinnoh_EventScript_ChaseState_End
	goto_if_ge VAR_SINNOH_STORY, 31, Sinnoh_EventScript_ChaseState_Over
	goto_if_set FLAG_SN_RECEIVED_SECRET_POTION, Sinnoh_EventScript_ChaseState_Won
	goto_if_defeated TRAINER_ROBERT_2, Sinnoh_EventScript_ChaseState_Won
	goto_if_ne VAR_SN_CHASE, 0, Sinnoh_EventScript_ChaseState_End
	goto_if_unset FLAG_SN_PAST_BOMB_DONE, Sinnoh_EventScript_ChaseState_End
	setvar VAR_SN_CHASE, 1
	return
Sinnoh_EventScript_ChaseState_Over:
	setvar VAR_SN_CHASE, 6
	return
Sinnoh_EventScript_ChaseState_Won:
	setvar VAR_SN_CHASE, 5
Sinnoh_EventScript_ChaseState_End:
	return
