#include "global.h"
#include "battle.h"
#include "battle_scripts.h"
#include "random.h"
#include "safari_zone.h"
#include "sound.h"

#include "constants/songs.h"

static const u8 *const sSafariControllerMenuString[] = {
    [SAFARI_ACTIONS_RSE] = gText_SafariZoneMenu,
    [SAFARI_ACTIONS_FRLG] = gText_SafariZoneMenuFrlg,
};

const u8 *GetSafariControllerMenu(void)
{
    return sSafariControllerMenuString[GetSafariActions()];
}

static const u8 sSafariControllerActions[][4] = {
    [SAFARI_ACTIONS_RSE] = {
        B_ACTION_SAFARI_BALL,
        B_ACTION_SAFARI_POKEBLOCK,
        B_ACTION_SAFARI_GO_NEAR,
        B_ACTION_SAFARI_RUN,
    },
    [SAFARI_ACTIONS_FRLG] = {
        B_ACTION_SAFARI_BALL,
        B_ACTION_SAFARI_BAIT,
        B_ACTION_SAFARI_ROCK,
        B_ACTION_SAFARI_RUN,
    }
};

const u8 *GetSafariControllerActions(void)
{
    return sSafariControllerActions[GetSafariActions()];
}

u32 GetInitialSafariCatchFactor(void)
{
    return gSpeciesInfo[GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_SPECIES)].catchRate * 100 / 1275;
}

static const u8 sPkblToEscapeFactor[][3] = {
    {
        [B_MSG_MON_CURIOUS]    = 0,
        [B_MSG_MON_ENTHRALLED] = 0,
        [B_MSG_MON_IGNORED]    = 0
    },{
        [B_MSG_MON_CURIOUS]    = 3,
        [B_MSG_MON_ENTHRALLED] = 5,
        [B_MSG_MON_IGNORED]    = 0
    },{
        [B_MSG_MON_CURIOUS]    = 2,
        [B_MSG_MON_ENTHRALLED] = 3,
        [B_MSG_MON_IGNORED]    = 0
    },{
        [B_MSG_MON_CURIOUS]    = 1,
        [B_MSG_MON_ENTHRALLED] = 2,
        [B_MSG_MON_IGNORED]    = 0
    },{
        [B_MSG_MON_CURIOUS]    = 1,
        [B_MSG_MON_ENTHRALLED] = 1,
        [B_MSG_MON_IGNORED]    = 0
    }
};
static const u8 sGoNearCounterToCatchFactor[] = {4, 3, 2, 1};
static const u8 sGoNearCounterToEscapeFactor[] = {4, 4, 4, 4};

// SAFARI_ACTIONS_FRLG works as in Platinum: bait makes the Pokémon easier to catch but more likely to flee,
// mud does the opposite. Both go through 13 stages and start from the middle one.
#define safariEscapeStage safariPkblThrowCounter
#define safariCatchStage  safariGoNearCounter
#define SAFARI_STAGE_MAX  12
#define SAFARI_STAGE_MID  6

static const struct { u8 num, den; } sSafariStages[SAFARI_STAGE_MAX + 1] =
{
    {10, 40}, {10, 35}, {10, 30}, {10, 25}, {10, 20}, {10, 15}, {10, 10},
    {15, 10}, {20, 10}, {25, 10}, {30, 10}, {35, 10}, {40, 10},
};

#define SAFARI_DEFAULT_FLEE_RATE 90
static const struct { u16 species; u8 rate; } sSafariFleeRates[] =
{
    {SPECIES_BARBOACH, 120},
    {SPECIES_BIBAREL, 60},
    {SPECIES_CARNIVINE, 60},
    {SPECIES_CARVANHA, 90},
    {SPECIES_CROAGUNK, 150},
    {SPECIES_DRAPION, 60},
    {SPECIES_EXEGGCUTE, 120},
    {SPECIES_GULPIN, 120},
    {SPECIES_GYARADOS, 60},
    {SPECIES_HOOTHOOT, 90},
    {SPECIES_KANGASKHAN, 150},
    {SPECIES_KECLEON, 120},
    {SPECIES_MAGIKARP, 90},
    {SPECIES_NOCTOWL, 60},
    {SPECIES_PARAS, 120},
    {SPECIES_QUAGSIRE, 60},
    {SPECIES_SHROOMISH, 120},
    {SPECIES_SKORUPI, 120},
    {SPECIES_TANGELA, 90},
    {SPECIES_TOXICROAK, 120},
    {SPECIES_TROPIUS, 60},
    {SPECIES_WHISCASH, 0},
    {SPECIES_WOOPER, 120},
    {SPECIES_YANMA, 120},
};

void InitSafariStages(void)
{
    gBattleStruct->safariCatchStage = gBattleStruct->safariEscapeStage = (GetSafariActions() == SAFARI_ACTIONS_FRLG) ? SAFARI_STAGE_MID : 0;
}

// Catch rate of the wild Pokémon in a Safari battle, before the Ball's multiplier.
u32 GetSafariCatchRate(void)
{
    u32 rate;
    if (GetSafariActions() != SAFARI_ACTIONS_FRLG)
        return gBattleStruct->safariCatchFactor * 1275 / 100;
    rate = gSpeciesInfo[GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_SPECIES)].catchRate;
    return rate * sSafariStages[gBattleStruct->safariCatchStage].num / sSafariStages[gBattleStruct->safariCatchStage].den;
}

bool32 SafariMonFlees(void)
{
    u32 i, rate = SAFARI_DEFAULT_FLEE_RATE;
    enum Species species = GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_SPECIES);

    if (GetSafariActions() != SAFARI_ACTIONS_FRLG)
        return (Random() % 100) < gBattleStruct->safariEscapeFactor * 5;
    for (i = 0; i < ARRAY_COUNT(sSafariFleeRates); i++)
    {
        if (sSafariFleeRates[i].species == species)
            rate = sSafariFleeRates[i].rate;
    }
    rate = rate * sSafariStages[gBattleStruct->safariEscapeStage].num / sSafariStages[gBattleStruct->safariEscapeStage].den;
    return Random() % 255 <= rate;
}

// B_ACTION_SAFARI_WATCH_CAREFULLY
void HandleAction_WatchesCarefully(void)
{
    gBattlerAttacker = gBattlerByTurnOrder[gCurrentTurnActionNumber];
    gBattle_BG0_X = 0;
    gBattle_BG0_Y = 0;

    gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_MON_WATCHING;
    gBattlescriptCurrInstr = gBattlescriptsForSafariActions[0];
    gCurrentActionFuncId = B_ACTION_EXEC_SCRIPT;
}

// B_ACTION_SAFARI_BALL
void HandleAction_SafariZoneBallThrow(void)
{
    gBattlerAttacker = gBattlerByTurnOrder[gCurrentTurnActionNumber];
    gBattle_BG0_X = 0;
    gBattle_BG0_Y = 0;
    DecrementSafariBalls();
    gLastUsedItem = ITEM_SAFARI_BALL;
    gBattlescriptCurrInstr = BattleScript_SafariBallThrow;
    gCurrentActionFuncId = B_ACTION_EXEC_SCRIPT;
}

// B_ACTION_SAFARI_POKEBLOCK
void HandleAction_ThrowPokeblock(void)
{
    gBattlerAttacker = gBattlerByTurnOrder[gCurrentTurnActionNumber];
    gBattle_BG0_X = 0;
    gBattle_BG0_Y = 0;

    gBattleCommunication[MULTISTRING_CHOOSER] = gBattleResources->bufferB[gBattlerAttacker][1] - 1;
    gLastUsedItem = gBattleResources->bufferB[gBattlerAttacker][2];

    if (gBattleResults.pokeblockThrows < 255)
        gBattleResults.pokeblockThrows++;
    if (gBattleStruct->safariPkblThrowCounter < 3)
        gBattleStruct->safariPkblThrowCounter++;
    if (gBattleStruct->safariEscapeFactor > 1)
    {
        // If safariEscapeFactor becomes 0, it will stay at 0 instead of jumping back to 1 if it was negative
        // This behavior is crucial to many safari catching strategies developed for RSE over the years and
        // should not be modified by Expansion maintainers
        if (gBattleStruct->safariEscapeFactor < sPkblToEscapeFactor[gBattleStruct->safariPkblThrowCounter][gBattleCommunication[MULTISTRING_CHOOSER]])
            gBattleStruct->safariEscapeFactor = 1;
        else
            gBattleStruct->safariEscapeFactor -= sPkblToEscapeFactor[gBattleStruct->safariPkblThrowCounter][gBattleCommunication[MULTISTRING_CHOOSER]];
    }

    gBattlescriptCurrInstr = gBattlescriptsForSafariActions[2];

    gCurrentActionFuncId = B_ACTION_EXEC_SCRIPT;
}

// B_ACTION_SAFARI_GO_NEAR
void HandleAction_GoNear(void)
{
    gBattlerAttacker = gBattlerByTurnOrder[gCurrentTurnActionNumber];
    gBattle_BG0_X = 0;
    gBattle_BG0_Y = 0;

    gBattleStruct->safariCatchFactor += sGoNearCounterToCatchFactor[gBattleStruct->safariGoNearCounter];
    if (gBattleStruct->safariCatchFactor > 20)
        gBattleStruct->safariCatchFactor = 20;

    gBattleStruct->safariEscapeFactor += sGoNearCounterToEscapeFactor[gBattleStruct->safariGoNearCounter];
    if (gBattleStruct->safariEscapeFactor > 20)
        gBattleStruct->safariEscapeFactor = 20;

    if (gBattleStruct->safariGoNearCounter < 3)
    {
        gBattleStruct->safariGoNearCounter++;
        gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_CREPT_CLOSER;
    }
    else
    {
        gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_CANT_GET_CLOSER;
    }
    gBattlescriptCurrInstr = gBattlescriptsForSafariActions[1];

    gCurrentActionFuncId = B_ACTION_EXEC_SCRIPT;
}

// B_ACTION_SAFARI_BAIT
void HandleAction_ThrowBait(void)
{
    gBattlerAttacker = gBattlerByTurnOrder[gCurrentTurnActionNumber];
    gBattle_BG0_X = 0;
    gBattle_BG0_Y = 0;

    if (gBattleStruct->safariCatchStage < SAFARI_STAGE_MAX)
        gBattleStruct->safariCatchStage++;
    if (Random() % 10 != 0 && gBattleStruct->safariEscapeStage < SAFARI_STAGE_MAX)
        gBattleStruct->safariEscapeStage++;

    gBattlescriptCurrInstr = gBattlescriptsForSafariActions[5];

    gCurrentActionFuncId = B_ACTION_EXEC_SCRIPT;
}

// B_ACTION_SAFARI_ROCK
void HandleAction_ThrowRock(void)
{
    gBattlerAttacker = gBattlerByTurnOrder[gCurrentTurnActionNumber];
    gBattle_BG0_X = 0;
    gBattle_BG0_Y = 0;

    if (gBattleStruct->safariEscapeStage > 0)
        gBattleStruct->safariEscapeStage--;
    if (Random() % 10 != 0 && gBattleStruct->safariCatchStage > 0)
        gBattleStruct->safariCatchStage--;

    gBattlescriptCurrInstr = gBattlescriptsForSafariActions[4];

    gCurrentActionFuncId = B_ACTION_EXEC_SCRIPT;
}

// B_ACTION_SAFARI_RUN
void HandleAction_SafariZoneRun(void)
{
    gBattlerAttacker = gBattlerByTurnOrder[gCurrentTurnActionNumber];
    PlaySE(SE_FLEE);
    gCurrentTurnActionNumber = gBattlersCount;
    gBattleOutcome = B_OUTCOME_RAN;
}

#undef safariEscapeStage
#undef safariCatchStage
