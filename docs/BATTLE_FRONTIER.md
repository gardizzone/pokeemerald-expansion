# Sinnoh Battle Frontier

Reached from the Fight Area gate. Everything is played at Lv. 50 with third generation mechanics.

| Place | Rules | Frontier Brain (wins) |
| --- | --- | --- |
| Battle Tower | Single and Double battles, seven per round | Palmer (21, 49) |
| Battle Factory | Rental Pokémon, one swap after each win | Thorton (21, 49) |
| Battle Castle | HP, PP and status carry over; Castle Points buy help | Darach (21, 49) |
| Battle Hall | One Pokémon, the opponent's type is picked on a board | Argenta (50, 170) |
| Battle Arcade | A game board changes the conditions of each battle | Dahlia (21, 49) |

- **Training Dojo**: six trainers who can be fought again at once. Each has six Lv. 10 Pokémon worth 3 EVs
  in one stat (18 EVs a battle). A shop sells the EV lowering Berries, another the vitamins and the
  Macho Brace; a judge reads the EVs of a Pokémon and can reset them; a nurse heals the party.
- **Exchange Service Corner**: Platinum prizes and prices in Battle Points.
- The Tower has no Multi or Link Battles.

- **Grounds**: 81x90 map after the Platinum one, with canals, four stalls that sell drinks, sweets, Balls and
  battle items, practice fields, statues, 38 people and 17 Pokémon. No screen has more than 9 of them at once
  (the limit is 16 with the player and the follower).

## Code
- `data/tilesets/primary|secondary/sinnoh_frontier_outside`: both tilesets belong to the grounds only. The water
  and flower tiles must stay where they are in `gTileset_General`, because their animations are shared.
- `src/sinnoh_frontier.c`: Castle, Hall and Arcade rules, boards, prizes, EV judge.
- `data/scripts/sinnoh_frontier.inc`: scripts shared by the lobbies and rooms of those three facilities.
- `src/frontier_util.c`, `src/battle_tower.c`, `src/battle_factory.c`: Tower and Factory, shared streaks and brains.
- Maps: `BattleFrontier_BattleTower*`, `BattleFrontier_BattleFactory*`, `SinnohFrontier_*`.
