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
- [ ] Rowan's lab: Blue
- [ ] Oreburgh Mine: two Rocket grunts
- [ ] Route 205 bridge: two grunts
- [ ] Valley Windworks: Proton, then Lance
- [ ] Eterna Galactic Building: Ariana
- [ ] Hearthome: Blue, Barry, player
- [ ] Lost Tower: Proton
- [ ] Veilstone: Petrel as Lance, Game Corner
- [ ] Great Marsh: poaching grunts
- [ ] Iron Island: Red, unnamed
- [ ] Lakes: Lance, Blue, Barry
- [ ] Route 217: Ariana
- [ ] Galactic HQ: Archer
- [ ] Spear Pillar: Archer, Lance, Barry
- [ ] Distortion World: Cyrus, Giratina, Giovanni
- [ ] Sunyshore lighthouse: Lance battle
- [ ] Victory Road exit: Blue battle, Barry
- [ ] League and Hall of Fame test
- [ ] Post-game: Stark Mountain, Giovanni, rematches, Red on Mt. Coronet
- [ ] Final ROM

## After the story, still part of the base ROM
- [ ] Heart & Soul look for the remaining gyms, buildings and caves

## Next phase (Giorgio's list, not to be built before the base ROM is delivered)
- Complete Pokédex: areas of Sinnoh for every species missing from Platinum, with their sprites on the
  routes and in the caves; places to get the event tickets; ways to unlock the other legendary Pokémon.
- Battle Frontier with the five Platinum facilities, and an easy place for EV training (EV lowering
  berries, Pokémon to fight that give 3 EVs for each stat).
- Difficulty check of the whole game, with a small power up of the trainers where needed.

- First deliver the operational plan for the Pokédex and the events as a document, and wait for Giorgio.

## Choices taken without asking (easy to change)
