@ Pokémon that wander the routes and towns, in the style of Heart & Soul.
@ Where more species live than fit on the screen, each visit shows one of three groups.
Sinnoh_EventScript_RotateOwMons::
	setflag FLAG_TEMP_1D
	setflag FLAG_TEMP_1E
	setflag FLAG_TEMP_1F
	random 3
	switch VAR_RESULT
	case 0, Sinnoh_EventScript_ShowOwMons1
	case 1, Sinnoh_EventScript_ShowOwMons2
	clearflag FLAG_TEMP_1F
	return

Sinnoh_EventScript_ShowOwMons1:
	clearflag FLAG_TEMP_1D
	return

Sinnoh_EventScript_ShowOwMons2:
	clearflag FLAG_TEMP_1E
	return

	.macro sn_owmon species:req, text:req
	lock
	faceplayer
	waitse
	playmoncry \species, CRY_MODE_NORMAL
	msgbox \text, MSGBOX_DEFAULT
	waitmoncry
	release
	end
	.endm

Sinnoh_EventScript_OwMon_Abomasnow::
	sn_owmon SPECIES_ABOMASNOW, Sinnoh_Text_OwMon_Abomasnow

Sinnoh_Text_OwMon_Abomasnow:
	.string "Abomasnow: Bomaaa!$"

Sinnoh_EventScript_OwMon_Abra::
	sn_owmon SPECIES_ABRA, Sinnoh_Text_OwMon_Abra

Sinnoh_Text_OwMon_Abra:
	.string "Abra: ...Zzz... Abra...$"

Sinnoh_EventScript_OwMon_Absol::
	sn_owmon SPECIES_ABSOL, Sinnoh_Text_OwMon_Absol

Sinnoh_Text_OwMon_Absol:
	.string "Absol: Abbbsol!$"

Sinnoh_EventScript_OwMon_Barboach::
	sn_owmon SPECIES_BARBOACH, Sinnoh_Text_OwMon_Barboach

Sinnoh_Text_OwMon_Barboach:
	.string "Barboach: Barbo barbo.$"

Sinnoh_EventScript_OwMon_Beautifly::
	sn_owmon SPECIES_BEAUTIFLY, Sinnoh_Text_OwMon_Beautifly

Sinnoh_Text_OwMon_Beautifly:
	.string "Beautifly: Beauuu!$"

Sinnoh_EventScript_OwMon_Bellsprout::
	sn_owmon SPECIES_BELLSPROUT, Sinnoh_Text_OwMon_Bellsprout

Sinnoh_Text_OwMon_Bellsprout:
	.string "Bellsprout: Belll!$"

Sinnoh_EventScript_OwMon_Bibarel::
	sn_owmon SPECIES_BIBAREL, Sinnoh_Text_OwMon_Bibarel

Sinnoh_Text_OwMon_Bibarel:
	.string "Bibarel: Bibaaa!$"

Sinnoh_EventScript_OwMon_Bidoof::
	sn_owmon SPECIES_BIDOOF, Sinnoh_Text_OwMon_Bidoof

Sinnoh_Text_OwMon_Bidoof:
	.string "Bidoof: Biiidoof!$"

Sinnoh_EventScript_OwMon_Bronzor::
	sn_owmon SPECIES_BRONZOR, Sinnoh_Text_OwMon_Bronzor

Sinnoh_Text_OwMon_Bronzor:
	.string "Bronzor: ...Brooon.$"

Sinnoh_EventScript_OwMon_Budew::
	sn_owmon SPECIES_BUDEW, Sinnoh_Text_OwMon_Budew

Sinnoh_Text_OwMon_Budew:
	.string "Budew: Buuu!$"

Sinnoh_EventScript_OwMon_Buizel::
	sn_owmon SPECIES_BUIZEL, Sinnoh_Text_OwMon_Buizel

Sinnoh_Text_OwMon_Buizel:
	.string "Buizel: Buiii!$"

Sinnoh_EventScript_OwMon_Buneary::
	sn_owmon SPECIES_BUNEARY, Sinnoh_Text_OwMon_Buneary

Sinnoh_Text_OwMon_Buneary:
	.string "Buneary: Bunnn!$"

Sinnoh_EventScript_OwMon_Cacnea::
	sn_owmon SPECIES_CACNEA, Sinnoh_Text_OwMon_Cacnea

Sinnoh_Text_OwMon_Cacnea:
	.string "Cacnea: Cacneee!$"

Sinnoh_EventScript_OwMon_Cacturne::
	sn_owmon SPECIES_CACTURNE, Sinnoh_Text_OwMon_Cacturne

Sinnoh_Text_OwMon_Cacturne:
	.string "Cacturne: Cacturrr...$"

Sinnoh_EventScript_OwMon_Camerupt::
	sn_owmon SPECIES_CAMERUPT, Sinnoh_Text_OwMon_Camerupt

Sinnoh_Text_OwMon_Camerupt:
	.string "Camerupt: Meruuu!$"

Sinnoh_EventScript_OwMon_Carvanha::
	sn_owmon SPECIES_CARVANHA, Sinnoh_Text_OwMon_Carvanha

Sinnoh_Text_OwMon_Carvanha:
	.string "Carvanha: Gnash! Vanha!$"

Sinnoh_EventScript_OwMon_Cascoon::
	sn_owmon SPECIES_CASCOON, Sinnoh_Text_OwMon_Cascoon

Sinnoh_Text_OwMon_Cascoon:
	.string "Cascoon: .........$"

Sinnoh_EventScript_OwMon_Chansey::
	sn_owmon SPECIES_CHANSEY, Sinnoh_Text_OwMon_Chansey

Sinnoh_Text_OwMon_Chansey:
	.string "Chansey: Chaaan!$"

Sinnoh_EventScript_OwMon_Chatot::
	sn_owmon SPECIES_CHATOT, Sinnoh_Text_OwMon_Chatot

Sinnoh_Text_OwMon_Chatot:
	.string "Chatot: Chaaat! Hello! Hello!$"

Sinnoh_EventScript_OwMon_Chinchou::
	sn_owmon SPECIES_CHINCHOU, Sinnoh_Text_OwMon_Chinchou

Sinnoh_Text_OwMon_Chinchou:
	.string "Chinchou: Chiii!$"

Sinnoh_EventScript_OwMon_Chingling::
	sn_owmon SPECIES_CHINGLING, Sinnoh_Text_OwMon_Chingling

Sinnoh_Text_OwMon_Chingling:
	.string "Chingling: Chiriiin!$"

Sinnoh_EventScript_OwMon_Corphish::
	sn_owmon SPECIES_CORPHISH, Sinnoh_Text_OwMon_Corphish

Sinnoh_Text_OwMon_Corphish:
	.string "Corphish: Snip! Corphi!$"

Sinnoh_EventScript_OwMon_Crawdaunt::
	sn_owmon SPECIES_CRAWDAUNT, Sinnoh_Text_OwMon_Crawdaunt

Sinnoh_Text_OwMon_Crawdaunt:
	.string "Crawdaunt: Dauuunt!$"

Sinnoh_EventScript_OwMon_Croagunk::
	sn_owmon SPECIES_CROAGUNK, Sinnoh_Text_OwMon_Croagunk

Sinnoh_Text_OwMon_Croagunk:
	.string "Croagunk: Croooak!$"

Sinnoh_EventScript_OwMon_Diglett::
	sn_owmon SPECIES_DIGLETT, Sinnoh_Text_OwMon_Diglett

Sinnoh_Text_OwMon_Diglett:
	.string "Diglett: Dig dig!$"

Sinnoh_EventScript_OwMon_Dugtrio::
	sn_owmon SPECIES_DUGTRIO, Sinnoh_Text_OwMon_Dugtrio

Sinnoh_Text_OwMon_Dugtrio:
	.string "Dugtrio: Trio trio trio!$"

Sinnoh_EventScript_OwMon_Dusclops::
	sn_owmon SPECIES_DUSCLOPS, Sinnoh_Text_OwMon_Dusclops

Sinnoh_Text_OwMon_Dusclops:
	.string "Dusclops: ...Clops.$"

Sinnoh_EventScript_OwMon_Dustox::
	sn_owmon SPECIES_DUSTOX, Sinnoh_Text_OwMon_Dustox

Sinnoh_Text_OwMon_Dustox:
	.string "Dustox: Dustooo!$"

Sinnoh_EventScript_OwMon_Electabuzz::
	sn_owmon SPECIES_ELECTABUZZ, Sinnoh_Text_OwMon_Electabuzz

Sinnoh_Text_OwMon_Electabuzz:
	.string "Electabuzz: Buzzz!$"

Sinnoh_EventScript_OwMon_Fearow::
	sn_owmon SPECIES_FEAROW, Sinnoh_Text_OwMon_Fearow

Sinnoh_Text_OwMon_Fearow:
	.string "Fearow: Feaaarow!$"

Sinnoh_EventScript_OwMon_Finneon::
	sn_owmon SPECIES_FINNEON, Sinnoh_Text_OwMon_Finneon

Sinnoh_Text_OwMon_Finneon:
	.string "Finneon: Finnn!$"

Sinnoh_EventScript_OwMon_Floatzel::
	sn_owmon SPECIES_FLOATZEL, Sinnoh_Text_OwMon_Floatzel

Sinnoh_Text_OwMon_Floatzel:
	.string "Floatzel: Floaaat!$"

Sinnoh_EventScript_OwMon_Gastly::
	sn_owmon SPECIES_GASTLY, Sinnoh_Text_OwMon_Gastly

Sinnoh_Text_OwMon_Gastly:
	.string "Gastly: Gassst...$"

Sinnoh_EventScript_OwMon_Gastrodon::
	sn_owmon SPECIES_GASTRODON, Sinnoh_Text_OwMon_Gastrodon

Sinnoh_Text_OwMon_Gastrodon:
	.string "Gastrodon: Gastrooo!$"

Sinnoh_EventScript_OwMon_Geodude::
	sn_owmon SPECIES_GEODUDE, Sinnoh_Text_OwMon_Geodude

Sinnoh_Text_OwMon_Geodude:
	.string "Geodude: Geooo!$"

Sinnoh_EventScript_OwMon_Girafarig::
	sn_owmon SPECIES_GIRAFARIG, Sinnoh_Text_OwMon_Girafarig

Sinnoh_Text_OwMon_Girafarig:
	.string "Girafarig: Giraaa!$"

Sinnoh_EventScript_OwMon_Gligar::
	sn_owmon SPECIES_GLIGAR, Sinnoh_Text_OwMon_Gligar

Sinnoh_Text_OwMon_Gligar:
	.string "Gligar: Gliii!$"

Sinnoh_EventScript_OwMon_Gloom::
	sn_owmon SPECIES_GLOOM, Sinnoh_Text_OwMon_Gloom

Sinnoh_Text_OwMon_Gloom:
	.string "Gloom: Glooo...$"

Sinnoh_EventScript_OwMon_Goldeen::
	sn_owmon SPECIES_GOLDEEN, Sinnoh_Text_OwMon_Goldeen

Sinnoh_Text_OwMon_Goldeen:
	.string "Goldeen: Goldeee!$"

Sinnoh_EventScript_OwMon_Golduck::
	sn_owmon SPECIES_GOLDUCK, Sinnoh_Text_OwMon_Golduck

Sinnoh_Text_OwMon_Golduck:
	.string "Golduck: Gollduck!$"

Sinnoh_EventScript_OwMon_Graveler::
	sn_owmon SPECIES_GRAVELER, Sinnoh_Text_OwMon_Graveler

Sinnoh_Text_OwMon_Graveler:
	.string "Graveler: Graaav!$"

Sinnoh_EventScript_OwMon_Gyarados::
	sn_owmon SPECIES_GYARADOS, Sinnoh_Text_OwMon_Gyarados

Sinnoh_Text_OwMon_Gyarados:
	.string "Gyarados: GYAAARRR!$"

Sinnoh_EventScript_OwMon_Hippowdon::
	sn_owmon SPECIES_HIPPOWDON, Sinnoh_Text_OwMon_Hippowdon

Sinnoh_Text_OwMon_Hippowdon:
	.string "Hippowdon: Hippooo!$"

Sinnoh_EventScript_OwMon_Hoothoot::
	sn_owmon SPECIES_HOOTHOOT, Sinnoh_Text_OwMon_Hoothoot

Sinnoh_Text_OwMon_Hoothoot:
	.string "Hoothoot: Hoot hoot!$"

Sinnoh_EventScript_OwMon_Horsea::
	sn_owmon SPECIES_HORSEA, Sinnoh_Text_OwMon_Horsea

Sinnoh_Text_OwMon_Horsea:
	.string "Horsea: Hor! Hor!$"

Sinnoh_EventScript_OwMon_Houndour::
	sn_owmon SPECIES_HOUNDOUR, Sinnoh_Text_OwMon_Houndour

Sinnoh_Text_OwMon_Houndour:
	.string "Houndour: Grrr... Hounnn!$"

Sinnoh_EventScript_OwMon_Illumise::
	sn_owmon SPECIES_ILLUMISE, Sinnoh_Text_OwMon_Illumise

Sinnoh_Text_OwMon_Illumise:
	.string "Illumise: Illuuu!$"

Sinnoh_EventScript_OwMon_Kadabra::
	sn_owmon SPECIES_KADABRA, Sinnoh_Text_OwMon_Kadabra

Sinnoh_Text_OwMon_Kadabra:
	.string "Kadabra: Kadaaa...$"

Sinnoh_EventScript_OwMon_Kirlia::
	sn_owmon SPECIES_KIRLIA, Sinnoh_Text_OwMon_Kirlia

Sinnoh_Text_OwMon_Kirlia:
	.string "Kirlia: Kirrr!$"

Sinnoh_EventScript_OwMon_Kricketot::
	sn_owmon SPECIES_KRICKETOT, Sinnoh_Text_OwMon_Kricketot

Sinnoh_Text_OwMon_Kricketot:
	.string "Kricketot: Krrricke!$"

Sinnoh_EventScript_OwMon_Lickitung::
	sn_owmon SPECIES_LICKITUNG, Sinnoh_Text_OwMon_Lickitung

Sinnoh_Text_OwMon_Lickitung:
	.string "Lickitung: Lickiii!$"

Sinnoh_EventScript_OwMon_Lumineon::
	sn_owmon SPECIES_LUMINEON, Sinnoh_Text_OwMon_Lumineon

Sinnoh_Text_OwMon_Lumineon:
	.string "Lumineon: Lumiii...$"

Sinnoh_EventScript_OwMon_Luvdisc::
	sn_owmon SPECIES_LUVDISC, Sinnoh_Text_OwMon_Luvdisc

Sinnoh_Text_OwMon_Luvdisc:
	.string "Luvdisc: Luvvv!$"

Sinnoh_EventScript_OwMon_Luxio::
	sn_owmon SPECIES_LUXIO, Sinnoh_Text_OwMon_Luxio

Sinnoh_Text_OwMon_Luxio:
	.string "Luxio: Luxiii!$"

Sinnoh_EventScript_OwMon_Machoke::
	sn_owmon SPECIES_MACHOKE, Sinnoh_Text_OwMon_Machoke

Sinnoh_Text_OwMon_Machoke:
	.string "Machoke: Chooo!$"

Sinnoh_EventScript_OwMon_Machop::
	sn_owmon SPECIES_MACHOP, Sinnoh_Text_OwMon_Machop

Sinnoh_Text_OwMon_Machop:
	.string "Machop: Chop chop!$"

Sinnoh_EventScript_OwMon_Magikarp::
	sn_owmon SPECIES_MAGIKARP, Sinnoh_Text_OwMon_Magikarp

Sinnoh_Text_OwMon_Magikarp:
	.string "Magikarp: Karp karp karp!$"

Sinnoh_EventScript_OwMon_Magmar::
	sn_owmon SPECIES_MAGMAR, Sinnoh_Text_OwMon_Magmar

Sinnoh_Text_OwMon_Magmar:
	.string "Magmar: Magmaaa!$"

Sinnoh_EventScript_OwMon_Magnemite::
	sn_owmon SPECIES_MAGNEMITE, Sinnoh_Text_OwMon_Magnemite

Sinnoh_Text_OwMon_Magnemite:
	.string "Magnemite: Bzzzt!$"

Sinnoh_EventScript_OwMon_Magneton::
	sn_owmon SPECIES_MAGNETON, Sinnoh_Text_OwMon_Magneton

Sinnoh_Text_OwMon_Magneton:
	.string "Magneton: Bzzz bzzzt!$"

Sinnoh_EventScript_OwMon_Mantyke::
	sn_owmon SPECIES_MANTYKE, Sinnoh_Text_OwMon_Mantyke

Sinnoh_Text_OwMon_Mantyke:
	.string "Mantyke: Mantyyy!$"

Sinnoh_EventScript_OwMon_Marill::
	sn_owmon SPECIES_MARILL, Sinnoh_Text_OwMon_Marill

Sinnoh_Text_OwMon_Marill:
	.string "Marill: Rill riiill!$"

Sinnoh_EventScript_OwMon_Masquerain::
	sn_owmon SPECIES_MASQUERAIN, Sinnoh_Text_OwMon_Masquerain

Sinnoh_Text_OwMon_Masquerain:
	.string "Masquerain: Raiii!$"

Sinnoh_EventScript_OwMon_Medicham::
	sn_owmon SPECIES_MEDICHAM, Sinnoh_Text_OwMon_Medicham

Sinnoh_Text_OwMon_Medicham:
	.string "Medicham: Chaaam...$"

Sinnoh_EventScript_OwMon_Meditite::
	sn_owmon SPECIES_MEDITITE, Sinnoh_Text_OwMon_Meditite

Sinnoh_Text_OwMon_Meditite:
	.string "Meditite: Mediii...$"

Sinnoh_EventScript_OwMon_MrMime::
	sn_owmon SPECIES_MR_MIME, Sinnoh_Text_OwMon_MrMime

Sinnoh_Text_OwMon_MrMime:
	.string "Mr. Mime: Mime mime!$"

Sinnoh_EventScript_OwMon_Nosepass::
	sn_owmon SPECIES_NOSEPASS, Sinnoh_Text_OwMon_Nosepass

Sinnoh_Text_OwMon_Nosepass:
	.string "Nosepass: ...Nose.$"

Sinnoh_EventScript_OwMon_Numel::
	sn_owmon SPECIES_NUMEL, Sinnoh_Text_OwMon_Numel

Sinnoh_Text_OwMon_Numel:
	.string "Numel: Numeee?$"

Sinnoh_EventScript_OwMon_Octillery::
	sn_owmon SPECIES_OCTILLERY, Sinnoh_Text_OwMon_Octillery

Sinnoh_Text_OwMon_Octillery:
	.string "Octillery: Tillll!$"

Sinnoh_EventScript_OwMon_Pachirisu::
	sn_owmon SPECIES_PACHIRISU, Sinnoh_Text_OwMon_Pachirisu

Sinnoh_Text_OwMon_Pachirisu:
	.string "Pachirisu: Pachiii!$"

Sinnoh_EventScript_OwMon_Pelipper::
	sn_owmon SPECIES_PELIPPER, Sinnoh_Text_OwMon_Pelipper

Sinnoh_Text_OwMon_Pelipper:
	.string "Pelipper: Pelippp!$"

Sinnoh_EventScript_OwMon_Pichu::
	sn_owmon SPECIES_PICHU, Sinnoh_Text_OwMon_Pichu

Sinnoh_Text_OwMon_Pichu:
	.string "Pichu: Pichuuu!$"

Sinnoh_EventScript_OwMon_Pidgey::
	sn_owmon SPECIES_PIDGEY, Sinnoh_Text_OwMon_Pidgey

Sinnoh_Text_OwMon_Pidgey:
	.string "Pidgey: Pidgeee!$"

Sinnoh_EventScript_OwMon_Pikachu::
	sn_owmon SPECIES_PIKACHU, Sinnoh_Text_OwMon_Pikachu

Sinnoh_Text_OwMon_Pikachu:
	.string "Pikachu: Pikaaa!$"

Sinnoh_EventScript_OwMon_Poliwag::
	sn_owmon SPECIES_POLIWAG, Sinnoh_Text_OwMon_Poliwag

Sinnoh_Text_OwMon_Poliwag:
	.string "Poliwag: Poli poli!$"

Sinnoh_EventScript_OwMon_Poliwhirl::
	sn_owmon SPECIES_POLIWHIRL, Sinnoh_Text_OwMon_Poliwhirl

Sinnoh_Text_OwMon_Poliwhirl:
	.string "Poliwhirl: Whirl whirl!$"

Sinnoh_EventScript_OwMon_Ponyta::
	sn_owmon SPECIES_PONYTA, Sinnoh_Text_OwMon_Ponyta

Sinnoh_Text_OwMon_Ponyta:
	.string "Ponyta: Hiiin!$"

Sinnoh_EventScript_OwMon_Psyduck::
	sn_owmon SPECIES_PSYDUCK, Sinnoh_Text_OwMon_Psyduck

Sinnoh_Text_OwMon_Psyduck:
	.string "Psyduck: Psy? Psyyy?$"

Sinnoh_EventScript_OwMon_Quagsire::
	sn_owmon SPECIES_QUAGSIRE, Sinnoh_Text_OwMon_Quagsire

Sinnoh_Text_OwMon_Quagsire:
	.string "Quagsire: Quaaag?$"

Sinnoh_EventScript_OwMon_Qwilfish::
	sn_owmon SPECIES_QWILFISH, Sinnoh_Text_OwMon_Qwilfish

Sinnoh_Text_OwMon_Qwilfish:
	.string "Qwilfish: Qwiii!$"

Sinnoh_EventScript_OwMon_Ralts::
	sn_owmon SPECIES_RALTS, Sinnoh_Text_OwMon_Ralts

Sinnoh_Text_OwMon_Ralts:
	.string "Ralts: Raaal...$"

Sinnoh_EventScript_OwMon_Raticate::
	sn_owmon SPECIES_RATICATE, Sinnoh_Text_OwMon_Raticate

Sinnoh_Text_OwMon_Raticate:
	.string "Raticate: Raaati!$"

Sinnoh_EventScript_OwMon_Rattata::
	sn_owmon SPECIES_RATTATA, Sinnoh_Text_OwMon_Rattata

Sinnoh_Text_OwMon_Rattata:
	.string "Rattata: Rattt!$"

Sinnoh_EventScript_OwMon_Relicanth::
	sn_owmon SPECIES_RELICANTH, Sinnoh_Text_OwMon_Relicanth

Sinnoh_Text_OwMon_Relicanth:
	.string "Relicanth: ...Relic...$"

Sinnoh_EventScript_OwMon_Remoraid::
	sn_owmon SPECIES_REMORAID, Sinnoh_Text_OwMon_Remoraid

Sinnoh_Text_OwMon_Remoraid:
	.string "Remoraid: Remooo!$"

Sinnoh_EventScript_OwMon_Rhydon::
	sn_owmon SPECIES_RHYDON, Sinnoh_Text_OwMon_Rhydon

Sinnoh_Text_OwMon_Rhydon:
	.string "Rhydon: Rhyyydon!$"

Sinnoh_EventScript_OwMon_Rhyhorn::
	sn_owmon SPECIES_RHYHORN, Sinnoh_Text_OwMon_Rhyhorn

Sinnoh_Text_OwMon_Rhyhorn:
	.string "Rhyhorn: Rhyyy!$"

Sinnoh_EventScript_OwMon_Roselia::
	sn_owmon SPECIES_ROSELIA, Sinnoh_Text_OwMon_Roselia

Sinnoh_Text_OwMon_Roselia:
	.string "Roselia: Rozeee!$"

Sinnoh_EventScript_OwMon_Scyther::
	sn_owmon SPECIES_SCYTHER, Sinnoh_Text_OwMon_Scyther

Sinnoh_Text_OwMon_Scyther:
	.string "Scyther: Scyyy!$"

Sinnoh_EventScript_OwMon_Seadra::
	sn_owmon SPECIES_SEADRA, Sinnoh_Text_OwMon_Seadra

Sinnoh_Text_OwMon_Seadra:
	.string "Seadra: Seadrrra!$"

Sinnoh_EventScript_OwMon_Seaking::
	sn_owmon SPECIES_SEAKING, Sinnoh_Text_OwMon_Seaking

Sinnoh_Text_OwMon_Seaking:
	.string "Seaking: Seakiiing!$"

Sinnoh_EventScript_OwMon_Sealeo::
	sn_owmon SPECIES_SEALEO, Sinnoh_Text_OwMon_Sealeo

Sinnoh_Text_OwMon_Sealeo:
	.string "Sealeo: Aurk! Aurk!$"

Sinnoh_EventScript_OwMon_Shellder::
	sn_owmon SPECIES_SHELLDER, Sinnoh_Text_OwMon_Shellder

Sinnoh_Text_OwMon_Shellder:
	.string "Shellder: Shell shell!$"

Sinnoh_EventScript_OwMon_Shellos::
	sn_owmon SPECIES_SHELLOS, Sinnoh_Text_OwMon_Shellos

Sinnoh_Text_OwMon_Shellos:
	.string "Shellos: Shellooo!$"

Sinnoh_EventScript_OwMon_Shinx::
	sn_owmon SPECIES_SHINX, Sinnoh_Text_OwMon_Shinx

Sinnoh_Text_OwMon_Shinx:
	.string "Shinx: Shiiinx!$"

Sinnoh_EventScript_OwMon_Silcoon::
	sn_owmon SPECIES_SILCOON, Sinnoh_Text_OwMon_Silcoon

Sinnoh_Text_OwMon_Silcoon:
	.string "Silcoon: .........$"

Sinnoh_EventScript_OwMon_Skarmory::
	sn_owmon SPECIES_SKARMORY, Sinnoh_Text_OwMon_Skarmory

Sinnoh_Text_OwMon_Skarmory:
	.string "Skarmory: Skaaar!$"

Sinnoh_EventScript_OwMon_Sneasel::
	sn_owmon SPECIES_SNEASEL, Sinnoh_Text_OwMon_Sneasel

Sinnoh_Text_OwMon_Sneasel:
	.string "Sneasel: Sneee!$"

Sinnoh_EventScript_OwMon_Snorunt::
	sn_owmon SPECIES_SNORUNT, Sinnoh_Text_OwMon_Snorunt

Sinnoh_Text_OwMon_Snorunt:
	.string "Snorunt: Snorrr!$"

Sinnoh_EventScript_OwMon_Snover::
	sn_owmon SPECIES_SNOVER, Sinnoh_Text_OwMon_Snover

Sinnoh_Text_OwMon_Snover:
	.string "Snover: Snooov!$"

Sinnoh_EventScript_OwMon_Spearow::
	sn_owmon SPECIES_SPEAROW, Sinnoh_Text_OwMon_Spearow

Sinnoh_Text_OwMon_Spearow:
	.string "Spearow: Speaaar!$"

Sinnoh_EventScript_OwMon_Staravia::
	sn_owmon SPECIES_STARAVIA, Sinnoh_Text_OwMon_Staravia

Sinnoh_Text_OwMon_Staravia:
	.string "Staravia: Staraaav!$"

Sinnoh_EventScript_OwMon_Starly::
	sn_owmon SPECIES_STARLY, Sinnoh_Text_OwMon_Starly

Sinnoh_Text_OwMon_Starly:
	.string "Starly: Starrr!$"

Sinnoh_EventScript_OwMon_Staryu::
	sn_owmon SPECIES_STARYU, Sinnoh_Text_OwMon_Staryu

Sinnoh_Text_OwMon_Staryu:
	.string "Staryu: Hyaaah!$"

Sinnoh_EventScript_OwMon_Sudowoodo::
	sn_owmon SPECIES_SUDOWOODO, Sinnoh_Text_OwMon_Sudowoodo

Sinnoh_Text_OwMon_Sudowoodo:
	.string "Sudowoodo: ...Sudo. Woodo.$"

Sinnoh_EventScript_OwMon_Surskit::
	sn_owmon SPECIES_SURSKIT, Sinnoh_Text_OwMon_Surskit

Sinnoh_Text_OwMon_Surskit:
	.string "Surskit: Skit skit!$"

Sinnoh_EventScript_OwMon_Swablu::
	sn_owmon SPECIES_SWABLU, Sinnoh_Text_OwMon_Swablu

Sinnoh_Text_OwMon_Swablu:
	.string "Swablu: Swaaab!$"

Sinnoh_EventScript_OwMon_Swinub::
	sn_owmon SPECIES_SWINUB, Sinnoh_Text_OwMon_Swinub

Sinnoh_Text_OwMon_Swinub:
	.string "Swinub: Swiii?$"

Sinnoh_EventScript_OwMon_Tangela::
	sn_owmon SPECIES_TANGELA, Sinnoh_Text_OwMon_Tangela

Sinnoh_Text_OwMon_Tangela:
	.string "Tangela: Tangaaa!$"

Sinnoh_EventScript_OwMon_Tentacool::
	sn_owmon SPECIES_TENTACOOL, Sinnoh_Text_OwMon_Tentacool

Sinnoh_Text_OwMon_Tentacool:
	.string "Tentacool: Tentaaa...$"

Sinnoh_EventScript_OwMon_Tentacruel::
	sn_owmon SPECIES_TENTACRUEL, Sinnoh_Text_OwMon_Tentacruel

Sinnoh_Text_OwMon_Tentacruel:
	.string "Tentacruel: Cruuuel!$"

Sinnoh_EventScript_OwMon_Tropius::
	sn_owmon SPECIES_TROPIUS, Sinnoh_Text_OwMon_Tropius

Sinnoh_Text_OwMon_Tropius:
	.string "Tropius: Trooo!$"

Sinnoh_EventScript_OwMon_Volbeat::
	sn_owmon SPECIES_VOLBEAT, Sinnoh_Text_OwMon_Volbeat

Sinnoh_Text_OwMon_Volbeat:
	.string "Volbeat: Volll!$"

Sinnoh_EventScript_OwMon_Wailmer::
	sn_owmon SPECIES_WAILMER, Sinnoh_Text_OwMon_Wailmer

Sinnoh_Text_OwMon_Wailmer:
	.string "Wailmer: Waaail!$"

Sinnoh_EventScript_OwMon_Wailord::
	sn_owmon SPECIES_WAILORD, Sinnoh_Text_OwMon_Wailord

Sinnoh_Text_OwMon_Wailord:
	.string "Wailord: Woooooo...$"

Sinnoh_EventScript_OwMon_Weepinbell::
	sn_owmon SPECIES_WEEPINBELL, Sinnoh_Text_OwMon_Weepinbell

Sinnoh_Text_OwMon_Weepinbell:
	.string "Weepinbell: Weepiii!$"

Sinnoh_EventScript_OwMon_Weezing::
	sn_owmon SPECIES_WEEZING, Sinnoh_Text_OwMon_Weezing

Sinnoh_Text_OwMon_Weezing:
	.string "Weezing: Weeezi...$"

Sinnoh_EventScript_OwMon_Whiscash::
	sn_owmon SPECIES_WHISCASH, Sinnoh_Text_OwMon_Whiscash

Sinnoh_Text_OwMon_Whiscash:
	.string "Whiscash: Whiiis!$"

Sinnoh_EventScript_OwMon_Wingull::
	sn_owmon SPECIES_WINGULL, Sinnoh_Text_OwMon_Wingull

Sinnoh_Text_OwMon_Wingull:
	.string "Wingull: Gulll!$"

Sinnoh_EventScript_OwMon_Skorupi::
	sn_owmon SPECIES_SKORUPI, Sinnoh_Text_OwMon_Skorupi

Sinnoh_Text_OwMon_Skorupi:
	.string "Skorupi: Skooor!$"

Sinnoh_EventScript_OwMon_Wooper::
	sn_owmon SPECIES_WOOPER, Sinnoh_Text_OwMon_Wooper

Sinnoh_Text_OwMon_Wooper:
	.string "Wooper: Woopaaa!$"

Sinnoh_EventScript_OwMon_Wurmple::
	sn_owmon SPECIES_WURMPLE, Sinnoh_Text_OwMon_Wurmple

Sinnoh_Text_OwMon_Wurmple:
	.string "Wurmple: Wuuurm!$"

Sinnoh_EventScript_OwMon_Yanma::
	sn_owmon SPECIES_YANMA, Sinnoh_Text_OwMon_Yanma

Sinnoh_Text_OwMon_Yanma:
	.string "Yanma: Yan yan yan!$"

Sinnoh_EventScript_OwMon_Zubat::
	sn_owmon SPECIES_ZUBAT, Sinnoh_Text_OwMon_Zubat

Sinnoh_Text_OwMon_Zubat:
	.string "Zubat: Zuzuzu!$"

Sinnoh_EventScript_OwMon_Bagon::
	sn_owmon SPECIES_BAGON, Sinnoh_Text_OwMon_Bagon

Sinnoh_Text_OwMon_Bagon:
	.string "Bagon: Baaa-gon!$"

Sinnoh_EventScript_OwMon_Cherubi::
	sn_owmon SPECIES_CHERUBI, Sinnoh_Text_OwMon_Cherubi

Sinnoh_Text_OwMon_Cherubi:
	.string "Cherubi: Cheru-cheru!$"

Sinnoh_EventScript_OwMon_Feebas::
	sn_owmon SPECIES_FEEBAS, Sinnoh_Text_OwMon_Feebas

Sinnoh_Text_OwMon_Feebas:
	.string "Feebas: Fee... bas...$"

Sinnoh_EventScript_OwMon_Glameow::
	sn_owmon SPECIES_GLAMEOW, Sinnoh_Text_OwMon_Glameow

Sinnoh_Text_OwMon_Glameow:
	.string "Glameow: Mrreow...$"

Sinnoh_EventScript_OwMon_Misdreavus::
	sn_owmon SPECIES_MISDREAVUS, Sinnoh_Text_OwMon_Misdreavus

Sinnoh_Text_OwMon_Misdreavus:
	.string "Misdreavus: Dreaaav...$"

Sinnoh_EventScript_OwMon_Murkrow::
	sn_owmon SPECIES_MURKROW, Sinnoh_Text_OwMon_Murkrow

Sinnoh_Text_OwMon_Murkrow:
	.string "Murkrow: Kraaaw!$"

Sinnoh_EventScript_OwMon_Purugly::
	sn_owmon SPECIES_PURUGLY, Sinnoh_Text_OwMon_Purugly

Sinnoh_Text_OwMon_Purugly:
	.string "Purugly: Grrreow!$"

Sinnoh_EventScript_OwMon_Stunky::
	sn_owmon SPECIES_STUNKY, Sinnoh_Text_OwMon_Stunky

Sinnoh_Text_OwMon_Stunky:
	.string "Stunky: Stuuunk!$"

Sinnoh_EventScript_OwMon_Azumarill::
	sn_owmon SPECIES_AZUMARILL, Sinnoh_Text_OwMon_Azumarill

Sinnoh_Text_OwMon_Azumarill:
	.string "Azumarill: Maaarill!$"

Sinnoh_EventScript_OwMon_Bronzong::
	sn_owmon SPECIES_BRONZONG, Sinnoh_Text_OwMon_Bronzong

Sinnoh_Text_OwMon_Bronzong:
	.string "Bronzong: Bong... bong...$"

Sinnoh_EventScript_OwMon_Chimecho::
	sn_owmon SPECIES_CHIMECHO, Sinnoh_Text_OwMon_Chimecho

Sinnoh_Text_OwMon_Chimecho:
	.string "Chimecho: Chiiii-mecho...$"

Sinnoh_EventScript_OwMon_Dewgong::
	sn_owmon SPECIES_DEWGONG, Sinnoh_Text_OwMon_Dewgong

Sinnoh_Text_OwMon_Dewgong:
	.string "Dewgong: Dew, dewgong!$"

Sinnoh_EventScript_OwMon_Duskull::
	sn_owmon SPECIES_DUSKULL, Sinnoh_Text_OwMon_Duskull

Sinnoh_Text_OwMon_Duskull:
	.string "Duskull: Skuuull...$"

Sinnoh_EventScript_OwMon_Gible::
	sn_owmon SPECIES_GIBLE, Sinnoh_Text_OwMon_Gible

Sinnoh_Text_OwMon_Gible:
	.string "Gible: Gible! Gib!$"

Sinnoh_EventScript_OwMon_Golbat::
	sn_owmon SPECIES_GOLBAT, Sinnoh_Text_OwMon_Golbat

Sinnoh_Text_OwMon_Golbat:
	.string "Golbat: Gol-bat!$"

Sinnoh_EventScript_OwMon_Haunter::
	sn_owmon SPECIES_HAUNTER, Sinnoh_Text_OwMon_Haunter

Sinnoh_Text_OwMon_Haunter:
	.string "Haunter: Hauuunt... hehehe!$"

Sinnoh_EventScript_OwMon_Hippopotas::
	sn_owmon SPECIES_HIPPOPOTAS, Sinnoh_Text_OwMon_Hippopotas

Sinnoh_Text_OwMon_Hippopotas:
	.string "Hippopotas: Hippo! Potas!$"

Sinnoh_EventScript_OwMon_Jynx::
	sn_owmon SPECIES_JYNX, Sinnoh_Text_OwMon_Jynx

Sinnoh_Text_OwMon_Jynx:
	.string "Jynx: Jyyynx!$"

Sinnoh_EventScript_OwMon_Magcargo::
	sn_owmon SPECIES_MAGCARGO, Sinnoh_Text_OwMon_Magcargo

Sinnoh_Text_OwMon_Magcargo:
	.string "Magcargo: Maaag... cargo...$"

Sinnoh_EventScript_OwMon_Onix::
	sn_owmon SPECIES_ONIX, Sinnoh_Text_OwMon_Onix

Sinnoh_Text_OwMon_Onix:
	.string "Onix: Oniiix!$"

Sinnoh_EventScript_OwMon_Smoochum::
	sn_owmon SPECIES_SMOOCHUM, Sinnoh_Text_OwMon_Smoochum

Sinnoh_Text_OwMon_Smoochum:
	.string "Smoochum: Smooo-chum!$"

Sinnoh_EventScript_OwMon_Steelix::
	sn_owmon SPECIES_STEELIX, Sinnoh_Text_OwMon_Steelix

Sinnoh_Text_OwMon_Steelix:
	.string "Steelix: Steeeeel!$"

Sinnoh_EventScript_OwMon_Unown::
	sn_owmon SPECIES_UNOWN, Sinnoh_Text_OwMon_Unown

Sinnoh_Text_OwMon_Unown:
	.string "Unown: ...?!$"
