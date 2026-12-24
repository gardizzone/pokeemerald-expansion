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
- Battle Frontier with the five Platinum facilities, and an easy place for EV training (EV lowering
  berries, Pokémon to fight that give 3 EVs for each stat).
- Difficulty check of the whole game, with a small power up of the trainers where needed.

- Operational plan for the Pokédex and the events: written, linked in the project thread.
  Wait for Giorgio's review before building it.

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
