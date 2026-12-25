#ifndef GUARD_CONSTANTS_SINNOH_FRONTIER_H
#define GUARD_CONSTANTS_SINNOH_FRONTIER_H

#define SINNOH_FRONTIER_FACILITIES  3 // Castle, Hall and Arcade
#define SINNOH_FRONTIER_MODES       2 // Singles and doubles

#define CASTLE_MAX_POINTS           9999
#define CASTLE_ROUND_POINTS         10 // Given at the start of each round
#define CASTLE_PASS_ROUND           3  // Passing is allowed from the 4th round
#define CASTLE_PASS_COST            50

// Services of the Battle Castle that can be ranked up
#define CASTLE_RANK_HEAL            0
#define CASTLE_RANK_RENTAL          1
#define CASTLE_RANK_CHECK           2
#define CASTLE_RANK_COUNT           3
#define CASTLE_MAX_RANK             2

// Menus of the Battle Castle, see SinnohFrontier_PushCastleMenu
#define CASTLE_MENU_MAIN            0
#define CASTLE_MENU_SELF            1
#define CASTLE_MENU_OPPONENT        2
#define CASTLE_MENU_BERRIES         3
#define CASTLE_MENU_ITEMS           4

#define CASTLE_CHOICE_BATTLE        0
#define CASTLE_CHOICE_SELF          1
#define CASTLE_CHOICE_OPPONENT      2
#define CASTLE_CHOICE_PASS          3
#define CASTLE_CHOICE_REST          4
#define CASTLE_CHOICE_RETIRE        5

#define CASTLE_CHOICE_HEAL_HP       10
#define CASTLE_CHOICE_HEAL_PP       11
#define CASTLE_CHOICE_HEAL_ALL      12
#define CASTLE_CHOICE_BERRIES       13
#define CASTLE_CHOICE_ITEMS         14
#define CASTLE_CHOICE_RANK_HEAL     15
#define CASTLE_CHOICE_RANK_RENTAL   16

#define CASTLE_CHOICE_IDENTITY      20
#define CASTLE_CHOICE_LEVEL_UP      21
#define CASTLE_CHOICE_LEVEL_DOWN    22
#define CASTLE_CHOICE_STATS         23
#define CASTLE_CHOICE_MOVES         24
#define CASTLE_CHOICE_RANK_CHECK    25

// Results of buying something in the Battle Castle
#define CASTLE_BUY_OK               0
#define CASTLE_BUY_NOT_ENOUGH       1
#define CASTLE_BUY_NO_EFFECT        2
#define CASTLE_BUY_NEED_IDENTITY    3

#define HALL_MAX_RANK               10
#define HALL_MIN_LEVEL              30

// Effects of the Battle Arcade game board, in the order used by Pokémon Platinum
#define ARCADE_EFFECT_FOE_LOWER_HP  0
#define ARCADE_EFFECT_FOE_POISON    1
#define ARCADE_EFFECT_FOE_PARALYZE  2
#define ARCADE_EFFECT_FOE_BURN      3
#define ARCADE_EFFECT_FOE_SLEEP     4
#define ARCADE_EFFECT_FOE_FREEZE    5
#define ARCADE_EFFECT_FOE_BERRY     6
#define ARCADE_EFFECT_FOE_ITEM      7
#define ARCADE_EFFECT_FOE_LEVEL_UP  8
#define ARCADE_EFFECT_ALLY_LOWER_HP 9
#define ARCADE_EFFECT_ALLY_POISON   10
#define ARCADE_EFFECT_ALLY_PARALYZE 11
#define ARCADE_EFFECT_ALLY_BURN     12
#define ARCADE_EFFECT_ALLY_SLEEP    13
#define ARCADE_EFFECT_ALLY_FREEZE   14
#define ARCADE_EFFECT_ALLY_BERRY    15
#define ARCADE_EFFECT_ALLY_ITEM     16
#define ARCADE_EFFECT_ALLY_LEVEL_UP 17
#define ARCADE_EFFECT_SUN           18
#define ARCADE_EFFECT_RAIN          19
#define ARCADE_EFFECT_SANDSTORM     20
#define ARCADE_EFFECT_HAIL          21
#define ARCADE_EFFECT_FOG           22
#define ARCADE_EFFECT_TRICK_ROOM    23
#define ARCADE_EFFECT_SPEED_UP      24
#define ARCADE_EFFECT_SLOW_DOWN     25
#define ARCADE_EFFECT_RANDOM_CURSOR 26
#define ARCADE_EFFECT_SWAP          27
#define ARCADE_EFFECT_GET_1_BP      28
#define ARCADE_EFFECT_NO_BATTLE     29
#define ARCADE_EFFECT_NO_EVENT      30
#define ARCADE_EFFECT_GET_3_BP      31
#define ARCADE_EFFECT_COUNT         32

// Lists of the Exchange Service Corner
#define FRONTIER_PRIZES_ITEMS       0
#define FRONTIER_PRIZES_TMS         1

#endif // GUARD_CONSTANTS_SINNOH_FRONTIER_H
