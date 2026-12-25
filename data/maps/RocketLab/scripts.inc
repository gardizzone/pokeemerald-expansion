RocketLab_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, RocketLab_OnTransitionLegend
	.byte 0

RocketLab_OnTransitionLegend:
	call Sinnoh_EventScript_LegendVis_MEWTWO
	end

RocketLab_EventScript_Note1::
	msgbox RocketLab_Text_Note1, MSGBOX_SIGN
	end

RocketLab_Text_Note1:
	.string "The screen still works.\p"
	.string "July 5. Guyana, South America. A new\n"
	.string "POKéMON was discovered deep in the\p"
	.string "jungle.$"

RocketLab_EventScript_Note2::
	msgbox RocketLab_Text_Note2, MSGBOX_SIGN
	end

RocketLab_Text_Note2:
	.string "February 6. MEW gave birth. We named\n"
	.string "the newborn MEWTWO.\p"
	.string "It is the last entry from Cinnabar\n"
	.string "Island.$"

RocketLab_EventScript_Note3::
	msgbox RocketLab_Text_Note3, MSGBOX_SIGN
	end

RocketLab_Text_Note3:
	.string "TEAM ROCKET, transfer log. Subject\n"
	.string "moved to Sinnoh, away from the ruins of\p"
	.string "the Mansion. TEAM GALACTIC pays for\n"
	.string "the machines.$"

RocketLab_EventScript_Note4::
	msgbox RocketLab_Text_Note4, MSGBOX_SIGN
	end

RocketLab_Text_Note4:
	.string "Subject does not eat. Subject does not\n"
	.string "sleep. Subject asked today who we are.\p"
	.string "Nobody answered.$"

RocketLab_EventScript_Note5::
	msgbox RocketLab_Text_Note5, MSGBOX_SIGN
	end

RocketLab_Text_Note5:
	.string "G. closes the project. All staff leave\n"
	.string "tonight. The door locks from the\p"
	.string "outside.\p"
	.string "The subject did not try to stop us. It\n"
	.string "only watched.$"
