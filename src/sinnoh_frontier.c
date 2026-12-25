#include "global.h"
#include "battle.h"
#include "battle_factory.h"
#include "battle_frontier.h"
#include "battle_setup.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "frontier_util.h"
#include "international_string_util.h"
#include "item.h"
#include "load_save.h"
#include "main.h"
#include "malloc.h"
#include "math_util.h"
#include "menu.h"
#include "move.h"
#include "overworld.h"
#include "party_menu.h"
#include "pokemon.h"
#include "random.h"
#include "script.h"
#include "script_menu.h"
#include "script_pokemon_util.h"
#include "sinnoh_frontier.h"
#include "sound.h"
#include "string_util.h"
#include "strings.h"
#include "task.h"
#include "text.h"
#include "window.h"
#include "constants/battle_frontier.h"
#include "constants/battle_frontier_mons.h"
#include "constants/frontier_util.h"
#include "constants/items.h"
#include "constants/moves.h"
#include "constants/party_menu.h"
#include "constants/songs.h"
#include "constants/trainers.h"
#include "constants/vars.h"

// The Battle Castle, the Battle Hall and the Battle Arcade, with the rules they have in Pokémon Platinum.
// All of the functions called by data/scripts/sinnoh_frontier.inc begin with SinnohFrontier_.

#define FRONTIER_SAVE (gSaveBlock3Ptr->sinnohFrontier)
#define BATTLE_FRONTIER (gSaveBlock2Ptr->frontier)

struct HallMon
{
    enum Species species;
    enum Move moves[MAX_MON_MOVES];
    enum Item heldItem;
    u8 evSpread;
    u8 nature;
};

struct CastleRental
{
    u16 item;
    u8 cost;
    u8 rank;
};

struct BoardCell
{
    const u8 *text;
    u8 color;
    bool8 showRank;
    u8 rank;
};

#include "data/battle_frontier/battle_hall_mons.h"

#define BOARD_COLUMNS       4
#define BOARD_MAX_ROWS      5
#define BOARD_CELL_WIDTH    56
#define BOARD_HEIGHT        96
#define ARCADE_BOARD_SIZE   16
#define HALL_BOARD_SIZE     (ARRAY_COUNT(sHallBoardTypes))

#define ARCADE_SPEED_COUNT  8
#define ARCADE_START_SPEED  2

// Kept only while the player is in a facility
struct SinnohFrontierState
{
    u16 maxPpTotal;
    u8 castleLevelDelta; // CASTLE_CHOICE_LEVEL_UP or CASTLE_CHOICE_LEVEL_DOWN
    bool8 castleIdentityChecked;
    u8 hallType;
    u8 arcadeEffect;
    u8 arcadeSpeed;
    bool8 arcadeRandomCursor;
    u8 cursor;
    u8 cellsCount;
    u8 rows;
    u8 windowId;
    u8 board[ARCADE_BOARD_SIZE];
};

static EWRAM_DATA struct SinnohFrontierState sState = {0};
static EWRAM_DATA u8 sPointsWindowId = 0;

static void Task_ArcadeBoard(u8 taskId);
static void Task_HallBoard(u8 taskId);

// First and last indexes in sHallMons, for each rank
static const u16 sHallMonGroups[HALL_MAX_RANK][2] =
{
    {0, 153},
    {0, 153},
    {0, 269},
    {0, 269},
    {0, 269},
    {154, 374},
    {154, 374},
    {154, 374},
    {270, ARRAY_COUNT(sHallMons) - 1},
    {270, ARRAY_COUNT(sHallMons) - 1},
};

// Groups the Hall Matron picks from: the one of the player's species, then the last one
static const u16 sHallMatronGroups[][2] =
{
    {0, 153},
    {154, 269},
    {270, 374},
    {375, ARRAY_COUNT(sHallMons) - 1},
};

static const u8 sHallIvs[HALL_MAX_RANK] = {8, 10, 12, 14, 16, 18, 20, 22, 24, 26};

static const u8 sHallBoardTypes[] =
{
    TYPE_NORMAL, TYPE_FIRE, TYPE_WATER, TYPE_ELECTRIC,
    TYPE_GRASS, TYPE_ICE, TYPE_FIGHTING, TYPE_POISON,
    TYPE_GROUND, TYPE_FLYING, TYPE_PSYCHIC, TYPE_BUG,
    TYPE_ROCK, TYPE_GHOST, TYPE_DRAGON, TYPE_DARK,
    TYPE_STEEL,
};

STATIC_ASSERT(ARRAY_COUNT(sHallBoardTypes) == HALL_TYPES_COUNT, HallTypesCount);

// Battle Points for the sum of the best streaks of every species
static const u16 sHallMilestones[][2] =
{
    {10, 1},
    {30, 3},
    {50, 5},
    {100, 5},
    {150, 5},
    {200, 5},
    {250, 5},
    {300, 5},
    {350, 5},
    {400, 5},
    {450, 5},
    {500, 10},
    {600, 10},
    {700, 10},
    {800, 10},
    {900, 10},
    {1000, 10},
    {1200, 30},
    {1400, 30},
    {1600, 30},
    {1800, 30},
    {2000, 50},
    {2500, 50},
    {3000, 50},
    {3500, 50},
};

static const u8 sCastleRankCosts[CASTLE_RANK_COUNT][CASTLE_MAX_RANK] =
{
    [CASTLE_RANK_HEAL]   = {100, 100},
    [CASTLE_RANK_RENTAL] = {100, 150},
    [CASTLE_RANK_CHECK]  = {50, 50},
};

static const struct CastleRental sCastleBerries[] =
{
    {ITEM_CHERI_BERRY, 2, 0},
    {ITEM_CHESTO_BERRY, 2, 0},
    {ITEM_PECHA_BERRY, 2, 0},
    {ITEM_RAWST_BERRY, 2, 0},
    {ITEM_ASPEAR_BERRY, 2, 0},
    {ITEM_PERSIM_BERRY, 2, 0},
    {ITEM_LUM_BERRY, 5, 0},
    {ITEM_SITRUS_BERRY, 5, 0},
    {ITEM_LIECHI_BERRY, 5, 1},
    {ITEM_GANLON_BERRY, 5, 1},
    {ITEM_SALAC_BERRY, 5, 1},
    {ITEM_PETAYA_BERRY, 5, 1},
    {ITEM_APICOT_BERRY, 5, 1},
    {ITEM_LANSAT_BERRY, 5, 1},
    {ITEM_STARF_BERRY, 5, 1},
    {ITEM_OCCA_BERRY, 5, 1},
    {ITEM_PASSHO_BERRY, 5, 1},
    {ITEM_WACAN_BERRY, 5, 1},
    {ITEM_RINDO_BERRY, 5, 1},
    {ITEM_YACHE_BERRY, 5, 1},
    {ITEM_CHOPLE_BERRY, 5, 1},
    {ITEM_KEBIA_BERRY, 5, 1},
    {ITEM_SHUCA_BERRY, 5, 1},
    {ITEM_COBA_BERRY, 5, 1},
    {ITEM_PAYAPA_BERRY, 5, 1},
    {ITEM_TANGA_BERRY, 5, 1},
    {ITEM_CHARTI_BERRY, 5, 1},
    {ITEM_KASIB_BERRY, 5, 1},
    {ITEM_HABAN_BERRY, 5, 1},
    {ITEM_COLBUR_BERRY, 5, 1},
    {ITEM_BABIRI_BERRY, 5, 1},
    {ITEM_CHILAN_BERRY, 5, 1},
};

static const struct CastleRental sCastleItems[] =
{
    {ITEM_KINGS_ROCK, 10, 1},
    {ITEM_QUICK_CLAW, 15, 1},
    {ITEM_POWER_HERB, 5, 1},
    {ITEM_SHELL_BELL, 15, 1},
    {ITEM_METRONOME, 10, 1},
    {ITEM_LIGHT_CLAY, 10, 1},
    {ITEM_GRIP_CLAW, 10, 1},
    {ITEM_BIG_ROOT, 10, 1},
    {ITEM_TOXIC_ORB, 10, 1},
    {ITEM_FLAME_ORB, 10, 1},
    {ITEM_LIGHT_BALL, 15, 1},
    {ITEM_THICK_CLUB, 15, 1},
    {ITEM_WHITE_HERB, 5, 2},
    {ITEM_FOCUS_BAND, 15, 2},
    {ITEM_FOCUS_SASH, 10, 2},
    {ITEM_LEFTOVERS, 20, 2},
    {ITEM_BRIGHT_POWDER, 20, 2},
    {ITEM_SCOPE_LENS, 20, 2},
    {ITEM_WIDE_LENS, 20, 2},
    {ITEM_ZOOM_LENS, 20, 2},
    {ITEM_CHOICE_BAND, 20, 2},
    {ITEM_CHOICE_SPECS, 20, 2},
    {ITEM_CHOICE_SCARF, 20, 2},
    {ITEM_MUSCLE_BAND, 20, 2},
    {ITEM_WISE_GLASSES, 20, 2},
    {ITEM_EXPERT_BELT, 20, 2},
    {ITEM_LIFE_ORB, 20, 2},
};

static const u16 sArcadeBerries1[] =
{
    ITEM_CHERI_BERRY, ITEM_CHESTO_BERRY, ITEM_PECHA_BERRY, ITEM_RAWST_BERRY,
    ITEM_ASPEAR_BERRY, ITEM_PERSIM_BERRY, ITEM_SITRUS_BERRY, ITEM_LUM_BERRY,
};

static const u16 sArcadeBerries2[] =
{
    ITEM_OCCA_BERRY, ITEM_PASSHO_BERRY, ITEM_WACAN_BERRY, ITEM_RINDO_BERRY, ITEM_YACHE_BERRY,
    ITEM_CHOPLE_BERRY, ITEM_KEBIA_BERRY, ITEM_SHUCA_BERRY, ITEM_COBA_BERRY, ITEM_PAYAPA_BERRY,
    ITEM_TANGA_BERRY, ITEM_CHARTI_BERRY, ITEM_KASIB_BERRY, ITEM_HABAN_BERRY, ITEM_COLBUR_BERRY,
    ITEM_BABIRI_BERRY, ITEM_CHILAN_BERRY, ITEM_PERSIM_BERRY, ITEM_SITRUS_BERRY, ITEM_LUM_BERRY,
};

static const u16 sArcadeBerries3[] =
{
    ITEM_PERSIM_BERRY, ITEM_SITRUS_BERRY, ITEM_LUM_BERRY, ITEM_LIECHI_BERRY, ITEM_GANLON_BERRY,
    ITEM_SALAC_BERRY, ITEM_PETAYA_BERRY, ITEM_APICOT_BERRY, ITEM_LANSAT_BERRY, ITEM_STARF_BERRY,
};

static const u16 sArcadeItems1[] =
{
    ITEM_KINGS_ROCK, ITEM_QUICK_CLAW, ITEM_BRIGHT_POWDER, ITEM_METRONOME, ITEM_BIG_ROOT, ITEM_FOCUS_BAND,
    ITEM_FOCUS_SASH, ITEM_LEFTOVERS, ITEM_IRON_BALL, ITEM_LAGGING_TAIL, ITEM_BLACK_SLUDGE,
};

static const u16 sArcadeItems2[] =
{
    ITEM_WHITE_HERB, ITEM_POWER_HERB, ITEM_MUSCLE_BAND, ITEM_WISE_GLASSES, ITEM_SHELL_BELL, ITEM_SCOPE_LENS, ITEM_WIDE_LENS,
    ITEM_ZOOM_LENS, ITEM_EXPERT_BELT, ITEM_LIFE_ORB, ITEM_IRON_BALL, ITEM_LAGGING_TAIL, ITEM_BLACK_SLUDGE,
};

static const u16 sArcadeItems3[] =
{
    ITEM_FOCUS_BAND, ITEM_FOCUS_SASH, ITEM_LEFTOVERS, ITEM_SCOPE_LENS, ITEM_WIDE_LENS, ITEM_ZOOM_LENS,
    ITEM_EXPERT_BELT, ITEM_LIFE_ORB, ITEM_CHOICE_BAND, ITEM_CHOICE_SPECS, ITEM_CHOICE_SCARF,
};

enum ArcadeCategory
{
    ARCADE_CATEGORY_FOE,
    ARCADE_CATEGORY_ALLY,
    ARCADE_CATEGORY_FIELD,
    ARCADE_CATEGORY_BONUS,
    ARCADE_CATEGORY_COUNT,
};

struct ArcadeEffect
{
    const u8 *name;
    const u8 *description;
    u8 category;
    u8 rounds;  // Bit n is set if the effect can appear in the round n, the 7th bit is for the later ones too
    u8 battles; // Same for the battles of a round
};

#define ON(a, b, c, d, e, f, g) ((a) | ((b) << 1) | ((c) << 2) | ((d) << 3) | ((e) << 4) | ((f) << 5) | ((g) << 6))
#define ALWAYS ON(1, 1, 1, 1, 1, 1, 1)

static const struct ArcadeEffect sArcadeEffects[ARCADE_EFFECT_COUNT] =
{
    [ARCADE_EFFECT_FOE_LOWER_HP] =
    {
        .name = COMPOUND_STRING("HP DOWN"),
        .description = COMPOUND_STRING("The foe's POKéMON will begin the match\nwithout full HP!"),
        .category = ARCADE_CATEGORY_FOE,
        .rounds = ON(0, 1, 1, 1, 1, 1, 1),
        .battles = ALWAYS,
    },
    [ARCADE_EFFECT_FOE_POISON] =
    {
        .name = COMPOUND_STRING("POISON"),
        .description = COMPOUND_STRING("The foe's POKéMON will begin the match\npoisoned!"),
        .category = ARCADE_CATEGORY_FOE,
        .rounds = ON(1, 0, 1, 0, 0, 0, 1),
        .battles = ALWAYS,
    },
    [ARCADE_EFFECT_FOE_PARALYZE] =
    {
        .name = COMPOUND_STRING("PARALYSIS"),
        .description = COMPOUND_STRING("The foe's POKéMON will begin the match\nparalyzed!"),
        .category = ARCADE_CATEGORY_FOE,
        .rounds = ON(1, 0, 1, 0, 0, 0, 1),
        .battles = ALWAYS,
    },
    [ARCADE_EFFECT_FOE_BURN] =
    {
        .name = COMPOUND_STRING("BURN"),
        .description = COMPOUND_STRING("The foe's POKéMON will begin the match\nburned!"),
        .category = ARCADE_CATEGORY_FOE,
        .rounds = ON(1, 0, 1, 0, 0, 0, 1),
        .battles = ALWAYS,
    },
    [ARCADE_EFFECT_FOE_SLEEP] =
    {
        .name = COMPOUND_STRING("SLEEP"),
        .description = COMPOUND_STRING("One of the foe's POKéMON will begin the\nmatch asleep!"),
        .category = ARCADE_CATEGORY_FOE,
        .rounds = ON(0, 0, 0, 0, 1, 1, 1),
        .battles = ALWAYS,
    },
    [ARCADE_EFFECT_FOE_FREEZE] =
    {
        .name = COMPOUND_STRING("FREEZE"),
        .description = COMPOUND_STRING("One of the foe's POKéMON will begin the\nmatch frozen!"),
        .category = ARCADE_CATEGORY_FOE,
        .rounds = ON(0, 0, 0, 0, 1, 1, 1),
        .battles = ALWAYS,
    },
    [ARCADE_EFFECT_FOE_BERRY] =
    {
        .name = COMPOUND_STRING("BERRY"),
        .description = COMPOUND_STRING("The foe's POKéMON will be loaned the\n{STR_VAR_1}!"),
        .category = ARCADE_CATEGORY_FOE,
        .rounds = ON(1, 1, 1, 0, 0, 0, 1),
        .battles = ALWAYS,
    },
    [ARCADE_EFFECT_FOE_ITEM] =
    {
        .name = COMPOUND_STRING("ITEM"),
        .description = COMPOUND_STRING("The foe's POKéMON will be loaned the\n{STR_VAR_1}!"),
        .category = ARCADE_CATEGORY_FOE,
        .rounds = ON(0, 0, 0, 1, 1, 1, 1),
        .battles = ALWAYS,
    },
    [ARCADE_EFFECT_FOE_LEVEL_UP] =
    {
        .name = COMPOUND_STRING("LEVEL UP"),
        .description = COMPOUND_STRING("The foe's POKéMON will begin the match\nleveled up!"),
        .category = ARCADE_CATEGORY_FOE,
        .rounds = ON(0, 1, 1, 1, 1, 1, 1),
        .battles = ALWAYS,
    },
    [ARCADE_EFFECT_ALLY_LOWER_HP] =
    {
        .name = COMPOUND_STRING("HP DOWN"),
        .description = COMPOUND_STRING("{PLAYER}'s POKéMON will begin the match\nwithout full HP!"),
        .category = ARCADE_CATEGORY_ALLY,
        .rounds = ON(0, 1, 1, 1, 1, 1, 1),
        .battles = ALWAYS,
    },
    [ARCADE_EFFECT_ALLY_POISON] =
    {
        .name = COMPOUND_STRING("POISON"),
        .description = COMPOUND_STRING("{PLAYER}'s POKéMON will begin the match\npoisoned!"),
        .category = ARCADE_CATEGORY_ALLY,
        .rounds = ON(1, 0, 1, 0, 0, 0, 1),
        .battles = ALWAYS,
    },
    [ARCADE_EFFECT_ALLY_PARALYZE] =
    {
        .name = COMPOUND_STRING("PARALYSIS"),
        .description = COMPOUND_STRING("{PLAYER}'s POKéMON will begin the match\nparalyzed!"),
        .category = ARCADE_CATEGORY_ALLY,
        .rounds = ON(1, 0, 1, 0, 0, 0, 1),
        .battles = ALWAYS,
    },
    [ARCADE_EFFECT_ALLY_BURN] =
    {
        .name = COMPOUND_STRING("BURN"),
        .description = COMPOUND_STRING("{PLAYER}'s POKéMON will begin the match\nburned!"),
        .category = ARCADE_CATEGORY_ALLY,
        .rounds = ON(1, 0, 1, 0, 0, 0, 1),
        .battles = ALWAYS,
    },
    [ARCADE_EFFECT_ALLY_SLEEP] =
    {
        .name = COMPOUND_STRING("SLEEP"),
        .description = COMPOUND_STRING("One of {PLAYER}'s POKéMON will begin the\nmatch asleep!"),
        .category = ARCADE_CATEGORY_ALLY,
        .rounds = ON(0, 0, 0, 0, 1, 1, 1),
        .battles = ALWAYS,
    },
    [ARCADE_EFFECT_ALLY_FREEZE] =
    {
        .name = COMPOUND_STRING("FREEZE"),
        .description = COMPOUND_STRING("One of {PLAYER}'s POKéMON will begin the\nmatch frozen!"),
        .category = ARCADE_CATEGORY_ALLY,
        .rounds = ON(0, 0, 0, 0, 1, 1, 1),
        .battles = ALWAYS,
    },
    [ARCADE_EFFECT_ALLY_BERRY] =
    {
        .name = COMPOUND_STRING("BERRY"),
        .description = COMPOUND_STRING("{PLAYER}'s POKéMON will be loaned the\n{STR_VAR_1}!"),
        .category = ARCADE_CATEGORY_ALLY,
        .rounds = ON(1, 1, 1, 0, 0, 0, 1),
        .battles = ALWAYS,
    },
    [ARCADE_EFFECT_ALLY_ITEM] =
    {
        .name = COMPOUND_STRING("ITEM"),
        .description = COMPOUND_STRING("{PLAYER}'s POKéMON will be loaned the\n{STR_VAR_1}!"),
        .category = ARCADE_CATEGORY_ALLY,
        .rounds = ON(0, 0, 0, 1, 1, 1, 1),
        .battles = ALWAYS,
    },
    [ARCADE_EFFECT_ALLY_LEVEL_UP] =
    {
        .name = COMPOUND_STRING("LEVEL UP"),
        .description = COMPOUND_STRING("{PLAYER}'s POKéMON will begin the match\nleveled up!"),
        .category = ARCADE_CATEGORY_ALLY,
        .rounds = ON(0, 1, 1, 1, 1, 1, 1),
        .battles = ALWAYS,
    },
    [ARCADE_EFFECT_SUN] =
    {
        .name = COMPOUND_STRING("SUN"),
        .description = COMPOUND_STRING("This match will be conducted under\nharsh sunlight."),
        .category = ARCADE_CATEGORY_FIELD,
        .rounds = ON(0, 1, 1, 0, 0, 0, 1),
        .battles = ALWAYS,
    },
    [ARCADE_EFFECT_RAIN] =
    {
        .name = COMPOUND_STRING("RAIN"),
        .description = COMPOUND_STRING("This match will be conducted under a\nsteady rainfall."),
        .category = ARCADE_CATEGORY_FIELD,
        .rounds = ON(0, 1, 1, 0, 0, 0, 1),
        .battles = ALWAYS,
    },
    [ARCADE_EFFECT_SANDSTORM] =
    {
        .name = COMPOUND_STRING("SANDSTORM"),
        .description = COMPOUND_STRING("This match will be conducted under a\nraging sandstorm."),
        .category = ARCADE_CATEGORY_FIELD,
        .rounds = ON(0, 1, 1, 0, 0, 0, 1),
        .battles = ALWAYS,
    },
    [ARCADE_EFFECT_HAIL] =
    {
        .name = COMPOUND_STRING("HAIL"),
        .description = COMPOUND_STRING("This match will be conducted under\npelting hail."),
        .category = ARCADE_CATEGORY_FIELD,
        .rounds = ON(0, 1, 1, 0, 0, 0, 1),
        .battles = ALWAYS,
    },
    [ARCADE_EFFECT_FOG] =
    {
        .name = COMPOUND_STRING("FOG"),
        .description = COMPOUND_STRING("This match will be conducted in a dense\nfog."),
        .category = ARCADE_CATEGORY_FIELD,
        .rounds = ON(0, 0, 0, 1, 0, 1, 1),
        .battles = ALWAYS,
    },
    [ARCADE_EFFECT_TRICK_ROOM] =
    {
        .name = COMPOUND_STRING("TRICK ROOM"),
        .description = COMPOUND_STRING("This match will be conducted on a floor\nwhere time and space are distorted."),
        .category = ARCADE_CATEGORY_FIELD,
        .rounds = ON(0, 0, 0, 1, 0, 1, 1),
        .battles = ALWAYS,
    },
    [ARCADE_EFFECT_SPEED_UP] =
    {
        .name = COMPOUND_STRING("SPEED UP"),
        .description = COMPOUND_STRING("From the next game on, the game board's\nspeed will be increased."),
        .category = ARCADE_CATEGORY_FIELD,
        .rounds = ALWAYS,
        .battles = ON(1, 1, 1, 1, 1, 1, 0),
    },
    [ARCADE_EFFECT_SLOW_DOWN] =
    {
        .name = COMPOUND_STRING("SLOW DOWN"),
        .description = COMPOUND_STRING("From the next game on, the game board's\nspeed will be decreased."),
        .category = ARCADE_CATEGORY_FIELD,
        .rounds = ON(1, 1, 1, 0, 0, 0, 1),
        .battles = ON(1, 1, 1, 1, 1, 1, 0),
    },
    [ARCADE_EFFECT_RANDOM_CURSOR] =
    {
        .name = COMPOUND_STRING("RANDOM"),
        .description = COMPOUND_STRING("For the next game, the game board's\nmotion will become random."),
        .category = ARCADE_CATEGORY_FIELD,
        .rounds = ALWAYS,
        .battles = ON(1, 1, 1, 1, 1, 1, 0),
    },
    [ARCADE_EFFECT_SWAP] =
    {
        .name = COMPOUND_STRING("SWAP"),
        .description = COMPOUND_STRING("Your POKéMON will be switched with the\nother TRAINER's for this match."),
        .category = ARCADE_CATEGORY_BONUS,
        .rounds = ON(0, 0, 0, 0, 1, 1, 1),
        .battles = ON(1, 1, 1, 1, 1, 1, 0),
    },
    [ARCADE_EFFECT_GET_1_BP] =
    {
        .name = COMPOUND_STRING("1 BP"),
        .description = COMPOUND_STRING("{PLAYER} received 1 BP!"),
        .category = ARCADE_CATEGORY_BONUS,
        .rounds = ON(0, 0, 0, 1, 1, 1, 1),
        .battles = ON(1, 0, 1, 0, 1, 0, 0),
    },
    [ARCADE_EFFECT_NO_BATTLE] =
    {
        .name = COMPOUND_STRING("NO BATTLE"),
        .description = COMPOUND_STRING("Oh! Lucky!\nYou can skip the battle!"),
        .category = ARCADE_CATEGORY_BONUS,
        .rounds = ON(0, 0, 0, 0, 1, 1, 1),
        .battles = ON(0, 1, 0, 1, 0, 1, 0),
    },
    [ARCADE_EFFECT_NO_EVENT] =
    {
        .name = COMPOUND_STRING("NO EVENT"),
        .description = COMPOUND_STRING("Too bad!\nThere is no event this time!"),
        .category = ARCADE_CATEGORY_BONUS,
        .rounds = ALWAYS,
        .battles = ALWAYS,
    },
    [ARCADE_EFFECT_GET_3_BP] =
    {
        .name = COMPOUND_STRING("3 BP"),
        .description = COMPOUND_STRING("{PLAYER} received 3 BP!"),
        .category = ARCADE_CATEGORY_BONUS,
        .rounds = ON(0, 0, 0, 0, 0, 0, 1),
        .battles = ON(0, 1, 0, 1, 0, 1, 0),
    },
};

// The better the last battle went, the lower the row
static const u8 sArcadeCategoryWeights[][ARCADE_CATEGORY_COUNT] =
{
    {15, 15, 40, 30},
    {35, 20, 30, 15},
    {30, 30, 35, 5},
    {25, 40, 30, 5},
    {10, 75, 10, 5},
};

static const u8 sArcadePerformanceThresholds[] = {21, 16, 10, 5};

static const u8 sArcadeCategoryColors[ARCADE_CATEGORY_COUNT] =
{
    [ARCADE_CATEGORY_FOE]   = 5, // Orange
    [ARCADE_CATEGORY_ALLY]  = 9, // Light blue
    [ARCADE_CATEGORY_FIELD] = 7, // Light green
    [ARCADE_CATEGORY_BONUS] = 1, // White
};

static const u8 sArcadeSpeeds[ARCADE_SPEED_COUNT] = {20, 14, 10, 7, 5, 4, 3, 2};

static const struct WindowTemplate sBoardWindowTemplate =
{
    .bg = 0,
    .tilemapLeft = 1,
    .tilemapTop = 1,
    .width = 28,
    .height = BOARD_HEIGHT / 8,
    .paletteNum = 15,
    .baseBlock = 1,
};

static const struct WindowTemplate sRecordsWindowTemplate =
{
    .bg = 0,
    .tilemapLeft = 2,
    .tilemapTop = 1,
    .width = 26,
    .height = 12,
    .paletteNum = 15,
    .baseBlock = 1,
};

static const struct WindowTemplate sPointsWindowTemplate =
{
    .bg = 0,
    .tilemapLeft = 1,
    .tilemapTop = 1,
    .width = 8,
    .height = 2,
    .paletteNum = 15,
    .baseBlock = 0x141,
};

static u32 GetFacility(void)
{
    return VarGet(VAR_FRONTIER_FACILITY);
}

bool32 SinnohFrontier_IsFacility(u32 facility)
{
    return facility >= FRONTIER_FACILITY_CASTLE && facility <= FRONTIER_FACILITY_ARCADE;
}

static u32 GetFacilityIndex(void)
{
    return GetFacility() - FRONTIER_FACILITY_CASTLE;
}

static u32 GetMode(void)
{
    return VarGet(VAR_FRONTIER_BATTLE_MODE) == FRONTIER_MODE_DOUBLES ? 1 : 0;
}

static u32 GetStagesCount(void)
{
    return GetFacility() == FRONTIER_FACILITY_HALL ? HALL_STAGES_PER_CHALLENGE : FRONTIER_STAGES_PER_CHALLENGE;
}

static u32 GetRound(void)
{
    return SinnohFrontier_GetWinStreak() / GetStagesCount();
}

static u32 GetPartySize(void)
{
    if (GetFacility() == FRONTIER_FACILITY_HALL)
        return GetMode() + 1;
    return FRONTIER_PARTY_SIZE;
}

u32 SinnohFrontier_GetWinStreak(void)
{
    if (!SinnohFrontier_IsFacility(GetFacility()))
        return 0;
    return FRONTIER_SAVE.winStreaks[GetFacilityIndex()][GetMode()];
}

static bool32 IsStreakActive(void)
{
    return (FRONTIER_SAVE.activeFlags >> (GetFacilityIndex() * SINNOH_FRONTIER_MODES + GetMode())) & 1;
}

static void SetStreakActive(bool32 active)
{
    u32 bit = 1 << (GetFacilityIndex() * SINNOH_FRONTIER_MODES + GetMode());

    if (active)
        FRONTIER_SAVE.activeFlags |= bit;
    else
        FRONTIER_SAVE.activeFlags &= ~bit;
}

static void ResetStreak(void)
{
    u32 mode = GetMode();

    SetStreakActive(FALSE);
    FRONTIER_SAVE.winStreaks[GetFacilityIndex()][mode] = 0;
    switch (GetFacility())
    {
    case FRONTIER_FACILITY_CASTLE:
        FRONTIER_SAVE.castlePoints[mode] = 0;
        memset(FRONTIER_SAVE.castleRanks[mode], 0, sizeof(FRONTIER_SAVE.castleRanks[mode]));
        break;
    case FRONTIER_FACILITY_HALL:
        memset(FRONTIER_SAVE.hallRanks[mode], 0, sizeof(FRONTIER_SAVE.hallRanks[mode]));
        FRONTIER_SAVE.hallSpecies[mode] = SPECIES_NONE;
        break;
    case FRONTIER_FACILITY_ARCADE:
        FRONTIER_SAVE.arcadePerformance = 0;
        break;
    }
}

static void AddCastlePoints(s32 points)
{
    u16 *castlePoints = &FRONTIER_SAVE.castlePoints[GetMode()];

    points += *castlePoints;
    *castlePoints = min(max(points, 0), CASTLE_MAX_POINTS);
}

static void SetMonLevel(struct Pokemon *mon, u32 level)
{
    enum Species species = GetMonData(mon, MON_DATA_SPECIES);
    u32 exp = gExperienceTables[gSpeciesInfo[species].growthRate][min(level, MAX_LEVEL)];
    u32 hp;

    SetMonData(mon, MON_DATA_EXP, &exp);
    CalculateMonStats(mon);
    hp = GetMonData(mon, MON_DATA_MAX_HP);
    SetMonData(mon, MON_DATA_HP, &hp);
}

// As in Platinum, stronger Pokémon can take part in the level 50 challenges, but their level is lowered.
// The real party is not changed: it's in the save block during the challenge.
void SinnohFrontier_CapPartyLevels(void)
{
    if (BATTLE_FRONTIER.lvlMode != FRONTIER_LVL_50)
        return;

    for (u32 i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        if (GetMonData(mon, MON_DATA_SPECIES) != SPECIES_NONE && GetMonData(mon, MON_DATA_LEVEL) > FRONTIER_MAX_LEVEL_50)
            SetMonLevel(mon, FRONTIER_MAX_LEVEL_50);
    }
}

static void SetPartyHeldItem(enum BattleTrainer trainer, enum Item item)
{
    for (u32 i = 0; i < GetPartySize(); i++)
        SetMonData(&gParties[trainer][i], MON_DATA_HELD_ITEM, &item);
}

// Builds again the party of the challenge from the player's real one
static void LoadChallengeParty(void)
{
    LoadPlayerParty();
    ClearSelectedPartyOrder();
    for (u32 i = 0; i < GetPartySize(); i++)
        gSelectedOrderFromParty[i] = BATTLE_FRONTIER.selectedPartyMons[i];
    ReducePlayerPartyToSelectedMons();
    SinnohFrontier_CapPartyLevels();
    HealPlayerParty();
    if (GetFacility() != FRONTIER_FACILITY_HALL)
        SetPartyHeldItem(B_TRAINER_PLAYER, ITEM_NONE);
}

// Expands into gStringVar4 one of the three texts given by sf_expandtext
void SinnohFrontier_ExpandText(struct ScriptContext *ctx)
{
    const u8 *texts[SINNOH_FRONTIER_FACILITIES];

    for (u32 i = 0; i < SINNOH_FRONTIER_FACILITIES; i++)
        texts[i] = (const u8 *)ScriptReadWord(ctx);
    StringExpandPlaceholders(gStringVar4, texts[GetFacilityIndex()]);
}

// Lobby

// Returns TRUE if the party has enough Pokémon for the Battle Hall
void SinnohFrontier_CheckHallParty(void)
{
    u32 needed = GetPartySize();

    gSpecialVar_Result = FALSE;
    for (u32 i = 0; i < PARTY_SIZE; i++)
    {
        enum Species species = GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_SPECIES_OR_EGG);
        u32 count = 0;

        if (species == SPECIES_NONE || species == SPECIES_EGG || gSpeciesInfo[species].isFrontierBanned)
            continue;
        for (u32 j = i; j < PARTY_SIZE; j++)
        {
            if (GetMonData(&gParties[B_TRAINER_PLAYER][j], MON_DATA_SPECIES_OR_EGG) == species
             && GetMonData(&gParties[B_TRAINER_PLAYER][j], MON_DATA_LEVEL) >= HALL_MIN_LEVEL)
                count++;
        }
        if (count >= needed)
        {
            gSpecialVar_Result = TRUE;
            return;
        }
    }
}

// Returns TRUE if there is a streak of another species, and buffers the names of the two
void SinnohFrontier_CheckHallSpecies(void)
{
    enum Species species = GetMonData(&gParties[B_TRAINER_PLAYER][gSelectedOrderFromParty[0] - 1], MON_DATA_SPECIES);
    enum Species lastSpecies = FRONTIER_SAVE.hallSpecies[GetMode()];

    gSpecialVar_Result = IsStreakActive() && SinnohFrontier_GetWinStreak() != 0 && lastSpecies != species;
    StringCopy(gStringVar1, GetSpeciesName(lastSpecies));
    StringCopy(gStringVar2, GetSpeciesName(species));
}

void SinnohFrontier_ResetStreak(void)
{
    ResetStreak();
}

void SinnohFrontier_InitChallenge(void)
{
    if (!IsStreakActive())
        ResetStreak();
    SetStreakActive(TRUE);

    BATTLE_FRONTIER.lvlMode = FRONTIER_LVL_50;
    BATTLE_FRONTIER.challengeStatus = CHALLENGE_STATUS_SAVING;
    BATTLE_FRONTIER.curChallengeBattleNum = 0;
    BATTLE_FRONTIER.challengePaused = FALSE;
    BATTLE_FRONTIER.disableRecordBattle = TRUE;
    ResetFrontierTrainerIds();
    memset(FRONTIER_SAVE.castleMons, 0, sizeof(FRONTIER_SAVE.castleMons));

    if (GetFacility() == FRONTIER_FACILITY_CASTLE)
        AddCastlePoints(CASTLE_ROUND_POINTS);
    if (GetFacility() == FRONTIER_FACILITY_HALL)
        FRONTIER_SAVE.hallSpecies[GetMode()] = GetMonData(GetSavedPlayerPartyMon(gSelectedOrderFromParty[0] - 1), MON_DATA_SPECIES);

    SetDynamicWarp(0, gSaveBlock1Ptr->location.mapGroup, gSaveBlock1Ptr->location.mapNum, WARP_ID_NONE);
    TRAINER_BATTLE_PARAM.opponentA = 0;
}

static void SaveCastleMons(void)
{
    for (u32 i = 0; i < FRONTIER_PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];

        FRONTIER_SAVE.castleMons[i].isSet = TRUE;
        FRONTIER_SAVE.castleMons[i].hp = GetMonData(mon, MON_DATA_HP);
        FRONTIER_SAVE.castleMons[i].status = GetMonData(mon, MON_DATA_STATUS);
        FRONTIER_SAVE.castleMons[i].heldItem = GetMonData(mon, MON_DATA_HELD_ITEM);
        for (u32 j = 0; j < MAX_MON_MOVES; j++)
            FRONTIER_SAVE.castleMons[i].pp[j] = GetMonData(mon, MON_DATA_PP1 + j);
    }
}

static void LoadCastleMons(void)
{
    for (u32 i = 0; i < FRONTIER_PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        u32 hp = FRONTIER_SAVE.castleMons[i].hp;
        u32 status = FRONTIER_SAVE.castleMons[i].status;
        u32 item = FRONTIER_SAVE.castleMons[i].heldItem;

        if (!FRONTIER_SAVE.castleMons[i].isSet)
            continue;
        SetMonData(mon, MON_DATA_HP, &hp);
        SetMonData(mon, MON_DATA_STATUS, &status);
        SetMonData(mon, MON_DATA_HELD_ITEM, &item);
        for (u32 j = 0; j < MAX_MON_MOVES; j++)
        {
            u32 pp = FRONTIER_SAVE.castleMons[i].pp[j];
            SetMonData(mon, MON_DATA_PP1 + j, &pp);
        }
    }
}

// Called with the new challenge status in VAR_0x8005
void SinnohFrontier_Save(void)
{
    ClearEnemyPartyAfterChallenge();
    BATTLE_FRONTIER.challengeStatus = gSpecialVar_0x8005;
    BATTLE_FRONTIER.challengePaused = TRUE;
    VarSet(VAR_TEMP_CHALLENGE_STATUS, 0);
    SaveGameFrontier();
}

// Battle room

void SinnohFrontier_EnterRoom(void)
{
    memset(&sState, 0, sizeof(sState));
    sState.arcadeSpeed = ARCADE_START_SPEED;
    LoadChallengeParty();
    if (GetFacility() == FRONTIER_FACILITY_CASTLE)
        LoadCastleMons();
}

static void PickOpponentTrainer(void)
{
    u32 battleNum = BATTLE_FRONTIER.curChallengeBattleNum;
    u32 challengeNum = GetRound();
    u32 trainerId, i;

    if (GetFrontierBrainStatus() != FRONTIER_BRAIN_NOT_READY)
    {
        TRAINER_BATTLE_PARAM.opponentA = TRAINER_FRONTIER_BRAIN;
        return;
    }

    if (GetFacility() == FRONTIER_FACILITY_HALL)
    {
        // The trainers follow the rank of the chosen type
        challengeNum = min(FRONTIER_SAVE.hallRanks[GetMode()][sState.hallType], 7);
        battleNum = 0;
    }

    do
    {
        trainerId = GetRandomScaledFrontierTrainerId(challengeNum, battleNum);
        for (i = 0; i < BATTLE_FRONTIER.curChallengeBattleNum; i++)
        {
            if (BATTLE_FRONTIER.trainerIds[i] == trainerId)
                break;
        }
    } while (i != BATTLE_FRONTIER.curChallengeBattleNum);

    BATTLE_FRONTIER.trainerIds[BATTLE_FRONTIER.curChallengeBattleNum] = trainerId;
    TRAINER_BATTLE_PARAM.opponentA = trainerId;
}

static void CreateHallMon(struct Pokemon *mon, const struct HallMon *hallMon, u32 level, u32 iv)
{
    u32 personality = GetMonPersonality(hallMon->species, MON_GENDER_RANDOM, hallMon->nature, RANDOM_UNOWN_LETTER);
    u8 friendship = MAX_FRIENDSHIP;
    u8 ev = 0;
    u32 count = 0;

    CreateMonWithIVs(mon, hallMon->species, level, personality, OTID_STRUCT_PRESET(Random32()), iv);
    for (u32 i = 0; i < NUM_STATS; i++)
        count += (hallMon->evSpread >> i) & 1;
    if (count != 0)
        ev = min(MAX_TOTAL_EVS / count, MAX_PER_STAT_EVS);
    for (u32 i = 0; i < NUM_STATS; i++)
    {
        if ((hallMon->evSpread >> i) & 1)
            SetMonData(mon, MON_DATA_HP_EV + i, &ev);
    }
    for (u32 i = 0; i < MAX_MON_MOVES; i++)
    {
        SetMonMoveSlot(mon, hallMon->moves[i], i);
        if (GetMoveEffect(hallMon->moves[i]) == EFFECT_FRUSTRATION)
            friendship = 0;
    }
    SetMonData(mon, MON_DATA_FRIENDSHIP, &friendship);
    SetMonData(mon, MON_DATA_HELD_ITEM, &hallMon->heldItem);
    CalculateMonStats(mon);
}

static u32 GetHallPlayerLevel(void)
{
    u32 level = 0;

    for (u32 i = 0; i < GetPartySize(); i++)
        level = max(level, GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_LEVEL));
    return level;
}

// level - 3 * sqrt(level) + rank * sqrt(level) / 5 + 0.5 for each of the other types already defeated, rounded up
static u32 GetHallOpponentLevel(u32 type)
{
    u32 playerLevel = GetHallPlayerLevel();
    u32 rank = min(FRONTIER_SAVE.hallRanks[GetMode()][type] + 1, HALL_MAX_RANK);
    s32 root = Sqrt(playerLevel * 10000);
    s32 level = playerLevel * 100 - 3 * root + rank * root / 5;

    for (u32 i = 0; i < HALL_TYPES_COUNT; i++)
    {
        if (i != type && FRONTIER_SAVE.hallRanks[GetMode()][i] != 0)
            level += 50;
    }
    level = (level + 99) / 100;
    return min(max(level, 1), playerLevel);
}

static void FillHallParty(void)
{
    enum Species playerSpecies = GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_SPECIES);
    enum Type type = sHallBoardTypes[sState.hallType];
    bool32 isMatron = TRAINER_BATTLE_PARAM.opponentA == TRAINER_FRONTIER_BRAIN;
    u32 rank = min(FRONTIER_SAVE.hallRanks[GetMode()][sState.hallType], HALL_MAX_RANK - 1);
    const u16 *group = sHallMonGroups[rank];
    u32 level, iv, index, count, tries;
    u32 lastIndex = ARRAY_COUNT(sHallMons);

    if (isMatron)
    {
        level = GetHallPlayerLevel();
        iv = MAX_PER_STAT_IVS;
        group = sHallMatronGroups[ARRAY_COUNT(sHallMatronGroups) - 1];
        if (GetFronterBrainSymbol() == 0)
        {
            for (u32 i = 0; i < ARRAY_COUNT(sHallMons); i++)
            {
                if (sHallMons[i].species != playerSpecies)
                    continue;
                for (u32 j = 0; j < ARRAY_COUNT(sHallMatronGroups); j++)
                {
                    if (i >= sHallMatronGroups[j][0] && i <= sHallMatronGroups[j][1])
                        group = sHallMatronGroups[j];
                }
                break;
            }
        }
    }
    else
    {
        level = GetHallOpponentLevel(sState.hallType);
        iv = sHallIvs[rank];
    }

    ZeroEnemyPartyMons();
    index = RandomUniform(RNG_NONE, group[0], group[1]);
    for (count = 0, tries = 0; count < GetPartySize() && tries < 2 * ARRAY_COUNT(sHallMons); tries++)
    {
        const struct HallMon *hallMon = &sHallMons[index];
        bool32 valid = hallMon->species != playerSpecies && index != lastIndex;

        // Not every group has two Pokémon of each type, so on the second lap the same species can be picked again
        if (tries >= ARRAY_COUNT(sHallMons))
            valid = TRUE;
        if (!isMatron && gSpeciesInfo[hallMon->species].types[0] != type && gSpeciesInfo[hallMon->species].types[1] != type)
            valid = FALSE;
        if (valid)
        {
            CreateHallMon(&gParties[B_TRAINER_OPPONENT_A][count], hallMon, level, iv);
            lastIndex = index;
            count++;
            index = RandomUniform(RNG_NONE, group[0], group[1]);
        }
        else if (++index > group[1])
        {
            index = group[0];
        }
    }
}

// Picks the next opponent and its party. In the Battle Hall the type has to be already chosen.
void SinnohFrontier_PrepareOpponent(void)
{
    sState.castleLevelDelta = 0;
    sState.castleIdentityChecked = FALSE;
    SetFacilityPtrsGetLevel();
    PickOpponentTrainer();
    if (GetFacility() == FRONTIER_FACILITY_HALL)
        FillHallParty();
    else
        FillFrontierTrainerParty(FRONTIER_PARTY_SIZE);
    if (GetFacility() == FRONTIER_FACILITY_ARCADE)
        SetPartyHeldItem(B_TRAINER_OPPONENT_A, ITEM_NONE);
    SetBattleFacilityTrainerGfxId(TRAINER_BATTLE_PARAM.opponentA, 0);
}

void SinnohFrontier_BufferOpponentIntro(void)
{
    CopyFrontierTrainerText(FRONTIER_BEFORE_TEXT, TRAINER_BATTLE_PARAM.opponentA);
}

static u32 GetPartyPP(void)
{
    u32 pp = 0;

    for (u32 i = 0; i < GetPartySize(); i++)
    {
        for (u32 j = 0; j < MAX_MON_MOVES; j++)
            pp += GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_PP1 + j);
    }
    return pp;
}

// To be called right before dofacilitytrainerbattle
void SinnohFrontier_BeforeBattle(void)
{
    sState.maxPpTotal = GetPartyPP();
}

static u32 GetCastlePointsWon(void)
{
    u32 points = 0;
    u32 usedPP = sState.maxPpTotal - min(GetPartyPP(), sState.maxPpTotal);

    for (u32 i = 0; i < FRONTIER_PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        u32 hp = GetMonData(mon, MON_DATA_HP);
        u32 maxHP = GetMonData(mon, MON_DATA_MAX_HP);

        if (hp == 0)
            continue;
        points += 3;
        if (hp == maxHP)
            points += 3;
        else if (hp >= maxHP / 2)
            points += 2;
        else
            points += 1;
        if (GetMonData(mon, MON_DATA_STATUS) == STATUS1_NONE)
            points += 1;
    }

    if (usedPP <= 5)
        points += 8;
    else if (usedPP <= 10)
        points += 6;
    else if (usedPP <= 15)
        points += 4;

    if (sState.castleLevelDelta == CASTLE_CHOICE_LEVEL_UP)
        points += 7 * FRONTIER_PARTY_SIZE;

    return max(points, 1);
}

static void ReviveCastleMons(void)
{
    for (u32 i = 0; i < FRONTIER_PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        u32 hp = 1;
        u32 status = STATUS1_NONE;

        if (GetMonData(mon, MON_DATA_HP) != 0)
            continue;
        SetMonData(mon, MON_DATA_HP, &hp);
        SetMonData(mon, MON_DATA_STATUS, &status);
    }
}

static u32 GetArcadePerformance(void)
{
    static const u8 sStatusScores[] = {8, 6, 4, 0};
    static const u8 sFaintedScores[] = {6, 4, 2, 0};
    u32 statuses = 0, fainted = 0, score;
    u32 turns = gBattleResults.battleTurnCounter;

    for (u32 i = 0; i < FRONTIER_PARTY_SIZE; i++)
    {
        if (GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_HP) == 0)
            fainted++;
        else if (GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_STATUS) != STATUS1_NONE)
            statuses++;
    }

    score = sStatusScores[statuses] + sFaintedScores[fainted];
    if (turns < 3)
        score += 10;
    else if (turns < 5)
        score += 6;
    else if (turns < 7)
        score += 4;
    else if (turns < 9)
        score += 2;
    return score;
}

static void UpdateHallRecord(void)
{
    u32 nationalNum = SpeciesToNationalPokedexNum(FRONTIER_SAVE.hallSpecies[GetMode()]);
    u32 streak = min(SinnohFrontier_GetWinStreak(), 0xFF);

    if (GetMode() == 0 && nationalNum < ARRAY_COUNT(FRONTIER_SAVE.hallRecords) && FRONTIER_SAVE.hallRecords[nationalNum] < streak)
        FRONTIER_SAVE.hallRecords[nationalNum] = streak;
}

static void IncrementStreak(void)
{
    u32 facility = GetFacilityIndex();
    u32 mode = GetMode();

    if (FRONTIER_SAVE.winStreaks[facility][mode] < MAX_STREAK)
        FRONTIER_SAVE.winStreaks[facility][mode]++;
    if (FRONTIER_SAVE.recordStreaks[facility][mode] < FRONTIER_SAVE.winStreaks[facility][mode])
        FRONTIER_SAVE.recordStreaks[facility][mode] = FRONTIER_SAVE.winStreaks[facility][mode];
    BATTLE_FRONTIER.curChallengeBattleNum++;
}

// Returns TRUE if the player won. The Castle Points are buffered to gStringVar1.
// VAR_0x8004 is set to a value from 0 to 3 that says how good the victory was.
void SinnohFrontier_AfterBattle(void)
{
    u32 outcome = gBattleOutcome;

    gBattleOutcome = 0;
    ResetStartingStatuses();
    if (outcome != B_OUTCOME_WON)
    {
        ResetStreak();
        gSpecialVar_Result = FALSE;
        return;
    }

    switch (GetFacility())
    {
    case FRONTIER_FACILITY_CASTLE:
    {
        u32 points = GetCastlePointsWon();
        AddCastlePoints(points);
        ConvertIntToDecimalStringN(gStringVar1, points, STR_CONV_MODE_LEFT_ALIGN, 2);
        if (points >= 24)
            gSpecialVar_0x8004 = 0;
        else if (points >= 18)
            gSpecialVar_0x8004 = 1;
        else if (points >= 10)
            gSpecialVar_0x8004 = 2;
        else
            gSpecialVar_0x8004 = 3;
        ReviveCastleMons();
        SaveCastleMons();
        break;
    }
    case FRONTIER_FACILITY_HALL:
        if (TRAINER_BATTLE_PARAM.opponentA != TRAINER_FRONTIER_BRAIN && FRONTIER_SAVE.hallRanks[GetMode()][sState.hallType] < HALL_MAX_RANK)
            FRONTIER_SAVE.hallRanks[GetMode()][sState.hallType]++;
        LoadChallengeParty();
        break;
    case FRONTIER_FACILITY_ARCADE:
        FRONTIER_SAVE.arcadePerformance = GetArcadePerformance();
        LoadChallengeParty();
        break;
    }

    IncrementStreak();
    if (GetFacility() == FRONTIER_FACILITY_HALL)
        UpdateHallRecord();
    gSpecialVar_Result = TRUE;
}

// A battle that is skipped counts for the streak
void SinnohFrontier_SkipBattle(void)
{
    IncrementStreak();
    if (GetFacility() == FRONTIER_FACILITY_ARCADE)
        LoadChallengeParty();
}

// Returns TRUE if all of the battles of the round have been fought
void SinnohFrontier_IsRoundOver(void)
{
    ConvertIntToDecimalStringN(gStringVar1, BATTLE_FRONTIER.curChallengeBattleNum + 1, STR_CONV_MODE_LEFT_ALIGN, 2);
    gSpecialVar_Result = BATTLE_FRONTIER.curChallengeBattleNum >= GetStagesCount();
}

// Battle Castle

static void PrintCastlePoints(void)
{
    u8 *txt = StringCopy(gStringVar4, COMPOUND_STRING("CP "));

    ConvertIntToDecimalStringN(txt, FRONTIER_SAVE.castlePoints[GetMode()], STR_CONV_MODE_RIGHT_ALIGN, 4);
    FillWindowPixelBuffer(sPointsWindowId, PIXEL_FILL(1));
    AddTextPrinterParameterized(sPointsWindowId, FONT_NORMAL, gStringVar4, 8, 1, TEXT_SKIP_DRAW, NULL);
    CopyWindowToVram(sPointsWindowId, COPYWIN_FULL);
}

void SinnohFrontier_ShowCastlePoints(void)
{
    sPointsWindowId = AddWindow(&sPointsWindowTemplate);
    LoadMessageBoxAndBorderGfx();
    DrawStdWindowFrame(sPointsWindowId, FALSE);
    PutWindowTilemap(sPointsWindowId);
    PrintCastlePoints();
}

void SinnohFrontier_HideCastlePoints(void)
{
    ClearStdWindowAndFrameToTransparent(sPointsWindowId, TRUE);
    RemoveWindow(sPointsWindowId);
}

static void PushChoice(const u8 *text, u32 cost, u32 id)
{
    struct ListMenuItem item;
    u8 *name = Alloc(32);
    u8 *end = StringCopy(name, text);

    if (cost != 0)
    {
        end = StringCopy(end, COMPOUND_STRING("{CLEAR_TO 98}"));
        end = ConvertIntToDecimalStringN(end, cost, STR_CONV_MODE_RIGHT_ALIGN, 3);
        StringCopy(end, COMPOUND_STRING(" CP"));
    }
    item.name = name;
    item.id = id;
    MultichoiceDynamic_PushElement(item);
}

static void PushRentals(const struct CastleRental *rentals, u32 count)
{
    u32 rank = FRONTIER_SAVE.castleRanks[GetMode()][CASTLE_RANK_RENTAL];

    for (u32 i = 0; i < count; i++)
    {
        if (rentals[i].rank <= rank)
            PushChoice(GetItemName(rentals[i].item), rentals[i].cost, i);
    }
}

static void PushRankUp(const u8 *text, u32 service, u32 id)
{
    u32 rank = FRONTIER_SAVE.castleRanks[GetMode()][service];

    if (rank < CASTLE_MAX_RANK)
        PushChoice(text, sCastleRankCosts[service][rank], id);
}

// Pushes the choices of the menu in VAR_0x8004, for the next dynmultistack
void SinnohFrontier_PushCastleMenu(void)
{
    u8 *ranks = FRONTIER_SAVE.castleRanks[GetMode()];

    switch (gSpecialVar_0x8004)
    {
    case CASTLE_MENU_MAIN:
        PushChoice(COMPOUND_STRING("BATTLE"), 0, CASTLE_CHOICE_BATTLE);
        PushChoice(COMPOUND_STRING("SELF"), 0, CASTLE_CHOICE_SELF);
        PushChoice(COMPOUND_STRING("OPPONENT"), 0, CASTLE_CHOICE_OPPONENT);
        if (GetRound() >= CASTLE_PASS_ROUND && TRAINER_BATTLE_PARAM.opponentA != TRAINER_FRONTIER_BRAIN)
            PushChoice(COMPOUND_STRING("PASS"), 0, CASTLE_CHOICE_PASS);
        PushChoice(COMPOUND_STRING("REST"), 0, CASTLE_CHOICE_REST);
        PushChoice(COMPOUND_STRING("RETIRE"), 0, CASTLE_CHOICE_RETIRE);
        break;
    case CASTLE_MENU_SELF:
        PushChoice(COMPOUND_STRING("RESTORE HP"), 10, CASTLE_CHOICE_HEAL_HP);
        if (ranks[CASTLE_RANK_HEAL] >= 1)
            PushChoice(COMPOUND_STRING("RESTORE PP"), 8, CASTLE_CHOICE_HEAL_PP);
        if (ranks[CASTLE_RANK_HEAL] >= 2)
            PushChoice(COMPOUND_STRING("RESTORE ALL"), 12, CASTLE_CHOICE_HEAL_ALL);
        PushChoice(COMPOUND_STRING("RENT A BERRY"), 0, CASTLE_CHOICE_BERRIES);
        if (ranks[CASTLE_RANK_RENTAL] >= 1)
            PushChoice(COMPOUND_STRING("RENT AN ITEM"), 0, CASTLE_CHOICE_ITEMS);
        PushRankUp(COMPOUND_STRING("HEALING RANK UP"), CASTLE_RANK_HEAL, CASTLE_CHOICE_RANK_HEAL);
        PushRankUp(COMPOUND_STRING("RENTAL RANK UP"), CASTLE_RANK_RENTAL, CASTLE_CHOICE_RANK_RENTAL);
        break;
    case CASTLE_MENU_OPPONENT:
        PushChoice(COMPOUND_STRING("IDENTITY"), sState.castleIdentityChecked ? 0 : 1, CASTLE_CHOICE_IDENTITY);
        if (sState.castleLevelDelta == 0)
        {
            PushChoice(COMPOUND_STRING("LEVEL +5"), 1, CASTLE_CHOICE_LEVEL_UP);
            PushChoice(COMPOUND_STRING("LEVEL -5"), 15, CASTLE_CHOICE_LEVEL_DOWN);
        }
        if (ranks[CASTLE_RANK_CHECK] >= 1)
            PushChoice(COMPOUND_STRING("CHECK STATS"), 2, CASTLE_CHOICE_STATS);
        if (ranks[CASTLE_RANK_CHECK] >= 2)
            PushChoice(COMPOUND_STRING("CHECK MOVES"), 5, CASTLE_CHOICE_MOVES);
        PushRankUp(COMPOUND_STRING("CHECK RANK UP"), CASTLE_RANK_CHECK, CASTLE_CHOICE_RANK_CHECK);
        break;
    case CASTLE_MENU_BERRIES:
        PushRentals(sCastleBerries, ARRAY_COUNT(sCastleBerries));
        break;
    case CASTLE_MENU_ITEMS:
        PushRentals(sCastleItems, ARRAY_COUNT(sCastleItems));
        break;
    }
}

static bool32 TrySpendCastlePoints(u32 cost)
{
    if (FRONTIER_SAVE.castlePoints[GetMode()] < cost)
    {
        gSpecialVar_Result = CASTLE_BUY_NOT_ENOUGH;
        return FALSE;
    }
    AddCastlePoints(-cost);
    gSpecialVar_Result = CASTLE_BUY_OK;
    return TRUE;
}

static bool32 HasFullPP(struct Pokemon *mon)
{
    for (u32 i = 0; i < MAX_MON_MOVES; i++)
    {
        enum Move move = GetMonData(mon, MON_DATA_MOVE1 + i);
        u32 bonuses = GetMonData(mon, MON_DATA_PP_BONUSES);
        if (move != MOVE_NONE && GetMonData(mon, MON_DATA_PP1 + i) < CalculatePPWithBonus(move, bonuses, i))
            return FALSE;
    }
    return TRUE;
}

void SinnohFrontier_CastlePass(void)
{
    TrySpendCastlePoints(CASTLE_PASS_COST);
}

// Heals the Pokémon in the slot VAR_0x8004, VAR_0x8006 is the choice made in the menu
void SinnohFrontier_CastleHeal(void)
{
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004];
    u32 hp = GetMonData(mon, MON_DATA_MAX_HP);
    u32 status = STATUS1_NONE;
    bool32 healHP = gSpecialVar_0x8006 != CASTLE_CHOICE_HEAL_PP;
    bool32 healPP = gSpecialVar_0x8006 != CASTLE_CHOICE_HEAL_HP;
    bool32 needsHP = GetMonData(mon, MON_DATA_HP) != hp || GetMonData(mon, MON_DATA_STATUS) != STATUS1_NONE;
    bool32 needsPP = !HasFullPP(mon);
    u32 cost;

    GetMonNickname(mon, gStringVar1);
    if (!((healHP && needsHP) || (healPP && needsPP)))
    {
        gSpecialVar_Result = CASTLE_BUY_NO_EFFECT;
        return;
    }

    if (healHP && healPP)
        cost = 12;
    else if (healHP)
        cost = 10;
    else
        cost = 8;
    if (!TrySpendCastlePoints(cost))
        return;

    if (healHP)
    {
        SetMonData(mon, MON_DATA_HP, &hp);
        SetMonData(mon, MON_DATA_STATUS, &status);
    }
    if (healPP)
        MonRestorePP(mon);
    SaveCastleMons();
}

// Gives to the Pokémon in the slot VAR_0x8004 the item with the index VAR_0x8007 of the menu VAR_0x8006
void SinnohFrontier_CastleRent(void)
{
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004];
    const struct CastleRental *rental = gSpecialVar_0x8006 == CASTLE_MENU_BERRIES ? &sCastleBerries[gSpecialVar_0x8007] : &sCastleItems[gSpecialVar_0x8007];

    GetMonNickname(mon, gStringVar1);
    CopyItemName(rental->item, gStringVar2);
    if (GetMonData(mon, MON_DATA_HELD_ITEM) == rental->item)
    {
        gSpecialVar_Result = CASTLE_BUY_NO_EFFECT;
        return;
    }
    if (TrySpendCastlePoints(rental->cost))
    {
        SetMonData(mon, MON_DATA_HELD_ITEM, &rental->item);
        SaveCastleMons();
    }
}

// VAR_0x8006 is the choice made in the menu
void SinnohFrontier_CastleRankUp(void)
{
    u32 service;
    u8 *rank;

    switch (gSpecialVar_0x8006)
    {
    case CASTLE_CHOICE_RANK_HEAL:
        service = CASTLE_RANK_HEAL;
        break;
    case CASTLE_CHOICE_RANK_RENTAL:
        service = CASTLE_RANK_RENTAL;
        break;
    default:
        service = CASTLE_RANK_CHECK;
        break;
    }

    rank = &FRONTIER_SAVE.castleRanks[GetMode()][service];
    if (*rank >= CASTLE_MAX_RANK)
        gSpecialVar_Result = CASTLE_BUY_NO_EFFECT;
    else if (TrySpendCastlePoints(sCastleRankCosts[service][*rank]))
        (*rank)++;
}

static u8 *AppendLabelAndNumber(u8 *dest, const u8 *label, u32 number)
{
    dest = StringCopy(dest, label);
    return ConvertIntToDecimalStringN(dest, number, STR_CONV_MODE_LEFT_ALIGN, 3);
}

// Checks or changes the opponent's Pokémon, VAR_0x8006 is the choice made in the menu.
// The text to show is in gStringVar4.
void SinnohFrontier_CastleCheckOpponent(void)
{
    static const u8 sCosts[] =
    {
        [CASTLE_CHOICE_IDENTITY - CASTLE_CHOICE_IDENTITY] = 1,
        [CASTLE_CHOICE_LEVEL_UP - CASTLE_CHOICE_IDENTITY] = 1,
        [CASTLE_CHOICE_LEVEL_DOWN - CASTLE_CHOICE_IDENTITY] = 15,
        [CASTLE_CHOICE_STATS - CASTLE_CHOICE_IDENTITY] = 2,
        [CASTLE_CHOICE_MOVES - CASTLE_CHOICE_IDENTITY] = 5,
    };
    u32 choice = gSpecialVar_0x8006;
    u32 cost = sCosts[choice - CASTLE_CHOICE_IDENTITY];
    struct Pokemon *party = gParties[B_TRAINER_OPPONENT_A];
    u8 *text = gStringVar4;

    if (choice == CASTLE_CHOICE_IDENTITY && sState.castleIdentityChecked)
        cost = 0;
    if ((choice == CASTLE_CHOICE_STATS || choice == CASTLE_CHOICE_MOVES) && !sState.castleIdentityChecked)
    {
        gSpecialVar_Result = CASTLE_BUY_NEED_IDENTITY;
        return;
    }
    if (!TrySpendCastlePoints(cost))
        return;

    if (choice == CASTLE_CHOICE_LEVEL_UP || choice == CASTLE_CHOICE_LEVEL_DOWN)
    {
        sState.castleLevelDelta = choice;
        for (u32 i = 0; i < FRONTIER_PARTY_SIZE; i++)
        {
            u32 level = GetMonData(&party[i], MON_DATA_LEVEL);
            SetMonLevel(&party[i], choice == CASTLE_CHOICE_LEVEL_UP ? level + 5 : level - 5);
        }
        ConvertIntToDecimalStringN(gStringVar1, GetMonData(&party[0], MON_DATA_LEVEL), STR_CONV_MODE_LEFT_ALIGN, 2);
        StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("The opponent's POKéMON are now at\nLv. {STR_VAR_1}."));
        return;
    }

    if (choice == CASTLE_CHOICE_IDENTITY)
        sState.castleIdentityChecked = TRUE;

    for (u32 i = 0; i < FRONTIER_PARTY_SIZE; i++)
    {
        if (i != 0)
            text = StringCopy(text, choice == CASTLE_CHOICE_IDENTITY && i == 1 ? COMPOUND_STRING("\n") : COMPOUND_STRING("\p"));
        text = StringCopy(text, GetSpeciesName(GetMonData(&party[i], MON_DATA_SPECIES)));
        switch (choice)
        {
        case CASTLE_CHOICE_IDENTITY:
            text = AppendLabelAndNumber(text, COMPOUND_STRING("  Lv. "), GetMonData(&party[i], MON_DATA_LEVEL));
            break;
        case CASTLE_CHOICE_STATS:
            text = AppendLabelAndNumber(text, COMPOUND_STRING("  HP "), GetMonData(&party[i], MON_DATA_MAX_HP));
            text = AppendLabelAndNumber(text, COMPOUND_STRING("  ATK "), GetMonData(&party[i], MON_DATA_ATK));
            text = AppendLabelAndNumber(text, COMPOUND_STRING("\nDEF "), GetMonData(&party[i], MON_DATA_DEF));
            text = AppendLabelAndNumber(text, COMPOUND_STRING("  SP.A "), GetMonData(&party[i], MON_DATA_SPATK));
            text = AppendLabelAndNumber(text, COMPOUND_STRING("  SP.D "), GetMonData(&party[i], MON_DATA_SPDEF));
            text = AppendLabelAndNumber(text, COMPOUND_STRING("  SPD "), GetMonData(&party[i], MON_DATA_SPEED));
            break;
        case CASTLE_CHOICE_MOVES:
            for (u32 j = 0; j < MAX_MON_MOVES; j++)
            {
                static const u8 *const sSeparators[] = {COMPOUND_STRING(":\n"), COMPOUND_STRING(", "), COMPOUND_STRING(",\l"), COMPOUND_STRING(", ")};
                enum Move move = GetMonData(&party[i], MON_DATA_MOVE1 + j);
                if (move == MOVE_NONE)
                    continue;
                text = StringCopy(text, sSeparators[j]);
                text = StringCopy(text, GetMoveName(move));
            }
            break;
        }
    }
}

// Boards of the Battle Hall and of the Battle Arcade

static void GetBoardCell(u32 index, struct BoardCell *cell)
{
    cell->text = NULL;
    cell->showRank = FALSE;
    if (index >= sState.cellsCount)
    {
        cell->color = 1;
        return;
    }

    if (GetFacility() == FRONTIER_FACILITY_ARCADE)
    {
        cell->text = sArcadeEffects[sState.board[index]].name;
        cell->color = sArcadeCategoryColors[sArcadeEffects[sState.board[index]].category];
    }
    else
    {
        u32 rank = FRONTIER_SAVE.hallRanks[GetMode()][index];
        cell->text = gTypesInfo[sHallBoardTypes[index]].name;
        cell->showRank = TRUE;
        cell->rank = min(rank + 1, HALL_MAX_RANK);
        cell->color = rank >= HALL_MAX_RANK ? 5 : (rank != 0 ? 7 : 9);
    }
}

static void DrawBoardCell(u32 index, bool32 selected)
{
    struct BoardCell cell;
    u32 height = BOARD_HEIGHT / sState.rows;
    u32 x = (index % BOARD_COLUMNS) * BOARD_CELL_WIDTH;
    u32 y = (index / BOARD_COLUMNS) * height;
    u8 color[3];

    GetBoardCell(index, &cell);
    FillWindowPixelRect(sState.windowId, PIXEL_FILL(selected ? 4 : 1), x, y, BOARD_CELL_WIDTH, height);
    if (cell.text == NULL)
        return;
    FillWindowPixelRect(sState.windowId, PIXEL_FILL(selected ? 1 : 3), x + 2, y + 2, BOARD_CELL_WIDTH - 4, height - 4);
    FillWindowPixelRect(sState.windowId, PIXEL_FILL(cell.color), x + 3, y + 3, BOARD_CELL_WIDTH - 6, height - 6);

    color[0] = TEXT_COLOR_TRANSPARENT;
    color[1] = TEXT_COLOR_DARK_GRAY;
    color[2] = TEXT_COLOR_LIGHT_GRAY;
    y += (height - 13) / 2;
    if (cell.showRank)
    {
        u8 text[4];
        u32 width;

        ConvertIntToDecimalStringN(text, cell.rank, STR_CONV_MODE_LEFT_ALIGN, 2);
        width = GetStringWidth(FONT_SMALL_NARROW, text, 0);
        AddTextPrinterParameterized4(sState.windowId, FONT_SMALL_NARROW, x + 5, y, 0, 0, color, TEXT_SKIP_DRAW, cell.text);
        AddTextPrinterParameterized4(sState.windowId, FONT_SMALL_NARROW, x + BOARD_CELL_WIDTH - 5 - width, y, 0, 0, color, TEXT_SKIP_DRAW, text);
    }
    else
    {
        u32 width = GetStringWidth(FONT_SMALL_NARROW, cell.text, 0);
        AddTextPrinterParameterized4(sState.windowId, FONT_SMALL_NARROW, x + (BOARD_CELL_WIDTH - width) / 2, y, 0, 0, color, TEXT_SKIP_DRAW, cell.text);
    }
}

static void ShowBoard(u32 cellsCount, u32 rows)
{
    sState.cellsCount = cellsCount;
    sState.rows = rows;
    sState.windowId = AddWindow(&sBoardWindowTemplate);
    LoadMessageBoxAndBorderGfx();
    DrawStdWindowFrame(sState.windowId, FALSE);
    PutWindowTilemap(sState.windowId);
    for (u32 i = 0; i < rows * BOARD_COLUMNS; i++)
        DrawBoardCell(i, i == sState.cursor);
    CopyWindowToVram(sState.windowId, COPYWIN_FULL);
}

static void MoveBoardCursor(u32 cursor)
{
    DrawBoardCell(sState.cursor, FALSE);
    sState.cursor = cursor;
    DrawBoardCell(sState.cursor, TRUE);
    CopyWindowToVram(sState.windowId, COPYWIN_GFX);
}

static void CloseBoard(u8 taskId)
{
    ClearStdWindowAndFrameToTransparent(sState.windowId, TRUE);
    RemoveWindow(sState.windowId);
    DestroyTask(taskId);
    ScriptContext_Enable();
}

// The script has to wait with waitstate. Returns FALSE if the player pressed the B button.
// The name of the type is buffered to gStringVar1, the rank to gStringVar2.
void SinnohFrontier_ChooseHallType(void)
{
    sState.cursor = sState.hallType;
    ShowBoard(HALL_BOARD_SIZE, BOARD_MAX_ROWS);
    CreateTask(Task_HallBoard, 8);
}

static void Task_HallBoard(u8 taskId)
{
    u32 cursor = sState.cursor;

    if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        sState.hallType = cursor;
        StringCopy(gStringVar1, gTypesInfo[sHallBoardTypes[cursor]].name);
        ConvertIntToDecimalStringN(gStringVar2, min(FRONTIER_SAVE.hallRanks[GetMode()][cursor] + 1, HALL_MAX_RANK), STR_CONV_MODE_LEFT_ALIGN, 2);
        gSpecialVar_Result = TRUE;
        CloseBoard(taskId);
        return;
    }
    if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        gSpecialVar_Result = FALSE;
        CloseBoard(taskId);
        return;
    }

    if (JOY_REPEAT(DPAD_LEFT))
        cursor = cursor == 0 ? HALL_BOARD_SIZE - 1 : cursor - 1;
    else if (JOY_REPEAT(DPAD_RIGHT))
        cursor = cursor == HALL_BOARD_SIZE - 1 ? 0 : cursor + 1;
    else if (JOY_REPEAT(DPAD_UP) && cursor >= BOARD_COLUMNS)
        cursor -= BOARD_COLUMNS;
    else if (JOY_REPEAT(DPAD_DOWN))
        cursor = min(cursor + BOARD_COLUMNS, HALL_BOARD_SIZE - 1);

    if (cursor != sState.cursor)
    {
        PlaySE(SE_SELECT);
        MoveBoardCursor(cursor);
    }
}

static void FillArcadeBoard(void)
{
    u32 round = min(GetRound(), 6);
    u32 battle = BATTLE_FRONTIER.curChallengeBattleNum;
    u32 tier;

    for (tier = 0; tier < ARRAY_COUNT(sArcadePerformanceThresholds); tier++)
    {
        if (FRONTIER_SAVE.arcadePerformance >= sArcadePerformanceThresholds[tier])
            break;
    }

    for (u32 i = 0; i < ARCADE_BOARD_SIZE; i++)
    {
        u32 random = RandomUniform(RNG_NONE, 0, 99);
        u32 category;
        u8 effects[ARCADE_EFFECT_COUNT];
        u32 count = 0;

        for (category = 0; category < ARCADE_CATEGORY_COUNT - 1; category++)
        {
            if (random < sArcadeCategoryWeights[tier][category])
                break;
            random -= sArcadeCategoryWeights[tier][category];
        }
        for (u32 j = 0; j < ARCADE_EFFECT_COUNT; j++)
        {
            if (sArcadeEffects[j].category == category && (sArcadeEffects[j].rounds >> round) & 1 && (sArcadeEffects[j].battles >> battle) & 1)
                effects[count++] = j;
        }
        sState.board[i] = effects[RandomUniform(RNG_NONE, 0, count - 1)];
    }
}

#define tTimer data[0]
#define tBlinks data[1]

// The script has to wait with waitstate. The chosen effect is applied and returned,
// and its description is in gStringVar4.
void SinnohFrontier_PlayArcadeBoard(void)
{
    FillArcadeBoard();
    sState.cursor = 0;
    ShowBoard(ARCADE_BOARD_SIZE, ARCADE_BOARD_SIZE / BOARD_COLUMNS);
    CreateTask(Task_ArcadeBoard, 8);
}

static bool32 CanGetStatus(struct Pokemon *mon, u32 status)
{
    enum Species species = GetMonData(mon, MON_DATA_SPECIES);
    enum Type type1 = gSpeciesInfo[species].types[0];
    enum Type type2 = gSpeciesInfo[species].types[1];
    enum Ability ability = GetMonAbility(mon);

    switch (status)
    {
    case STATUS1_POISON:
        return type1 != TYPE_POISON && type2 != TYPE_POISON && type1 != TYPE_STEEL && type2 != TYPE_STEEL && ability != ABILITY_IMMUNITY;
    case STATUS1_BURN:
        return type1 != TYPE_FIRE && type2 != TYPE_FIRE && ability != ABILITY_WATER_VEIL;
    case STATUS1_PARALYSIS:
        // As in Platinum, Ground types are not affected by the board
        return type1 != TYPE_GROUND && type2 != TYPE_GROUND && ability != ABILITY_LIMBER;
    case STATUS1_FREEZE:
        return type1 != TYPE_ICE && type2 != TYPE_ICE && ability != ABILITY_MAGMA_ARMOR;
    default: // Sleep
        return ability != ABILITY_INSOMNIA && ability != ABILITY_VITAL_SPIRIT;
    }
}

static void SetPartyStatus(struct Pokemon *party, u32 status, bool32 onlyOne)
{
    u32 first = RandomUniform(RNG_NONE, 0, FRONTIER_PARTY_SIZE - 1);

    for (u32 i = 0; i < FRONTIER_PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &party[(first + i) % FRONTIER_PARTY_SIZE];
        if (!CanGetStatus(mon, status == STATUS1_SLEEP_TURN(3) ? STATUS1_SLEEP : status))
            continue;
        SetMonData(mon, MON_DATA_STATUS, &status);
        if (onlyOne)
            return;
    }
}

static enum Item GetArcadeItem(bool32 isBerry)
{
    u32 round = GetRound();

    if (round < 3)
        return isBerry ? sArcadeBerries1[Random() % ARRAY_COUNT(sArcadeBerries1)] : sArcadeItems1[Random() % ARRAY_COUNT(sArcadeItems1)];
    else if (round < 6)
        return isBerry ? sArcadeBerries2[Random() % ARRAY_COUNT(sArcadeBerries2)] : sArcadeItems2[Random() % ARRAY_COUNT(sArcadeItems2)];
    else
        return isBerry ? sArcadeBerries3[Random() % ARRAY_COUNT(sArcadeBerries3)] : sArcadeItems3[Random() % ARRAY_COUNT(sArcadeItems3)];
}

static void ApplyArcadeEffect(u32 effect)
{
    u32 category = sArcadeEffects[effect].category;
    enum BattleTrainer trainer = category == ARCADE_CATEGORY_ALLY ? B_TRAINER_PLAYER : B_TRAINER_OPPONENT_A;
    struct Pokemon *party = gParties[trainer];
    u32 baseEffect = category == ARCADE_CATEGORY_ALLY ? effect - ARCADE_EFFECT_ALLY_LOWER_HP : effect;

    switch (baseEffect)
    {
    case ARCADE_EFFECT_FOE_LOWER_HP:
        for (u32 i = 0; i < FRONTIER_PARTY_SIZE; i++)
        {
            u32 hp = GetMonData(&party[i], MON_DATA_MAX_HP);
            hp -= hp / 5;
            SetMonData(&party[i], MON_DATA_HP, &hp);
        }
        break;
    case ARCADE_EFFECT_FOE_POISON:
        SetPartyStatus(party, STATUS1_POISON, FALSE);
        break;
    case ARCADE_EFFECT_FOE_PARALYZE:
        SetPartyStatus(party, STATUS1_PARALYSIS, FALSE);
        break;
    case ARCADE_EFFECT_FOE_BURN:
        SetPartyStatus(party, STATUS1_BURN, FALSE);
        break;
    case ARCADE_EFFECT_FOE_SLEEP:
        SetPartyStatus(party, STATUS1_SLEEP_TURN(3), TRUE);
        break;
    case ARCADE_EFFECT_FOE_FREEZE:
        SetPartyStatus(party, STATUS1_FREEZE, TRUE);
        break;
    case ARCADE_EFFECT_FOE_BERRY:
    case ARCADE_EFFECT_FOE_ITEM:
    {
        enum Item item = GetArcadeItem(baseEffect == ARCADE_EFFECT_FOE_BERRY);
        SetPartyHeldItem(trainer, item);
        CopyItemName(item, gStringVar1);
        break;
    }
    case ARCADE_EFFECT_FOE_LEVEL_UP:
        for (u32 i = 0; i < FRONTIER_PARTY_SIZE; i++)
            SetMonLevel(&party[i], GetMonData(&party[i], MON_DATA_LEVEL) + 3);
        break;
    case ARCADE_EFFECT_SUN:
        gStartingStatuses.weatherSun = TRUE;
        break;
    case ARCADE_EFFECT_RAIN:
        gStartingStatuses.weatherRain = TRUE;
        break;
    case ARCADE_EFFECT_SANDSTORM:
        gStartingStatuses.weatherSandstorm = TRUE;
        break;
    case ARCADE_EFFECT_HAIL:
        gStartingStatuses.weatherHail = TRUE;
        break;
    case ARCADE_EFFECT_FOG:
        gStartingStatuses.weatherFog = TRUE;
        break;
    case ARCADE_EFFECT_TRICK_ROOM:
        gStartingStatuses.trickRoom = TRUE;
        break;
    case ARCADE_EFFECT_SPEED_UP:
        sState.arcadeSpeed = min(sState.arcadeSpeed + 1, ARCADE_SPEED_COUNT - 1);
        break;
    case ARCADE_EFFECT_SLOW_DOWN:
        if (sState.arcadeSpeed != 0)
            sState.arcadeSpeed--;
        break;
    case ARCADE_EFFECT_RANDOM_CURSOR:
        sState.arcadeRandomCursor = TRUE;
        break;
    case ARCADE_EFFECT_SWAP:
        for (u32 i = 0; i < FRONTIER_PARTY_SIZE; i++)
        {
            struct Pokemon temp = gParties[B_TRAINER_PLAYER][i];
            gParties[B_TRAINER_PLAYER][i] = gParties[B_TRAINER_OPPONENT_A][i];
            gParties[B_TRAINER_OPPONENT_A][i] = temp;
        }
        break;
    case ARCADE_EFFECT_GET_1_BP:
        AwardBattlePoints(1);
        break;
    case ARCADE_EFFECT_GET_3_BP:
        AwardBattlePoints(3);
        break;
    }
}

static void Task_ArcadeBoard(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    u32 effect;

    if (tBlinks != 0)
    {
        if (++tTimer < 8)
            return;
        tTimer = 0;
        DrawBoardCell(sState.cursor, tBlinks & 1);
        CopyWindowToVram(sState.windowId, COPYWIN_GFX);
        if (++tBlinks < 9)
            return;

        effect = sState.board[sState.cursor];
        sState.arcadeEffect = effect;
        sState.arcadeRandomCursor = FALSE;
        ApplyArcadeEffect(effect);
        StringExpandPlaceholders(gStringVar4, sArcadeEffects[effect].description);
        gSpecialVar_Result = effect;
        CloseBoard(taskId);
        return;
    }

    if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_PIN);
        tBlinks = 1;
        tTimer = 0;
        return;
    }

    if (++tTimer >= sArcadeSpeeds[sState.arcadeSpeed])
    {
        tTimer = 0;
        PlaySE(SE_BALL_TRAY_BALL);
        if (sState.arcadeRandomCursor)
            MoveBoardCursor((sState.cursor + RandomUniform(RNG_NONE, 1, ARCADE_BOARD_SIZE - 1)) % ARCADE_BOARD_SIZE);
        else
            MoveBoardCursor((sState.cursor + 1) % ARCADE_BOARD_SIZE);
    }
}

#undef tTimer
#undef tBlinks

// Records

static void PrintRecord(u8 windowId, u32 y, const u8 *label, const u8 *suffix, u32 value)
{
    u8 text[16];
    u32 width;

    StringCopy(ConvertIntToDecimalStringN(text, value, STR_CONV_MODE_RIGHT_ALIGN, 4), suffix);
    width = GetStringWidth(FONT_NORMAL, text, 0);
    AddTextPrinterParameterized(windowId, FONT_NORMAL, label, 8, y, TEXT_SKIP_DRAW, NULL);
    AddTextPrinterParameterized(windowId, FONT_NORMAL, text, 200 - width, y, TEXT_SKIP_DRAW, NULL);
}

static u32 GetHallTotalRecord(void)
{
    u32 total = 0;

    for (u32 i = 0; i < ARRAY_COUNT(FRONTIER_SAVE.hallRecords); i++)
        total += FRONTIER_SAVE.hallRecords[i];
    return total;
}

// Shows the records of the facility in VAR_FRONTIER_FACILITY
void SinnohFrontier_ShowRecords(void)
{
    static const u8 *const sNames[] =
    {
        COMPOUND_STRING("BATTLE CASTLE"),
        COMPOUND_STRING("BATTLE HALL"),
        COMPOUND_STRING("BATTLE ARCADE"),
    };
    static const u8 sWins[] = _(" wins");
    u32 facility = GetFacilityIndex();
    u32 x;
    u8 windowId = AddWindow(&sRecordsWindowTemplate);

    sState.windowId = windowId;
    LoadMessageBoxAndBorderGfx();
    DrawStdWindowFrame(windowId, FALSE);
    FillWindowPixelBuffer(windowId, PIXEL_FILL(1));
    x = GetStringCenterAlignXOffset(FONT_NORMAL, sNames[facility], 208);
    AddTextPrinterParameterized(windowId, FONT_NORMAL, sNames[facility], x, 1, TEXT_SKIP_DRAW, NULL);
    PrintRecord(windowId, 20, COMPOUND_STRING("SINGLE BATTLE streak"), sWins, FRONTIER_SAVE.winStreaks[facility][0]);
    PrintRecord(windowId, 34, COMPOUND_STRING("SINGLE BATTLE record"), sWins, FRONTIER_SAVE.recordStreaks[facility][0]);
    PrintRecord(windowId, 50, COMPOUND_STRING("DOUBLE BATTLE streak"), sWins, FRONTIER_SAVE.winStreaks[facility][1]);
    PrintRecord(windowId, 64, COMPOUND_STRING("DOUBLE BATTLE record"), sWins, FRONTIER_SAVE.recordStreaks[facility][1]);
    if (GetFacility() == FRONTIER_FACILITY_HALL)
        PrintRecord(windowId, 80, COMPOUND_STRING("Total of every species"), sWins, GetHallTotalRecord());
    else if (GetFacility() == FRONTIER_FACILITY_CASTLE)
        PrintRecord(windowId, 80, COMPOUND_STRING("CASTLE POINTS"), COMPOUND_STRING(" CP"), FRONTIER_SAVE.castlePoints[0]);
    PutWindowTilemap(windowId);
    CopyWindowToVram(windowId, COPYWIN_FULL);
}

void SinnohFrontier_HideRecords(void)
{
    ClearStdWindowAndFrameToTransparent(sState.windowId, TRUE);
    RemoveWindow(sState.windowId);
}

// Gives the Battle Points for the total record of the Battle Hall. The total is buffered to gStringVar2,
// the points to gStringVar1. If there is no prize returns 0, with the next total to reach in gStringVar3.
void SinnohFrontier_GiveHallRecordPoints(void)
{
    u32 total = GetHallTotalRecord();
    u32 points = 0;

    while (FRONTIER_SAVE.hallMilestone < ARRAY_COUNT(sHallMilestones) && total >= sHallMilestones[FRONTIER_SAVE.hallMilestone][0])
        points += sHallMilestones[FRONTIER_SAVE.hallMilestone++][1];

    ConvertIntToDecimalStringN(gStringVar2, total, STR_CONV_MODE_LEFT_ALIGN, 5);
    if (FRONTIER_SAVE.hallMilestone < ARRAY_COUNT(sHallMilestones))
        ConvertIntToDecimalStringN(gStringVar3, sHallMilestones[FRONTIER_SAVE.hallMilestone][0], STR_CONV_MODE_LEFT_ALIGN, 5);
    else
        gStringVar3[0] = EOS;
    if (points != 0)
        AwardBattlePoints(points);
    gSpecialVar_Result = points;
}

// EV training

// Buffers the EVs of the Pokémon in the slot VAR_0x8004 to gStringVar4
void SinnohFrontier_BufferEVs(void)
{
    static const struct
    {
        const u8 *label;
        u8 data;
    } sStats[] =
    {
        {COMPOUND_STRING(":\nHP "), MON_DATA_HP_EV},
        {COMPOUND_STRING("  ATTACK "), MON_DATA_ATK_EV},
        {COMPOUND_STRING("  DEFENSE "), MON_DATA_DEF_EV},
        {COMPOUND_STRING("\pSP. ATK "), MON_DATA_SPATK_EV},
        {COMPOUND_STRING("  SP. DEF "), MON_DATA_SPDEF_EV},
        {COMPOUND_STRING("\nSPEED "), MON_DATA_SPEED_EV},
    };
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004];
    u8 *text = gStringVar4;
    u32 total = 0;

    GetMonNickname(mon, gStringVar1);
    text = StringCopy(text, gStringVar1);
    for (u32 i = 0; i < ARRAY_COUNT(sStats); i++)
    {
        u32 ev = GetMonData(mon, sStats[i].data);
        text = AppendLabelAndNumber(text, sStats[i].label, ev);
        total += ev;
    }
    text = AppendLabelAndNumber(text, COMPOUND_STRING("    TOTAL "), total);
    text = StringCopy(text, COMPOUND_STRING("/"));
    ConvertIntToDecimalStringN(text, MAX_TOTAL_EVS, STR_CONV_MODE_LEFT_ALIGN, 3);
}

// Sets to 0 all of the EVs of the Pokémon in the slot VAR_0x8004
void SinnohFrontier_ResetEVs(void)
{
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004];
    u8 ev = 0;

    for (u32 i = 0; i < NUM_STATS; i++)
        SetMonData(mon, MON_DATA_HP_EV + i, &ev);
    CalculateMonStats(mon);
    GetMonNickname(mon, gStringVar1);
}

// Exchange Service Corner, with the prizes of Platinum

struct FrontierPrize
{
    enum Item item;
    u16 cost;
};

static const struct FrontierPrize sPrizeItems[] =
{
    {ITEM_PROTEIN, 1},
    {ITEM_CALCIUM, 1},
    {ITEM_IRON, 1},
    {ITEM_ZINC, 1},
    {ITEM_CARBOS, 1},
    {ITEM_HP_UP, 1},
    {ITEM_POWER_BRACER, 16},
    {ITEM_POWER_BELT, 16},
    {ITEM_POWER_LENS, 16},
    {ITEM_POWER_BAND, 16},
    {ITEM_POWER_ANKLET, 16},
    {ITEM_POWER_WEIGHT, 16},
    {ITEM_TOXIC_ORB, 16},
    {ITEM_FLAME_ORB, 16},
    {ITEM_WHITE_HERB, 32},
    {ITEM_POWER_HERB, 32},
    {ITEM_BRIGHT_POWDER, 48},
    {ITEM_CHOICE_BAND, 48},
    {ITEM_FOCUS_BAND, 48},
    {ITEM_SCOPE_LENS, 48},
    {ITEM_MUSCLE_BAND, 48},
    {ITEM_FOCUS_SASH, 48},
    {ITEM_CHOICE_SCARF, 48},
    {ITEM_RAZOR_CLAW, 48},
    {ITEM_RAZOR_FANG, 48},
    {ITEM_RARE_CANDY, 48},
};

static const struct FrontierPrize sPrizeTMs[] =
{
    {ITEM_TM_TOXIC, 32},
    {ITEM_TM_THUNDER_WAVE, 32},
    {ITEM_TM_WILL_O_WISP, 32},
    {ITEM_TM_ATTRACT, 32},
    {ITEM_TM_AERIAL_ACE, 40},
    {ITEM_TM_BRICK_BREAK, 40},
    {ITEM_TM_BULK_UP, 48},
    {ITEM_TM_CALM_MIND, 48},
    {ITEM_TM_X_SCISSOR, 64},
    {ITEM_TM_SHADOW_BALL, 64},
    {ITEM_TM_ENERGY_BALL, 64},
    {ITEM_TM_SLUDGE_BOMB, 80},
    {ITEM_TM_DRAGON_PULSE, 80},
    {ITEM_TM_STONE_EDGE, 80},
    {ITEM_TM_EARTHQUAKE, 80},
};

// The text of the choices needs memory that is freed by the menu
static void PushPrize(const struct FrontierPrize *prize, u32 id)
{
    struct ListMenuItem item;
    u8 *name = Alloc(40);
    u8 *end = StringCopy(name, GetItemName(prize->item));

    if (gItemsInfo[prize->item].pocket == POCKET_TM_HM)
    {
        end = StringCopy(end, COMPOUND_STRING(" "));
        end = StringCopy(end, GetMoveName(GetItemTMHMMoveId(prize->item)));
    }
    end = StringCopy(end, COMPOUND_STRING("{CLEAR_TO 100}"));
    end = ConvertIntToDecimalStringN(end, prize->cost, STR_CONV_MODE_RIGHT_ALIGN, 2);
    item.name = name;
    item.id = id;
    MultichoiceDynamic_PushElement(item);
}

// Pushes the prizes of the list VAR_0x8004, for the next dynmultistack
void SinnohFrontier_PushPrizes(void)
{
    const struct FrontierPrize *prizes = sPrizeItems;
    u32 count = ARRAY_COUNT(sPrizeItems);

    if (gSpecialVar_0x8004 == FRONTIER_PRIZES_TMS)
    {
        prizes = sPrizeTMs;
        count = ARRAY_COUNT(sPrizeTMs);
    }
    for (u32 i = 0; i < count; i++)
        PushPrize(&prizes[i], i);
}

// Gets the prize VAR_0x8005 of the list VAR_0x8004: the item is saved in VAR_0x8005, its cost in VAR_0x8006,
// and the question to ask before the exchange in gStringVar4
void SinnohFrontier_BufferPrize(void)
{
    const struct FrontierPrize *prize = &sPrizeItems[gSpecialVar_0x8005];

    if (gSpecialVar_0x8004 == FRONTIER_PRIZES_TMS)
        prize = &sPrizeTMs[gSpecialVar_0x8005];

    StringCopy(gStringVar1, GetItemName(prize->item));
    ConvertIntToDecimalStringN(gStringVar2, prize->cost, STR_CONV_MODE_LEFT_ALIGN, 2);
    StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("The {STR_VAR_1} costs {STR_VAR_2} BP.\nWould you like to exchange them?"));
    gSpecialVar_0x8005 = prize->item;
    gSpecialVar_0x8006 = prize->cost;
}
