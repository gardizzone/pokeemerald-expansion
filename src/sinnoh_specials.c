#include "global.h"
#include "event_data.h"
#include "pokemon.h"
#include "pokedex.h"
#include "constants/pokedex.h"
#include "constants/vars.h"
#include "random.h"
#include "sinnoh_specials.h"
#include "constants/trainers.h"
#include "constants/items.h"
#include "constants/moves.h"
#include "constants/species.h"
#include "string_util.h"
#include "battle.h"
#include "constants/event_objects.h"
#include "script_pokemon_util.h"
#include "constants/flags.h"
#include "constants/map_groups.h"
#include "pokemon_icon.h"
#include "pokemon_storage_system.h"
#include "event_object_movement.h"
#include "fieldmap.h"
#include "metatile_behavior.h"
#include "wild_encounter.h"
#include "sinnoh_dex_places.h"
#include "roamer.h"
#include "field_specials.h"

// Proyecto Sinnoh: specials propios para eventos de Platino.

static const u16 sRotomForms[] = {
    SPECIES_ROTOM, SPECIES_ROTOM_HEAT, SPECIES_ROTOM_WASH, SPECIES_ROTOM_FROST, SPECIES_ROTOM_FAN, SPECIES_ROTOM_MOW,
};
static const u16 sRotomMoves[] = {
    MOVE_THUNDER_SHOCK, MOVE_OVERHEAT, MOVE_HYDRO_PUMP, MOVE_BLIZZARD, MOVE_AIR_SLASH, MOVE_LEAF_STORM,
};

static s32 FindRotomForm(u16 species)
{
    for (u32 i = 0; i < ARRAY_COUNT(sRotomForms); i++)
        if (sRotomForms[i] == species)
            return i;
    return -1;
}

// VAR_RESULT: TRUE si hay un Rotom (de cualquier forma) en el equipo.
void SinnohPartyHasRotom(void)
{
    gSpecialVar_Result = FALSE;
    for (u32 i = 0; i < gPartiesCount[B_TRAINER_PLAYER]; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        if (!GetMonData(mon, MON_DATA_IS_EGG) && FindRotomForm(GetMonData(mon, MON_DATA_SPECIES)) >= 0)
            gSpecialVar_Result = TRUE;
    }
}

// VAR_0x8004 = forma (0 normal, 1 calor, 2 lavado, 3 frío, 4 ventilador, 5 corte).
// Cambia el primer Rotom del equipo; VAR_RESULT = 0 sin Rotom, 1 cambiado, 2 ya tenía esa forma.
void SinnohRotomAppliance(void)
{
    u32 target = gSpecialVar_0x8004;
    gSpecialVar_Result = 0;
    if (target >= ARRAY_COUNT(sRotomForms))
        return;
    for (u32 i = 0; i < gPartiesCount[B_TRAINER_PLAYER]; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        s32 form;
        if (GetMonData(mon, MON_DATA_IS_EGG))
            continue;
        form = FindRotomForm(GetMonData(mon, MON_DATA_SPECIES));
        if (form < 0)
            continue;
        if ((u32)form == target)
        {
            gSpecialVar_Result = 2;
            return;
        }
        u16 species = sRotomForms[target];
        SetMonData(mon, MON_DATA_SPECIES, &species);
        CalculateMonStats(mon);
        // cambia el movimiento propio de la forma anterior por el de la nueva
        u16 oldMove = sRotomMoves[form], newMove = sRotomMoves[target];
        u32 slot, empty = MAX_MON_MOVES;
        for (slot = 0; slot < MAX_MON_MOVES; slot++)
        {
            u16 move = GetMonData(mon, MON_DATA_MOVE1 + slot);
            if (move == oldMove && form != 0)
                break;
            if (move == MOVE_NONE && empty == MAX_MON_MOVES)
                empty = slot;
        }
        if (target == 0)
        {
            if (slot < MAX_MON_MOVES)
                SetMonMoveSlot(mon, newMove, slot);
        }
        else if (slot < MAX_MON_MOVES)
            SetMonMoveSlot(mon, newMove, slot);
        else if (empty < MAX_MON_MOVES)
            SetMonMoveSlot(mon, newMove, empty);
        else
            SetMonMoveSlot(mon, newMove, 0);
        gSpecialVar_0x8005 = i;
        gSpecialVar_Result = 1;
        return;
    }
}

// VAR_0x8004: 0 = solo fósiles de Sinnoh; 1 = todos. Devuelve el objeto en VAR_RESULT.
void SinnohRandomFossil(void)
{
    static const u16 sSinnoh[] = { ITEM_SKULL_FOSSIL, ITEM_ARMOR_FOSSIL };
    static const u16 sAll[] = { ITEM_SKULL_FOSSIL, ITEM_ARMOR_FOSSIL, ITEM_HELIX_FOSSIL, ITEM_DOME_FOSSIL, ITEM_OLD_AMBER, ITEM_ROOT_FOSSIL, ITEM_CLAW_FOSSIL };
    if (gSpecialVar_0x8004)
        gSpecialVar_Result = sAll[Random() % ARRAY_COUNT(sAll)];
    else
        gSpecialVar_Result = sSinnoh[Random() % ARRAY_COUNT(sSinnoh)];
}

// ---------------------------------------------------------------- Plaza Amistad
// VAR_RESULT = TRUE si el primer Pokémon del equipo (no huevo) puede entrar en la Plaza Amistad.
static const u16 sAmitySpecies[] = {
    SPECIES_PIKACHU, SPECIES_CLEFAIRY, SPECIES_PSYDUCK, SPECIES_TOGEPI, SPECIES_SHROOMISH, SPECIES_SKITTY,
    SPECIES_TORCHIC, SPECIES_PACHIRISU, SPECIES_DRIFLOON, SPECIES_BUNEARY, SPECIES_HAPPINY, SPECIES_JIGGLYPUFF,
    SPECIES_TURTWIG, SPECIES_GROTLE, SPECIES_TORTERRA, SPECIES_CHIMCHAR, SPECIES_MONFERNO, SPECIES_INFERNAPE,
    SPECIES_PIPLUP, SPECIES_PRINPLUP, SPECIES_EMPOLEON,
};
void SinnohLeadMonIsCute(void)
{
    gSpecialVar_Result = FALSE;
    for (u32 i = 0; i < gPartiesCount[B_TRAINER_PLAYER]; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        if (GetMonData(mon, MON_DATA_IS_EGG) || GetMonData(mon, MON_DATA_HP) == 0)
            continue;
        u16 species = GetMonData(mon, MON_DATA_SPECIES);
        for (u32 j = 0; j < ARRAY_COUNT(sAmitySpecies); j++)
            if (sAmitySpecies[j] == species)
                gSpecialVar_Result = TRUE;
        return;
    }
}

// ---------------------------------------------------------------- Gaceta Pokémon de Sosiego
// Elige el Pokémon del día entre los de la Pokédex regional que el jugador ha visto (VAR_0x8004).
void SinnohNewsPressPick(void)
{
    u16 seen[HOENN_DEX_COUNT];
    u32 count = 0;
    for (u32 i = 1; i < HOENN_DEX_COUNT; i++)
    {
        u16 nat = HoennToNationalOrder(i);
        if (GetSetPokedexFlag(nat, FLAG_GET_SEEN))
            seen[count++] = NationalPokedexNumToSpecies(nat);
    }
    if (count == 0)
        gSpecialVar_0x8004 = SPECIES_BIDOOF;
    else
        gSpecialVar_0x8004 = seen[(VarGet(VAR_DAYS) * 7 + 3) % count];
}

// VAR_RESULT = TRUE si hay un VAR_0x8004 en el equipo.
void SinnohPartyHasSpecies(void)
{
    gSpecialVar_Result = FALSE;
    for (u32 i = 0; i < gPartiesCount[B_TRAINER_PLAYER]; i++)
        if (!GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_IS_EGG) && GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_SPECIES) == gSpecialVar_0x8004)
            gSpecialVar_Result = TRUE;
}

// Jardín Trofeo: Pokémon del día (VAR_SN_TROPHY_SPECIES) y su nombre en STR_VAR_1.
static const u16 sTrophyGardenMons[] = {
    SPECIES_PIKACHU, SPECIES_CLEFAIRY, SPECIES_JIGGLYPUFF, SPECIES_MEOWTH, SPECIES_CHANSEY, SPECIES_DITTO,
    SPECIES_EEVEE, SPECIES_PORYGON, SPECIES_PICHU, SPECIES_CLEFFA, SPECIES_IGGLYBUFF, SPECIES_AZURILL,
    SPECIES_PLUSLE, SPECIES_MINUN, SPECIES_CASTFORM, SPECIES_WYNAUT,
};
void SinnohTrophyGardenPick(void)
{
    if (!FlagGet(FLAG_DAILY_SN_TROPHY) || VarGet(VAR_SN_TROPHY_SPECIES) == SPECIES_NONE)
    {
        VarSet(VAR_SN_TROPHY_SPECIES, sTrophyGardenMons[Random() % ARRAY_COUNT(sTrophyGardenMons)]);
        FlagSet(FLAG_DAILY_SN_TROPHY);
    }
    StringCopy(gStringVar1, GetSpeciesName(VarGet(VAR_SN_TROPHY_SPECIES)));
}

// Starters of the other regions: one region a day, rare, once the National Pokédex is active.
#define TROPHY_STARTER_CHANCE 9
static const u16 sTrophyGardenStarters[][3] = {
    {SPECIES_BULBASAUR, SPECIES_CHARMANDER, SPECIES_SQUIRTLE},
    {SPECIES_CHIKORITA, SPECIES_CYNDAQUIL, SPECIES_TOTODILE},
    {SPECIES_TREECKO, SPECIES_TORCHIC, SPECIES_MUDKIP},
};

static u16 SinnohTrophyGardenStarter(void)
{
    return sTrophyGardenStarters[VarGet(VAR_DAYS) % ARRAY_COUNT(sTrophyGardenStarters)][Random() % 3];
}

// Especie que aparece en el Jardín Trofeo en lugar de la normal (o SPECIES_NONE).
u16 SinnohTrophyGardenOverride(void)
{
    u16 species = VarGet(VAR_SN_TROPHY_SPECIES);
    if (gSaveBlock1Ptr->location.mapGroup != MAP_GROUP(MAP_TROPHY_GARDEN)
     || gSaveBlock1Ptr->location.mapNum != MAP_NUM(MAP_TROPHY_GARDEN))
        return SPECIES_NONE;
    if (FlagGet(FLAG_SYS_NATIONAL_DEX) && Random() % 100 < TROPHY_STARTER_CHANCE)
        return SinnohTrophyGardenStarter();
    if (species != SPECIES_NONE && Random() % 100 < 25)
        return species;
    return SPECIES_NONE;
}

// Árbol de miel: VAR_0x8004 = especie que aparece (tabla de Platino), VAR_0x8005 = nivel.
static const u16 sHoneyMons[2][6] = {
    {SPECIES_COMBEE, SPECIES_WURMPLE, SPECIES_BURMY, SPECIES_CHERUBI, SPECIES_AIPOM, SPECIES_AIPOM},
    {SPECIES_BURMY, SPECIES_CHERUBI, SPECIES_COMBEE, SPECIES_AIPOM, SPECIES_AIPOM, SPECIES_HERACROSS},
};
bool32 IsHoneyTreeMon(u16 species)
{
    for (u32 i = 0; i < ARRAY_COUNT(sHoneyMons) * ARRAY_COUNT(sHoneyMons[0]); i++)
    {
        if (sHoneyMons[i / 6][i % 6] == species)
            return TRUE;
    }
    return species == SPECIES_MUNCHLAX;
}

void SinnohHoneyTreeMon(void)
{
    u32 group = (Random() % 100 < 35); // 20 % in the normal trees and 70 % in Munchlax's
    u32 roll = Random() % 100;
    u32 slot = roll < 5 ? 5 : roll < 10 ? 4 : roll < 20 ? 3 : roll < 40 ? 2 : roll < 60 ? 1 : 0;

    if (Random() % 100 == 0)
        gSpecialVar_0x8004 = SPECIES_MUNCHLAX;
    else
        gSpecialVar_0x8004 = sHoneyMons[group][slot];
    gSpecialVar_0x8005 = 5 + Random() % 11;
    CreateScriptedWildMon(gSpecialVar_0x8004, gSpecialVar_0x8005, ITEM_NONE);
    StringCopy(gStringVar1, GetSpeciesName(gSpecialVar_0x8004));
}

void SinnohHoneyReady(void)
{
    gSpecialVar_Result = (VarGet(VAR_DAYS) != VarGet(VAR_SN_HONEY_DAY));
}

void SinnohHoneySlather(void)
{
    VarSet(VAR_SN_HONEY_DAY, VarGet(VAR_DAYS));
}

// Prismáticos del Gran Pantano: Pokémon que se ve hoy, en STR_VAR_1.
// VAR_0x8004 = area (0-5): STR_VAR_1 = Pokémon of the day, VAR_0x8005 = species, STR_VAR_2 = number of the area.
void SinnohMarshBinoculars(void)
{
    gSpecialVar_0x8005 = GetGreatMarshDailyMon(gSpecialVar_0x8004);
    StringCopy(gStringVar1, GetSpeciesName(gSpecialVar_0x8005));
    ConvertIntToDecimalStringN(gStringVar2, gSpecialVar_0x8004 + 1, STR_CONV_MODE_LEFT_ALIGN, 1);
}

// VAR_RESULT = día de la semana (0-6) según el contador de días.
void SinnohDayOfWeek(void)
{
    gSpecialVar_Result = VarGet(VAR_DAYS) % 7;
}

// VAR_RESULT = mayor número de cintas de un Pokémon del equipo.
void SinnohPartyMaxRibbons(void)
{
    u32 best = 0;
    for (u32 i = 0; i < gPartiesCount[B_TRAINER_PLAYER]; i++)
    {
        u32 n = GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_RIBBON_COUNT);
        if (!GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_IS_EGG) && n > best)
            best = n;
    }
    gSpecialVar_Result = best;
}

// Tratamiento del spa del Sindicato Cinta: amistad del primer Pokémon (+30), nombre en STR_VAR_1.
void SinnohSpaTreatment(void)
{
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][0];
    u32 f = GetMonData(mon, MON_DATA_FRIENDSHIP) + 30;
    if (f > 255)
        f = 255;
    SetMonData(mon, MON_DATA_FRIENDSHIP, &f);
    GetMonData(mon, MON_DATA_NICKNAME, gStringVar1);
    StringGet_Nickname(gStringVar1);
}

// VAR_RESULT = número de formas distintas de Unown que tienes (equipo y cajas).
static u32 UnownLetterOf(u32 species, u32 personality)
{
    if (species == SPECIES_UNOWN)
        return GetUnownLetterByPersonality(personality);
    if (species >= SPECIES_UNOWN_B && species <= SPECIES_UNOWN_QUESTION)
        return species - SPECIES_UNOWN_B + 1;
    return 0xFF;
}

void SinnohUnownFormsCount(void)
{
    u32 seen = 0, i, box, pos, n = 0;
    for (i = 0; i < PARTY_SIZE; i++)
    {
        u32 sp = GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_SPECIES);
        u32 l = UnownLetterOf(sp, GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_PERSONALITY));
        if (l < 32) seen |= 1u << l;
    }
    for (box = 0; box < TOTAL_BOXES_COUNT; box++)
    {
        for (pos = 0; pos < IN_BOX_COUNT; pos++)
        {
            u32 sp = GetBoxMonDataAt(box, pos, MON_DATA_SPECIES);
            if (sp == SPECIES_NONE)
                continue;
            {
                u32 l = UnownLetterOf(sp, GetBoxMonDataAt(box, pos, MON_DATA_PERSONALITY));
                if (l < 32) seen |= 1u << l;
            }
        }
    }
    for (i = 0; i < 32; i++)
        if (seen & (1u << i)) n++;
    gSpecialVar_Result = n;
}

// VAR_RESULT = Pokémon que tienes en total (equipo y cajas).
void SinnohCountAllMons(void)
{
    u32 i, box, pos, n = 0;
    for (i = 0; i < PARTY_SIZE; i++)
        if (GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_SPECIES) != SPECIES_NONE)
            n++;
    for (box = 0; box < TOTAL_BOXES_COUNT; box++)
        for (pos = 0; pos < IN_BOX_COUNT; pos++)
            if (GetBoxMonDataAt(box, pos, MON_DATA_SPECIES) != SPECIES_NONE)
                n++;
    gSpecialVar_Result = n;
}

// Proyecto Sinnoh: demostración de captura de la Ruta 202 (Dawn o Lucas atrapan un Bidoof).
// Se usa la batalla de Wally de Esmeralda con el sprite de espaldas del acompañante.
enum TrainerPicID SinnohTutorialBackPic(void)
{
    return gSaveBlock2Ptr->playerGender == MALE ? TRAINER_PIC_SINNOH_DAWN : TRAINER_PIC_SINNOH_LUCAS;
}

void SinnohLoadCounterpartMon(void)
{
    // Barry se queda el inicial con ventaja; el acompañante, el que sobra.
    static const u16 sCounterpartStarter[] = {SPECIES_TURTWIG, SPECIES_CHIMCHAR, SPECIES_PIPLUP};
    u16 species = sCounterpartStarter[VarGet(VAR_STARTER_MON) % 3];
    u16 move = MOVE_TACKLE;
    if (species == SPECIES_CHIMCHAR)
        move = MOVE_SCRATCH;
    else if (species == SPECIES_PIPLUP)
        move = MOVE_POUND;
    CreateRandomMon(&gParties[B_TRAINER_PLAYER][0], species, 6);
    SetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_MOVE1, &move);
    move = MOVE_NONE;
    SetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_MOVE2, &move);
    SetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_MOVE3, &move);
    SetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_MOVE4, &move);
}

// Campo de Batalla: cada día salen hasta tres líderes y un entrenador más (como en Platino).
// Se llama después de las comprobaciones de visibilidad; oculta a los que no tocan hoy.
static const u16 sBattlegroundLeaderFlags[] = {
    FLAG_SN_HIDE_BG_ROARK, FLAG_SN_HIDE_BG_GARDENIA, FLAG_SN_HIDE_BG_WAKE, FLAG_SN_HIDE_BG_MAYLENE,
    FLAG_SN_HIDE_BG_FANTINA, FLAG_SN_HIDE_BG_CANDICE, FLAG_SN_HIDE_BG_BYRON, FLAG_SN_HIDE_BG_VOLKNER,
};
static const u16 sBattlegroundOtherFlags[] = {
    FLAG_SN_HIDE_BG_CHERYL, FLAG_SN_HIDE_BG_RILEY, FLAG_SN_HIDE_BG_MARLEY, FLAG_SN_HIDE_BG_BUCK, FLAG_SN_HIDE_BG_MIRA,
};

void SinnohBattlegroundSelect(void)
{
    u32 seed = (VarGet(VAR_DAYS) + 1) * 2654435761u;
    u32 i, n, picked = 0, eligible[ARRAY_COUNT(sBattlegroundOtherFlags)];

    // Requisitos de los entrenadores que no son líderes
    if (!FlagGet(FLAG_HIDE_FOREST_CHERYL))
        FlagSet(FLAG_SN_HIDE_BG_CHERYL);
    if (!FlagGet(FLAG_SN_RECEIVED_RIOLU_EGG))
        FlagSet(FLAG_SN_HIDE_BG_RILEY);
    if (!FlagGet(FLAG_SN_MARLEY_ESCORTED))
        FlagSet(FLAG_SN_HIDE_BG_MARLEY);
    if (!FlagGet(FLAG_SN_BG_BUCK_LEFT))
        FlagSet(FLAG_SN_HIDE_BG_BUCK);
    if (!FlagGet(FLAG_SN_MIRA_ESCORTED))
        FlagSet(FLAG_SN_HIDE_BG_MIRA);

    // Tres líderes distintos
    for (i = 0; i < 3; i++)
    {
        u32 k;
        seed = seed * 1103515245u + 12345u;
        k = (seed >> 16) % ARRAY_COUNT(sBattlegroundLeaderFlags);
        while (picked & (1u << k))
            k = (k + 1) % ARRAY_COUNT(sBattlegroundLeaderFlags);
        picked |= 1u << k;
    }
    for (i = 0; i < ARRAY_COUNT(sBattlegroundLeaderFlags); i++)
    {
        if (!(picked & (1u << i)))
            FlagSet(sBattlegroundLeaderFlags[i]);
    }

    // Un entrenador más entre los que se pueden ver
    for (i = 0, n = 0; i < ARRAY_COUNT(sBattlegroundOtherFlags); i++)
    {
        if (!FlagGet(sBattlegroundOtherFlags[i]))
            eligible[n++] = i;
    }
    if (n != 0)
    {
        seed = seed * 1103515245u + 12345u;
        picked = eligible[(seed >> 16) % n];
        for (i = 0; i < ARRAY_COUNT(sBattlegroundOtherFlags); i++)
        {
            if (i != picked)
                FlagSet(sBattlegroundOtherFlags[i]);
        }
    }
}

// Campo de Batalla: juego de frases del día (0 o 1) en VAR_TEMP_4, como el mensaje aleatorio diario de Platino.
void SinnohBattlegroundMsgSet(void)
{
    VarSet(VAR_TEMP_4, ((VarGet(VAR_DAYS) + 7) * 2654435761u >> 20) & 1);
}

// Reto de las 5 doncellas (Mansión Pokémon)
// VAR_RESULT = turnos objetivo del día (5-9) y STR_VAR_1 con el número.
void SinnohMaidTarget(void)
{
    u32 t = 5 + ((VarGet(VAR_DAYS) + 3) * 2654435761u >> 28) % 5;
    gSpecialVar_Result = t;
    ConvertIntToDecimalStringN(gStringVar1, t, STR_CONV_MODE_LEFT_ALIGN, 2);
}

// Adds the turns of the last battle to VAR_TEMP_D. The counter only grows at the end of a turn,
// so the one in which the last Pokémon fainted is added here.
void SinnohAddBattleTurns(void)
{
    VarSet(VAR_TEMP_D, VarGet(VAR_TEMP_D) + gBattleResults.battleTurnCounter + 1);
}

// Restaurante del Lago Valor: cada día se sientan cinco de las nueve parejas.
static const u16 sRestaurantGfx[][2] = {
    {OBJ_EVENT_GFX_SINNOH_ARTIST, OBJ_EVENT_GFX_SINNOH_BEAUTY},
    {OBJ_EVENT_GFX_SINNOH_RICH_BOY, OBJ_EVENT_GFX_SINNOH_LADY},
    {OBJ_EVENT_GFX_SINNOH_GENTLEMAN, OBJ_EVENT_GFX_SINNOH_SOCIALITE},
    {OBJ_EVENT_GFX_SINNOH_COLLECTOR, OBJ_EVENT_GFX_SINNOH_AROMA_LADY},
    {OBJ_EVENT_GFX_SCHOOL_KID_M, OBJ_EVENT_GFX_SINNOH_POKEFAN_F},
    {OBJ_EVENT_GFX_EXPERT_M, OBJ_EVENT_GFX_SINNOH_LASS},
    {OBJ_EVENT_GFX_CAMERAMAN, OBJ_EVENT_GFX_REPORTER_F},
    {OBJ_EVENT_GFX_SINNOH_RICH_BOY, OBJ_EVENT_GFX_SINNOH_BEAUTY},
    {OBJ_EVENT_GFX_SINNOH_SCIENTIST_M, OBJ_EVENT_GFX_SINNOH_BREEDER_F},
};

static void RestaurantPick(u8 *out)
{
    u32 seed = (VarGet(VAR_DAYS) + 7) * 2654435761u, picked = 0, i;
    for (i = 0; i < 5; i++)
    {
        u32 k;
        seed = seed * 1103515245u + 12345u;
        k = (seed >> 16) % ARRAY_COUNT(sRestaurantGfx);
        while (picked & (1u << k))
            k = (k + 1) % ARRAY_COUNT(sRestaurantGfx);
        picked |= 1u << k;
        out[i] = k;
    }
}

void SinnohRestaurantSetup(void)
{
    u8 tables[5];
    u32 i;
    RestaurantPick(tables);
    for (i = 0; i < 5; i++)
    {
        VarSet(VAR_OBJ_GFX_ID_0 + 2 * i, sRestaurantGfx[tables[i]][0]);
        VarSet(VAR_OBJ_GFX_ID_0 + 2 * i + 1, sRestaurantGfx[tables[i]][1]);
    }
}

// VAR_RESULT = pareja sentada en la mesa VAR_0x8004
void SinnohRestaurantCouple(void)
{
    u8 tables[5];
    RestaurantPick(tables);
    gSpecialVar_Result = tables[gSpecialVar_0x8004 % 5];
}

// VAR_RESULT = variante de las frases de hoy (0-2)
void SinnohRestaurantVariant(void)
{
    gSpecialVar_Result = VarGet(VAR_DAYS) % 3;
}

// The Giratina caught in the Distortion World takes its usual form once it leaves with the player.
void SinnohGiratinaAltered(void)
{
    u32 i, box, pos;
    enum Species species = SPECIES_GIRATINA_ALTERED;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        if (GetMonData(mon, MON_DATA_SPECIES) == SPECIES_GIRATINA_ORIGIN && GetMonData(mon, MON_DATA_HELD_ITEM) == ITEM_NONE)
        {
            SetMonData(mon, MON_DATA_SPECIES, &species);
            CalculateMonStats(mon);
        }
    }
    for (box = 0; box < TOTAL_BOXES_COUNT; box++)
    {
        for (pos = 0; pos < IN_BOX_COUNT; pos++)
        {
            if (GetBoxMonDataAt(box, pos, MON_DATA_SPECIES) == SPECIES_GIRATINA_ORIGIN && GetBoxMonDataAt(box, pos, MON_DATA_HELD_ITEM) == ITEM_NONE)
                SetBoxMonDataAt(box, pos, MON_DATA_SPECIES, &species);
        }
    }
}

// Pokémon that wander the maps: once the National Pokédex is active, half of them
// give their place to species of other regions, different at every visit.
extern const u8 Sinnoh_EventScript_RotateOwMons[];
extern const u8 Sinnoh_EventScript_OwMonsEnd[];
extern const u8 Sinnoh_EventScript_ForeignOwMon[];

static bool32 IsWanderingMonTemplate(const struct ObjectEventTemplate *template)
{
    return template->kind == OBJ_KIND_NORMAL
        && (template->graphicsId & OBJ_EVENT_MON)
        && template->script >= Sinnoh_EventScript_RotateOwMons
        && template->script < Sinnoh_EventScript_OwMonsEnd;
}

static bool32 IsTemplateOnWater(const struct ObjectEventTemplate *template)
{
    const struct MapLayout *layout = gMapHeader.mapLayout;
    u32 metatile;
    if (template->x < 0 || template->y < 0 || template->x >= layout->width || template->y >= layout->height)
        return FALSE;
    metatile = UNPACK_METATILE(layout->map[template->x + template->y * layout->width]);
    return MetatileBehavior_IsSurfableWaterOrUnderwater(GetAttributeByMetatileIdAndMapLayout(metatile, METATILE_ATTRIBUTE_BEHAVIOR, layout->isFrlg));
}

static bool32 IsSpeciesAlreadyOnMap(u16 species)
{
    u32 i;
    for (i = 0; i < gMapHeader.events->objectEventCount; i++)
        if (gSaveBlock1Ptr->objectEventTemplates[i].graphicsId == species + OBJ_EVENT_MON)
            return TRUE;
    return FALSE;
}

// Land, or water and rod, species that can be met at this time of the day where the template stands.
static u32 GetTemplateWildSpecies(const struct ObjectEventTemplate *template, u32 headerId, bool32 water, u16 *list, u32 max)
{
    const struct WildPokemonInfo *infos[2] = {NULL, NULL};
    u32 counts[2] = {0, 0};
    u32 i, j, k, n = 0;
    bool32 marsh = (gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(MAP_GREAT_MARSH) && gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_GREAT_MARSH));
    u32 marshArea = GetGreatMarshAreaAt(template->x, template->y);

    if (marsh)
        headerId = headerId - GetGreatMarshArea() + marshArea;
    if (water)
    {
        infos[0] = gWildMonHeaders[headerId].encounterTypes[GetTimeOfDayForEncounters(headerId, WILD_AREA_WATER)].waterMonsInfo;
        infos[1] = gWildMonHeaders[headerId].encounterTypes[GetTimeOfDayForEncounters(headerId, WILD_AREA_FISHING)].fishingMonsInfo;
        counts[0] = NUM_WATER_MONS_ENCOUNTER_SLOTS;
        counts[1] = NUM_FISHING_MONS_ENCOUNTER_SLOTS;
    }
    else
    {
        infos[0] = gWildMonHeaders[headerId].encounterTypes[GetTimeOfDayForEncounters(headerId, WILD_AREA_LAND)].landMonsInfo;
        counts[0] = NUM_LAND_MONS_ENCOUNTER_SLOTS;
        if (marsh)
            list[n++] = GetGreatMarshDailyMon(marshArea);
    }
    for (k = 0; k < 2; k++)
    {
        for (i = 0; infos[k] != NULL && i < counts[k]; i++)
        {
            u16 species = infos[k]->wildPokemon[i].species;
            for (j = 0; j < n && list[j] != species; j++)
                ;
            if (species != SPECIES_NONE && j == n && n < max)
                list[n++] = species;
        }
    }
    return n;
}

static u32 CountSpeciesOnMap(u16 species, const struct ObjectEventTemplate *near)
{
    u32 i, n = 0;
    bool32 marsh = (gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(MAP_GREAT_MARSH) && gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_GREAT_MARSH));
    for (i = 0; i < gMapHeader.events->objectEventCount; i++)
    {
        const struct ObjectEventTemplate *template = &gSaveBlock1Ptr->objectEventTemplates[i];
        if (template->graphicsId == species + OBJ_EVENT_MON
         && (!marsh || GetGreatMarshAreaAt(template->x, template->y) == GetGreatMarshAreaAt(near->x, near->y)))
            n++;
    }
    return n;
}

// The Pokémon that wander a map are always species that can be met there at this time of the day.
static void MatchOwMonsToWildTables(void)
{
    struct ObjectEventTemplate *templates = gSaveBlock1Ptr->objectEventTemplates;
    u32 headerId = GetCurrentMapWildMonHeaderId();
    u32 places[2] = {0, 0}; // wandering Pokémon on land and in the water
    u32 i, j;
    u16 list[NUM_WATER_MONS_ENCOUNTER_SLOTS + NUM_FISHING_MONS_ENCOUNTER_SLOTS + 1];

    if (headerId == HEADER_NONE)
        return;
    for (i = 0; i < gMapHeader.events->objectEventCount; i++)
    {
        if (IsWanderingMonTemplate(&templates[i]))
            places[IsTemplateOnWater(&templates[i])]++;
    }
    for (i = 0; i < gMapHeader.events->objectEventCount; i++)
    {
        u32 n, known, start;
        u16 species = templates[i].graphicsId - OBJ_EVENT_MON;
        if (!IsWanderingMonTemplate(&templates[i]))
            continue;
        n = GetTemplateWildSpecies(&templates[i], headerId, IsTemplateOnWater(&templates[i]), list, ARRAY_COUNT(list));
        if (n == 0)
            continue;
        for (known = 0; known < n && list[known] != species; known++)
            ;
        // In the small maps with more species than places, they take turns
        if (known < n && CountSpeciesOnMap(species, &templates[i]) == 1
         && (n <= places[IsTemplateOnWater(&templates[i])] || Random() % 2))
            continue;
        // Not here now, or there is another one: give its place to a species that nobody shows yet.
        start = Random() % n;
        for (j = 0; j < n && CountSpeciesOnMap(list[(start + j) % n], &templates[i]) != 0; j++)
            ;
        if (j == n && known < n)
            continue;
        templates[i].graphicsId = list[(start + j) % n] + OBJ_EVENT_MON;
        templates[i].script = Sinnoh_EventScript_ForeignOwMon;
    }
}

void SinnohPlaceForeignOwMons(void)
{
    struct ObjectEventTemplate *templates = gSaveBlock1Ptr->objectEventTemplates;
    u16 map = (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;
    u32 i, tries, turn;

    MatchOwMonsToWildTables();
    if (!FlagGet(FLAG_SYS_NATIONAL_DEX))
        return;
    turn = Random() & 1;
    for (i = 0; i < gMapHeader.events->objectEventCount; i++)
    {
        enum WildPokemonArea area;
        if (!IsWanderingMonTemplate(&templates[i]) || (turn++ & 1))
            continue;
        area = IsTemplateOnWater(&templates[i]) ? WILD_AREA_WATER : WILD_AREA_LAND;
        for (tries = 0; tries < 4; tries++)
        {
            u16 species = SinnohPickForeignSpecies(map, area);
            if (map == MAP_TROPHY_GARDEN && Random() % 8 == 0)
                species = SinnohTrophyGardenStarter();
            if (species == SPECIES_NONE)
                break;
            if (IsSpeciesAlreadyOnMap(species))
                continue;
            templates[i].graphicsId = species + OBJ_EVENT_MON;
            templates[i].script = Sinnoh_EventScript_ForeignOwMon;
            break;
        }
    }
}

// The scripts are not kept in the save file: after loading it, give theirs back to these Pokémon.
void SinnohRestoreForeignOwMonScripts(void)
{
    struct ObjectEventTemplate *templates = gSaveBlock1Ptr->objectEventTemplates;
    u32 i;
    for (i = 0; i < gMapHeader.events->objectEventCount; i++)
        if (IsWanderingMonTemplate(&templates[i]) && templates[i].graphicsId != gMapHeader.events->objectEvents[i].graphicsId)
            templates[i].script = Sinnoh_EventScript_ForeignOwMon;
}

void SinnohGetTalkedMonSpecies(void)
{
    gSpecialVar_0x8004 = gObjectEvents[gSelectedObjectEvent].graphicsId & OBJ_EVENT_MON_SPECIES_MASK;
    StringCopy(gStringVar1, GetSpeciesName(gSpecialVar_0x8004));
}

// Legendary Pokémon that were defeated instead of caught come back after a League victory.
static const struct { u16 species; u16 flag; } sSinnohStaticLegends[] = {
    {SPECIES_UXIE, FLAG_SN_DONE_UXIE},
    {SPECIES_AZELF, FLAG_SN_DONE_AZELF},
    {SPECIES_DIALGA, FLAG_SN_DONE_DIALGA},
    {SPECIES_PALKIA, FLAG_SN_DONE_PALKIA},
    {SPECIES_GIRATINA, FLAG_SN_DONE_GIRATINA},
    {SPECIES_HEATRAN, FLAG_SN_DONE_HEATRAN},
    {SPECIES_REGIGIGAS, FLAG_SN_DONE_REGIGIGAS},
    {SPECIES_REGIROCK, FLAG_SN_DONE_REGIROCK},
    {SPECIES_REGICE, FLAG_SN_DONE_REGICE},
    {SPECIES_REGISTEEL, FLAG_SN_DONE_REGISTEEL},
    {SPECIES_DARKRAI, FLAG_SN_DONE_DARKRAI},
    {SPECIES_SHAYMIN, FLAG_SN_DONE_SHAYMIN},
    {SPECIES_ARTICUNO, FLAG_SN_DONE_ARTICUNO},
    {SPECIES_ZAPDOS, FLAG_SN_DONE_ZAPDOS},
    {SPECIES_MOLTRES, FLAG_SN_DONE_MOLTRES},
    {SPECIES_MEWTWO, FLAG_SN_DONE_MEWTWO},
    {SPECIES_GROUDON, FLAG_SN_DONE_GROUDON},
    {SPECIES_KYOGRE, FLAG_SN_DONE_KYOGRE},
    {SPECIES_RAYQUAZA, FLAG_SN_DONE_RAYQUAZA},
    {SPECIES_LATIAS, FLAG_SN_DONE_LATIAS},
    {SPECIES_LATIOS, FLAG_SN_DONE_LATIOS},
    {SPECIES_CELEBI, FLAG_SN_DONE_CELEBI},
    {SPECIES_JIRACHI, FLAG_SN_DONE_JIRACHI},
    {SPECIES_ARCEUS, FLAG_SN_DONE_ARCEUS},
    {SPECIES_LUGIA, FLAG_DEFEATED_LUGIA},
    {SPECIES_HO_OH, FLAG_DEFEATED_HO_OH},
    {SPECIES_MEW, FLAG_DEFEATED_MEW},
    {SPECIES_DEOXYS, FLAG_DEFEATED_DEOXYS},
};

// The flag says that the Pokémon already started to roam.
static const struct { u16 species; u16 flag; } sSinnohRoamingLegends[] = {
    {SPECIES_MESPRIT, FLAG_SN_DONE_MESPRIT},
    {SPECIES_CRESSELIA, FLAG_SN_DONE_CRESSELIA},
    {SPECIES_RAIKOU, FLAG_SN_BEASTS_AWAY},
    {SPECIES_ENTEI, FLAG_SN_BEASTS_AWAY},
    {SPECIES_SUICUNE, FLAG_SN_BEASTS_AWAY},
};

static bool32 IsSpeciesCaught(u16 species)
{
    return GetSetPokedexFlag(SpeciesToNationalPokedexNum(species), FLAG_GET_CAUGHT);
}

// VAR_0x8004: species
u16 SinnohIsSpeciesCaught(void)
{
    return IsSpeciesCaught(gSpecialVar_0x8004);
}

u16 SinnohIsDexComplete(void)
{
    u32 i;
    for (i = 1; i <= NATIONAL_DEX_ARCEUS; i++)
        if (!GetSetPokedexFlag(i, FLAG_GET_CAUGHT))
            return FALSE;
    return TRUE;
}

static bool32 IsSpeciesRoaming(u16 species)
{
    u32 i;
    for (i = 0; i < ROAMER_COUNT; i++)
        if (gSaveBlock1Ptr->roamer[i].active && gSaveBlock1Ptr->roamer[i].species == species)
            return TRUE;
    return FALSE;
}

void SinnohReviveLegendaries(void)
{
    u32 i;
    for (i = 0; i < ARRAY_COUNT(sSinnohStaticLegends); i++)
        if (FlagGet(sSinnohStaticLegends[i].flag) && !IsSpeciesCaught(sSinnohStaticLegends[i].species))
            FlagClear(sSinnohStaticLegends[i].flag);
    for (i = 0; i < ARRAY_COUNT(sSinnohRoamingLegends); i++)
        if (FlagGet(sSinnohRoamingLegends[i].flag) && !IsSpeciesCaught(sSinnohRoamingLegends[i].species) && !IsSpeciesRoaming(sSinnohRoamingLegends[i].species))
            TryAddRoamer(sSinnohRoamingLegends[i].species, 50);
}

void SinnohReleaseBeasts(void)
{
    TryAddRoamer(SPECIES_RAIKOU, 50);
    TryAddRoamer(SPECIES_ENTEI, 50);
    TryAddRoamer(SPECIES_SUICUNE, 50);
}

// Dr. Footstep: VAR_0x8004 = kind of Pokémon (from its personality) * 5 + how close it feels (0-4), VAR_0x8005 = how close.
void SinnohFootprintRead(void)
{
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][GetLeadMonIndex()];
    u32 friendship = GetMonData(mon, MON_DATA_FRIENDSHIP);
    u32 level = friendship >= 255 ? 4 : friendship >= 200 ? 3 : friendship >= 150 ? 2 : friendship >= 70 ? 1 : 0;

    StringCopy(gStringVar1, GetSpeciesName(GetMonData(mon, MON_DATA_SPECIES)));
    GetMonData(mon, MON_DATA_NICKNAME, gStringVar2);
    StringGet_Nickname(gStringVar2);
    gSpecialVar_0x8004 = (GetMonData(mon, MON_DATA_PERSONALITY) % 4) * 5 + level;
    gSpecialVar_0x8005 = level;
}

// VAR_0x8004 = 0: physical or special by type (Gen III), 1: move by move (Gen IV).
void SinnohSetMoveSplit(void)
{
    gSaveBlock2Ptr->moveSplitGen4 = (gSpecialVar_0x8004 == 1);
    gSaveBlock2Ptr->moveSplitChosen = TRUE;
}
