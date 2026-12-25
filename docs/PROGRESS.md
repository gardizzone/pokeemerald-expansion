# Progress of the Platinum + Kanto story project

Short state file, so the work can resume on a fresh machine. Update it with every push.

## How to resume
1. Branch `claude/project-thread-i9fq93`; pull requests go to `master`, merge commits, merged once the
   build passes and the `test` check shows no failures beyond the 384 that `master` already has.
2. Emulator tools: `/mnt/project-files/strumenti/tools.tgz` (unpack `s/` into `/tmp/s`, `w/` into `/tmp/w`).
   `rebase.sh` after each build, `story.py a b c ...` replays the story, `mapv.py MAP` prints a map.
3. Sprite sources: the `pokemonhns` fork (Heart & Soul).

## Rules
English text, first 493 Pokémon only, third generation mechanics. Cyrus stays the main antagonist,
Cynthia the Champion, and no Kanto character solves a problem for the player.
New trainers use ids from 855 in `include/constants/opponents.h`; new flags go in the Sinnoh block.

## Done
- Restyled graphics, visible Pokémon, place signs, people sprites, 28 interiors.
- Base story played from the lab to the League door, with event fixes (PR 7).
- Kanto map sprites, battle pictures and Team Rocket trainer classes.

## Scenes
- [x] Rowan's lab: Blue
- [x] Oreburgh Mine: two Rocket grunts
- [x] Route 205 bridge: two grunts
- [x] Valley Windworks: Proton, then Lance
- [x] Eterna Galactic Building: Ariana
- [x] Hearthome: Blue, Barry, player
- [x] Lost Tower: Proton
- [x] Veilstone: Petrel as Lance, Game Corner
- [x] Great Marsh: poaching grunts
- [x] Iron Island: Red, unnamed
- [x] Lakes: Lance, Blue, Barry
- [x] Route 217: Ariana
- [x] Galactic HQ: Archer
- [x] Spear Pillar: Archer, Lance, Barry
- [x] Distortion World: Cyrus, Giratina, Giovanni
- [x] Sunyshore lighthouse: Lance battle
- [x] Victory Road exit: Blue battle, Barry
- [x] League and Hall of Fame test
- [x] Post-game: Stark Mountain, Giovanni, rematches, Red on Mt. Coronet
- [x] Base ROM v0.7

## After the story, still part of the base ROM
- [x] Heart & Soul caves (`cvb.py` builds the tilesets, `cvr.py` assigns them)
- [x] Pokémon League rooms; gyms and gates already shared the Heart & Soul art
- [ ] Optional: Lost Tower, Galactic HQ, Old Chateau, lighthouse and Hall of Fame still have Emerald art

## Next phase (Giorgio's list, not to be built before the base ROM is delivered)
- Complete Pokédex: areas of Sinnoh for every species missing from Platinum, with their sprites on the
  routes and in the caves; places to get the event tickets; ways to unlock the other legendary Pokémon.
- Done, see BATTLE_FRONTIER.md: Battle Frontier with the five Platinum facilities, and an easy place for EV training (EV lowering
  berries, Pokémon to fight that give 3 EVs for each stat).
- Difficulty check of the whole game, with a small power up of the trainers where needed.

- Operational plan for the Pokédex and the events: reviewed and approved. The Battle Frontier and the
  difficulty check come after it.

## Pokédex and events (approved plan)
- [x] Phase 1: 18 common species on the routes, Professor Oak's scene and the National Pokédex, other
  regions' species at 40% of the encounters after it, starter gifts, evolution items, Cynthia's sprites (v0.8)
- [x] Phase 2: wild species visible in 64 caves and ruins too; with the National Pokédex, half of the visible
  Pokémon of every map become species of other regions, different at each visit (`SinnohPlaceForeignOwMons`)
- [x] Phase 3: birds from Blue, beasts at the Lost Tower, Regirock (Route 228) and Regice (Mt. Coronet), orbs in the
  Solaceon Ruins for Groudon, Kyogre and Rayquaza, Mewtwo in a hidden lab under Route 228 (card from Red).
  Defeated ones come back after a League victory (`SinnohReviveLegendaries`)
- [x] Phase 4 (`data/scripts/sinnoh_events.inc`): Eldritch sails from Canalave to the ticket islands. Eon Ticket from Lance
  (Latias, Latios), Mystic Ticket in the Canalave library after the three beasts (Lugia, Ho-Oh), Aurora Ticket from the
  meteorite keeper in Veilstone (Deoxys), Old Sea Map in the last room of Stark Mountain (Mew). GS Ball from Lance after
  the two dragons, used at the moss rock of Eterna Forest (Celebi). Meteorite in Veilstone after Deoxys (Jirachi). Egg
  from Eldritch after his son woke up (Manaphy; Phione by breeding)
- [x] Phase 5: Azure Flute from Cynthia in Celestic Town after Dialga, Palkia and Giratina, played at Spear Pillar
  (Arceus). With 493 species caught, Rowan calls Oak and Red: Shiny Charm and battle with Oak, who then stays in the lab
- [x] Every species has a source. A species counts as caught through the Pokédex flag, not through the party

## Difficulty check
Estimated from the experience of all the Trainers met before each boss: a team of five stays from 0 to 5 levels below
the strongest Pokémon of the next leader, so the levels were left alone. Barry, the commanders and Cyrus now use the
smart AI, leaders and rivals hold items from the fourth badge on, and the rematch teams have full movesets.

Rules: only Bagon is wild (Shelgon and Salamence evolve). Blue, Lance and Rowan give one starter each
(Kanto, Johto, Hoenn), the others are rare in the Trophy Garden, one region a day. Oak's scene needs only
the League: it does not count the seen species, because the count asked by the base could not be reached.

## Choices taken without asking (easy to change)
- Veilstone warehouse: Lance fights the second grunt outside the battle screen. Petrel is battled in the
  Game Corner, disguised as Looker.
- Proton at the Windworks and Archer in the Galactic HQ and at Spear Pillar have no battle.
- Blue raised a new team from zero in Sinnoh.
- Distortion World: a new map with three lake spirits that raise the way to Cyrus. Giratina is fought in
  its Origin Forme there and takes its usual form when it leaves with the player.
- Lance's first battle is optional. He gives a Dragon Fang; Red gives a Light Ball.
- Giovanni walks away free after disbanding Team Rocket; Lance arrests Archer and Ariana.
- Lance (lighthouse) and Blue (Fight Area) can be battled again once a day after Stark Mountain. Red comes
  back to Spear Pillar each time the title is defended.
- Back pictures of Blue and Lance are recoloured from Steven's: Heart & Soul has none for them.

## Requests for version 0.9
- [x] Diamond, Pearl and Platinum music everywhere, with day and night versions. Kanto characters, Team Rocket and
  the legendaries of other regions keep the themes of their own games
- [x] Trade evolutions: use the item on the Pokémon (`I_USE_EVO_HELD_ITEMS_FROM_BAG`), Linking Cord for those without
  one, sold with the stones on 2F of the Veilstone Department Store after the fifth badge (see version 1.1).
  Lickitung, Tangela, Yanma, Piloswine and Aipom learn the move they need to evolve
- [x] HMs from the bag (`src/field_move.c`): machine in the bag, badge, party Pokémon able to learn it. Fly, Flash and
  Defog are in the party menu, the others work by facing the obstacle. HMs can be forgotten. HM08 is Rock Climb
- [x] The first Pokémon follows the player (`UpdateFollowingPokemon`). It gives its place back on crowded maps and does
  not enter the Battle Frontier buildings
- [x] Affection, critical captures, running from Trainers and thunderstorm terrain are off (not third generation)
- [x] Battle Frontier: merged from its own thread, with the Platinum music

## Requests for version 1.1
- [x] Items on the ground compared with Platinum's (pokeplatinum data): 28 hidden items and 12 item balls added, 27 TMs that
  the base had placed twice removed, 21 items that nobody could reach moved to the nearest free spot. The three lakes
  share one TM each between their normal and drained maps, as in Platinum
- [x] Veilstone Department Store: Linking Cord and stones only. Every other evolution item is found on the way, with at
  least one copy for each species that needs it (King's Rock and Metal Coat 2, Prism Scale 2)
- [x] Rock Climb works outside battle (`OW_ROCK_CLIMB_FIELD_MOVE`), with 24 walls placed where Platinum has them
- [x] The League has three sets of teams: 49-62, 65-78 after Stark Mountain, 81-92 after the Mewtwo story
  (`FLAG_SN_MEWTWO_STORY_DONE`). Oak has level 89-92
- [x] EVs for leaders, rivals, commanders, Kanto characters and the League: 80 in all at level 32, 380 at level 62, the full 510
  from level 65. None for ordinary Trainers
- [x] Claude lives with the game director at Valor Lakefront, who gives the diploma. Battle with the complete Pokédex, 92-95
- [x] After the credits the player wakes up in Twinleaf Town. Before, the game used Emerald's house in Littleroot Town;
  a save made there is brought back
- [x] The new Battle Frontier grounds come from their own thread. A save made on the old grounds restarts at the entrance
- [x] The game is called Pokémon Soul Platinum: title screen, internal ROM title, Claude. The game code stays BPEE, so emulators keep the save type and the clock
- [x] Fly: the map only accepted the towns of Hoenn. `sFlyLocations` (`src/region_map.c`) now has the 17 towns of Sinnoh and
  the League; old saves get the towns from the badges, Survival Area and Resort Area need a new visit
- [x] No map of the game leads to Hoenn any more. The Pokémon Center of the Battle Frontier sent the player to Emerald's
  Battle Frontier after a defeat; saves stopped there are brought back
