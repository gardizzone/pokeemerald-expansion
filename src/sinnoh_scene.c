// Proyecto Sinnoh: movimientos de escena calculados al vuelo.
// Platino tiene una copia de cada escena por cada casilla donde puede estar el jugador.
// Aquí el camino se calcula en el momento (búsqueda en anchura con la colisión real del mapa)
// y se escribe en uno de cuatro búferes que el script aplica con applymovement:
//
//     setvar VAR_0x8004, LOCALID_RIVAL      @ quién se mueve
//     setvar VAR_0x8005, 0                  @ búfer 0-3 -> gSinnohMoveBuf0..3
//     setvar VAR_0x8006, SN_SPEED_FAST      @ velocidad
//     setvar VAR_0x8007, SN_MOVE_EMOTE      @ opciones
//     special SinnohPathToPlayer            @ o SinnohPathTo con VAR_0x8008/0x8009 = x, y
//     applymovement LOCALID_RIVAL, gSinnohMoveBuf0
//     waitmovement 0
#include "global.h"
#include "clock.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_camera.h"
#include "fieldmap.h"
#include "item.h"
#include "field_player_avatar.h"
#include "overworld.h"
#include "pokedex.h"
#include "pokemon.h"
#include "roamer.h"
#include "sinnoh_scene.h"
#include "constants/event_object_movement.h"
#include "constants/event_objects.h"
#include "constants/heal_locations.h"
#include "constants/items.h"
#include "constants/layouts.h"

#define BUF_LEN    64
#define GRID       48
#define GRID_HALF  (GRID / 2)
// Distance from the player at which a character is out of the screen.
#define OFFSCREEN_X 8
#define OFFSCREEN_Y 6

EWRAM_DATA u8 gSinnohMoveBuf0[BUF_LEN] = {0};
EWRAM_DATA u8 gSinnohMoveBuf1[BUF_LEN] = {0};
EWRAM_DATA u8 gSinnohMoveBuf2[BUF_LEN] = {0};
EWRAM_DATA u8 gSinnohMoveBuf3[BUF_LEN] = {0};
EWRAM_DATA static u8 sPrev[GRID * GRID] = {0};
EWRAM_DATA static u16 sQueue[GRID * GRID] = {0};

static u8 *const sBuffers[] = {gSinnohMoveBuf0, gSinnohMoveBuf1, gSinnohMoveBuf2, gSinnohMoveBuf3};

static const s8 sDirDelta[5][2] = {
    [DIR_NONE]  = { 0,  0},
    [DIR_SOUTH] = { 0,  1},
    [DIR_NORTH] = { 0, -1},
    [DIR_WEST]  = {-1,  0},
    [DIR_EAST]  = { 1,  0},
};

static u8 WalkAction(u32 speed, u32 dir)
{
    switch (speed)
    {
    case SN_SPEED_SLOW:   return MOVEMENT_ACTION_WALK_SLOW_DOWN + dir - 1;
    case SN_SPEED_FAST:   return MOVEMENT_ACTION_WALK_FAST_DOWN + dir - 1;
    case SN_SPEED_FASTER: return MOVEMENT_ACTION_WALK_FASTER_DOWN + dir - 1;
    case SN_SPEED_RUN:    return MOVEMENT_ACTION_PLAYER_RUN_DOWN + dir - 1;
    default:              return MOVEMENT_ACTION_WALK_NORMAL_DOWN + dir - 1;
    }
}

static struct ObjectEvent *GetMover(u16 localId)
{
    u8 id;
    if (localId == OBJ_EVENT_ID_PLAYER)
        return &gObjectEvents[gPlayerAvatar.objectEventId];
    if (TryGetObjectEventIdByLocalIdAndMap(localId, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup, &id))
    {
        // Too far from the camera to be loaded: bring the character in, unless its flag hides it.
        const struct ObjectEventTemplate *template = GetObjectEventTemplateByLocalIdAndMap(localId, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup);
        if (template == NULL || FlagGet(template->flagId))
            return NULL;
        id = TrySpawnObjectEvent(localId, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup);
        if (id >= OBJECT_EVENTS_COUNT)
            return NULL;
    }
    return &gObjectEvents[id];
}

static bool32 IsBlocked(struct ObjectEvent *mover, s16 x, s16 y)
{
    u32 i;
    u8 elev;
    if (MapGridGetCollisionAt(x, y))
        return TRUE;
    elev = MapGridGetElevationAt(x, y);
    if (elev != 0 && elev != 15 && mover->currentElevation != 0 && mover->currentElevation != 15
     && elev != mover->currentElevation)
        return TRUE;
    for (i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        struct ObjectEvent *o = &gObjectEvents[i];
        if (!o->active || o == mover || o->invisible || o->localId == OBJ_EVENT_ID_FOLLOWER) // the follower steps aside
            continue;
        if ((o->currentCoords.x == x && o->currentCoords.y == y)
         || (o->previousCoords.x == x && o->previousCoords.y == y && o->singleMovementActive))
            return TRUE;
    }
    return FALSE;
}

// Camino más corto desde mover hasta (tx, ty). Si adjacent, termina en una casilla junto al objetivo.
// Escribe el movimiento; devuelve el número de pasos o -1.
static s32 BuildPath(struct ObjectEvent *mover, s16 tx, s16 ty, bool32 adjacent, u32 speed, u32 flags, u32 finalDir, u8 *buf)
{
    s16 ox = mover->currentCoords.x - GRID_HALF, oy = mover->currentCoords.y - GRID_HALF;
    s32 head = 0, tail = 0, goal = -1, n = 0, len = 0, i;
    u8 steps[BUF_LEN];
    u32 start = GRID_HALF * GRID + GRID_HALF;

    if (tx - ox < 0 || tx - ox >= GRID || ty - oy < 0 || ty - oy >= GRID)
        return -1;
    memset(sPrev, 0, sizeof(sPrev));
    sPrev[start] = 0xFF;
    sQueue[tail++] = start;
    while (head < tail)
    {
        u32 cur = sQueue[head++];
        s16 cx = ox + cur % GRID, cy = oy + cur / GRID;
        u32 d;
        if (flags & SN_MOVE_OFFSCREEN)
        {
            if (abs(cx - tx) > OFFSCREEN_X || abs(cy - ty) > OFFSCREEN_Y)
            {
                goal = cur;
                break;
            }
        }
        else if ((!adjacent && cx == tx && cy == ty)
         || (adjacent && abs(cx - tx) + abs(cy - ty) == 1))
        {
            goal = cur;
            break;
        }
        for (d = DIR_SOUTH; d <= DIR_EAST; d++)
        {
            s16 nx = cx + sDirDelta[d][0], ny = cy + sDirDelta[d][1];
            u32 ni;
            if (nx - ox < 0 || nx - ox >= GRID || ny - oy < 0 || ny - oy >= GRID)
                continue;
            ni = (ny - oy) * GRID + (nx - ox);
            if (sPrev[ni])
                continue;
            if (!(nx == tx && ny == ty && !adjacent) && IsBlocked(mover, nx, ny))
                continue;
            sPrev[ni] = d;
            sQueue[tail++] = ni;
        }
    }
    if (goal < 0)
        return -1;
    // reconstruir hacia atrás
    for (i = goal; i != (s32)start && n < BUF_LEN - 8; )
    {
        u32 d = sPrev[i];
        steps[n++] = d;
        i -= sDirDelta[d][1] * GRID + sDirDelta[d][0];
    }
    if (flags & SN_MOVE_EMOTE)
        buf[len++] = MOVEMENT_ACTION_EMOTE_EXCLAMATION_MARK;
    for (i = n - 1; i >= 0; i--)
        buf[len++] = WalkAction(speed, steps[i]);
    if (adjacent && !(flags & SN_MOVE_OFFSCREEN))
    {
        s16 gx = ox + goal % GRID, gy = oy + goal / GRID;
        u32 face = (tx > gx) ? DIR_EAST : (tx < gx) ? DIR_WEST : (ty > gy) ? DIR_SOUTH : DIR_NORTH;
        buf[len++] = MOVEMENT_ACTION_FACE_DOWN + face - 1;
    }
    else if (finalDir >= DIR_SOUTH && finalDir <= DIR_EAST)
    {
        buf[len++] = MOVEMENT_ACTION_FACE_DOWN + finalDir - 1;
    }
    else if (finalDir == SN_FACE_PLAYER)
    {
        buf[len++] = MOVEMENT_ACTION_FACE_PLAYER;
    }
    buf[len] = MOVEMENT_ACTION_STEP_END;
    return n;
}

static void DoPath(bool32 toPlayer)
{
    struct ObjectEvent *mover = GetMover(gSpecialVar_0x8004);
    struct ObjectEvent *player = &gObjectEvents[gPlayerAvatar.objectEventId];
    u8 *buf = sBuffers[gSpecialVar_0x8005 & 3];
    s32 r = -1;

    buf[0] = MOVEMENT_ACTION_STEP_END;
    if (mover != NULL)
    {
        if (toPlayer)
            r = BuildPath(mover, player->currentCoords.x, player->currentCoords.y, TRUE, gSpecialVar_0x8006, gSpecialVar_0x8007, DIR_NONE, buf);
        else
            r = BuildPath(mover, gSpecialVar_0x8008 + MAP_OFFSET, gSpecialVar_0x8009 + MAP_OFFSET,
                          (gSpecialVar_0x8007 & SN_MOVE_ADJACENT) != 0, gSpecialVar_0x8006, gSpecialVar_0x8007, gSpecialVar_0x800A, buf);
    }
    if (r < 0 && (gSpecialVar_0x8007 & SN_MOVE_EMOTE))
    {
        buf[0] = MOVEMENT_ACTION_EMOTE_EXCLAMATION_MARK;
        buf[1] = MOVEMENT_ACTION_STEP_END;
    }
    gSpecialVar_Result = (r < 0) ? 0xFFFF : r;
}

void SinnohPathToPlayer(void)
{
    DoPath(TRUE);
}

void SinnohPathTo(void)
{
    DoPath(FALSE);
}

// El jugador mira hacia el objeto VAR_0x8004 (para responder cuando alguien le habla).
void SinnohPlayerFaceObject(void)
{
    struct ObjectEvent *o = GetMover(gSpecialVar_0x8004);
    struct ObjectEvent *player = &gObjectEvents[gPlayerAvatar.objectEventId];
    u8 *buf = sBuffers[gSpecialVar_0x8005 & 3];
    u32 face;
    buf[0] = MOVEMENT_ACTION_STEP_END;
    if (o == NULL)
        return;
    if (abs(o->currentCoords.x - player->currentCoords.x) > abs(o->currentCoords.y - player->currentCoords.y))
        face = (o->currentCoords.x > player->currentCoords.x) ? DIR_EAST : DIR_WEST;
    else
        face = (o->currentCoords.y > player->currentCoords.y) ? DIR_SOUTH : DIR_NORTH;
    buf[0] = MOVEMENT_ACTION_FACE_DOWN + face - 1;
    buf[1] = MOVEMENT_ACTION_STEP_END;
}

// Posición del objeto VAR_0x8004 en VAR_0x8008 / VAR_0x8009 (coordenadas del mapa).
void SinnohGetObjectPos(void)
{
    struct ObjectEvent *o = GetMover(gSpecialVar_0x8004);
    if (o == NULL)
        return;
    gSpecialVar_0x8008 = o->currentCoords.x - MAP_OFFSET;
    gSpecialVar_0x8009 = o->currentCoords.y - MAP_OFFSET;
}

// Makes the object in VAR_0x8004 the one being talked to, for scenes that start from a
// trigger and then share the script of a conversation (faceplayer, VAR_LAST_TALKED).
void SinnohSelectObject(void)
{
    struct ObjectEvent *o = GetMover(gSpecialVar_0x8004);
    if (o == NULL)
        return;
    gSelectedObjectEvent = o - gObjectEvents;
    gSpecialVar_LastTalked = o->localId;
}

// Pastoria Gym: the depth of the pool (VAR_0x8004: 0 low, 1 middle, 2 high) is one layout for each state.
// The layout id is part of the save, and entering the Gym brings the middle one back.
static const u16 sPastoriaWaterLayouts[] =
{
    LAYOUT_PASTORIA_CITY_GYM_LOW,
    LAYOUT_PASTORIA_CITY_GYM,
    LAYOUT_PASTORIA_CITY_GYM_HIGH,
};

bool8 SinnohPastoriaWaterIsDifferent(void)
{
    return gSaveBlock1Ptr->mapLayoutId != sPastoriaWaterLayouts[gSpecialVar_0x8004];
}

void SinnohPastoriaSetWater(void)
{
    SetCurrentMapLayout(sPastoriaWaterLayouts[gSpecialVar_0x8004]);
    InitMap();
    DrawWholeMapView();
}

// Sunyshore Gym: each room has one layout for every quarter turn of its gears.
static const u16 sSunyshoreGearLayouts[][4] =
{
    { LAYOUT_SUNYSHORE_CITY_GYM, LAYOUT_SUNYSHORE_CITY_GYM_TURN1, LAYOUT_SUNYSHORE_CITY_GYM_TURN2, LAYOUT_SUNYSHORE_CITY_GYM_TURN3 },
    { LAYOUT_SUNYSHORE_CITY_GYM_ROOM2, LAYOUT_SUNYSHORE_CITY_GYM_ROOM2_TURN1, LAYOUT_SUNYSHORE_CITY_GYM_ROOM2_TURN2, LAYOUT_SUNYSHORE_CITY_GYM_ROOM2_TURN3 },
    { LAYOUT_SUNYSHORE_CITY_GYM_ROOM3, LAYOUT_SUNYSHORE_CITY_GYM_ROOM3_TURN1, LAYOUT_SUNYSHORE_CITY_GYM_ROOM3_TURN2, LAYOUT_SUNYSHORE_CITY_GYM_ROOM3_TURN3 },
};

// VAR_0x8004: how many quarter turns
void SinnohTurnSunyshoreGears(void)
{
    u32 room, turn;

    for (room = 0; room < ARRAY_COUNT(sSunyshoreGearLayouts); room++)
    {
        for (turn = 0; turn < 4; turn++)
        {
            if (gSaveBlock1Ptr->mapLayoutId == sSunyshoreGearLayouts[room][turn])
            {
                SetCurrentMapLayout(sSunyshoreGearLayouts[room][(turn + gSpecialVar_0x8004) % 4]);
                InitMap();
                DrawWholeMapView();
                return;
            }
        }
    }
}

// Interiors that have a different shape since version 1.2.
static const u16 sNewShapeMaps[] =
{
    MAP_OREBURGH_CITY_GYM,
    MAP_ETERNA_CITY_GYM,
    MAP_HEARTHOME_CITY_GYM,
    MAP_VEILSTONE_CITY_GYM,
    MAP_PASTORIA_CITY_GYM,
    MAP_CANALAVE_CITY_GYM,
    MAP_SNOWPOINT_CITY_GYM_1F,
    MAP_SNOWPOINT_CITY_GYM_B1F,
    MAP_SUNYSHORE_CITY_GYM,
};

bool32 SinnohIsSaveFromOlderMaps(void)
{
    return VarGet(VAR_SN_MAPS_VERSION) != SINNOH_MAPS_VERSION;
}

// Places that could be entered too early before version 1.3. The way back needs these, too.
#define NEEDS_STRENGTH      (1 << 0)
#define NEEDS_CLIMB         (1 << 1)
#define NEEDS_STORY_END     (1 << 2) // the Distortion World is over
#define OPEN_WITH_PSYDUCK   (1 << 3) // or there is the way through Route 210

static const struct {
    u16 map;
    u16 needs;
} sClosedPlaces[] =
{
    {MAP_CELESTIC_TOWN,                   NEEDS_STRENGTH | OPEN_WITH_PSYDUCK},
    {MAP_CELESTIC_TOWN_HOUSE1,            NEEDS_STRENGTH | OPEN_WITH_PSYDUCK},
    {MAP_CELESTIC_TOWN_HOUSE2,            NEEDS_STRENGTH | OPEN_WITH_PSYDUCK},
    {MAP_CELESTIC_TOWN_HOUSE3,            NEEDS_STRENGTH | OPEN_WITH_PSYDUCK},
    {MAP_CELESTIC_TOWN_HOUSE4,            NEEDS_STRENGTH | OPEN_WITH_PSYDUCK},
    {MAP_CELESTIC_TOWN_POKEMON_CENTER_1F, NEEDS_STRENGTH | OPEN_WITH_PSYDUCK},
    {MAP_CELESTIC_TOWN_POKEMON_CENTER_2F, NEEDS_STRENGTH | OPEN_WITH_PSYDUCK},
    {MAP_CELESTIC_TOWN_RUINS,             NEEDS_STRENGTH | OPEN_WITH_PSYDUCK},
    {MAP_ROUTE210_NORTH,                  NEEDS_STRENGTH | OPEN_WITH_PSYDUCK},
    {MAP_ROUTE211_EAST,                   NEEDS_STRENGTH | OPEN_WITH_PSYDUCK},
    {MAP_MT_CORONET_1F_NORTH_ROOM1,       NEEDS_STRENGTH},
    {MAP_MT_CORONET_1F_NORTH_ROOM2,       NEEDS_STRENGTH},
    {MAP_MT_CORONET_B1F,                  NEEDS_STRENGTH},
    {MAP_ICEBERG_RUINS,                   NEEDS_STRENGTH},
    {MAP_ROUTE216,                        NEEDS_STRENGTH},
    {MAP_ROUTE216_HOUSE,                  NEEDS_STRENGTH},
    {MAP_ROUTE217,                        NEEDS_STRENGTH},
    {MAP_ROUTE217_HOUSE1,                 NEEDS_STRENGTH},
    {MAP_ROUTE217_HOUSE2,                 NEEDS_STRENGTH},
    {MAP_ACUITY_LAKEFRONT,                NEEDS_STRENGTH},
    {MAP_SNOWPOINT_CITY,                  NEEDS_STRENGTH},
    {MAP_SNOWPOINT_CITY_GYM_1F,           NEEDS_STRENGTH},
    {MAP_SNOWPOINT_CITY_GYM_B1F,          NEEDS_STRENGTH},
    {MAP_SNOWPOINT_CITY_HOUSE1,           NEEDS_STRENGTH},
    {MAP_SNOWPOINT_CITY_HOUSE2,           NEEDS_STRENGTH},
    {MAP_SNOWPOINT_CITY_MART,             NEEDS_STRENGTH},
    {MAP_SNOWPOINT_CITY_POKEMON_CENTER_1F, NEEDS_STRENGTH},
    {MAP_SNOWPOINT_CITY_POKEMON_CENTER_2F, NEEDS_STRENGTH},
    {MAP_LAKE_ACUITY,                     NEEDS_STRENGTH | NEEDS_CLIMB},
    {MAP_LAKE_ACUITY_LOW_WATER,           NEEDS_STRENGTH | NEEDS_CLIMB},
    {MAP_MT_CORONET_1F_TUNNEL_ROOM,       NEEDS_STRENGTH | NEEDS_CLIMB},
    {MAP_MT_CORONET_2F,                   NEEDS_STRENGTH | NEEDS_CLIMB},
    {MAP_MT_CORONET_3F,                   NEEDS_STRENGTH | NEEDS_CLIMB},
    {MAP_MT_CORONET_4F_ROOM1,             NEEDS_STRENGTH | NEEDS_CLIMB},
    {MAP_MT_CORONET_4F_ROOM3,             NEEDS_STRENGTH | NEEDS_CLIMB},
    {MAP_MT_CORONET_5F,                   NEEDS_STRENGTH | NEEDS_CLIMB},
    {MAP_MT_CORONET_6F,                   NEEDS_STRENGTH | NEEDS_CLIMB},
    {MAP_MT_CORONET_OUTSIDE_NORTH,        NEEDS_STRENGTH | NEEDS_CLIMB},
    {MAP_MT_CORONET_OUTSIDE_SOUTH,        NEEDS_STRENGTH | NEEDS_CLIMB},
    {MAP_SPEAR_PILLAR,                    NEEDS_STRENGTH | NEEDS_CLIMB},
    {MAP_SPRING_PATH,                     NEEDS_STORY_END},
    {MAP_SENDOFF_SPRING,                  NEEDS_STORY_END | NEEDS_CLIMB},
    {MAP_TURNBACK_CAVE_ENTRANCE,          NEEDS_STORY_END | NEEDS_CLIMB},
    {MAP_TURNBACK_CAVE_ROOM1,             NEEDS_STORY_END | NEEDS_CLIMB},
    {MAP_TURNBACK_CAVE_ROOM2,             NEEDS_STORY_END | NEEDS_CLIMB},
    {MAP_TURNBACK_CAVE_ROOM3,             NEEDS_STORY_END | NEEDS_CLIMB},
    {MAP_TURNBACK_CAVE_PILLAR1,           NEEDS_STORY_END | NEEDS_CLIMB},
    {MAP_TURNBACK_CAVE_PILLAR2,           NEEDS_STORY_END | NEEDS_CLIMB},
    {MAP_TURNBACK_CAVE_PILLAR3,           NEEDS_STORY_END | NEEDS_CLIMB},
    {MAP_TURNBACK_CAVE_GIRATINA_ROOM,     NEEDS_STORY_END | NEEDS_CLIMB},
};

static bool32 IsPlaceClosed(const struct WarpData *place, s32 x, s32 y)
{
    u32 i, needs, map = (place->mapGroup << 8) | place->mapNum;

    for (i = 0; i < ARRAY_COUNT(sClosedPlaces); i++)
    {
        if (map == sClosedPlaces[i].map)
            break;
    }
    if (i == ARRAY_COUNT(sClosedPlaces))
        return FALSE;
    // The part of the cave next to Route 211's west side is open from the start.
    if (map == MAP_MT_CORONET_1F_NORTH_ROOM1 && y > 21 && (x < 17 || (x < 19 && y < 30)))
        return FALSE;
    needs = sClosedPlaces[i].needs;
    if ((needs & OPEN_WITH_PSYDUCK) && FlagGet(FLAG_SN_PSYDUCK_GONE))
        return FALSE;
    return ((needs & NEEDS_STRENGTH) && !(FlagGet(FLAG_BADGE06_GET) && CheckBagHasItem(ITEM_HM_STRENGTH, 1)))
        || ((needs & NEEDS_CLIMB) && !(FlagGet(FLAG_BADGE07_GET) && CheckBagHasItem(ITEM_HM_ROCK_CLIMB, 1)))
        || ((needs & NEEDS_STORY_END) && VarGet(VAR_SINNOH_STORY) < 33);
}

bool32 SinnohIsPlayerLostInNewMap(void)
{
    u32 i, map = (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;
    u32 oldVersion = VarGet(VAR_SN_MAPS_VERSION);
    u32 closed;

    if (!SinnohIsSaveFromOlderMaps())
        return FALSE;
    closed = IsPlaceClosed(&gSaveBlock1Ptr->location, gSaveBlock1Ptr->pos.x, gSaveBlock1Ptr->pos.y);
    if (closed || IsPlaceClosed(&gSaveBlock1Ptr->lastHealLocation, gSaveBlock1Ptr->lastHealLocation.x, gSaveBlock1Ptr->lastHealLocation.y))
        SetLastHealLocationWarp(FlagGet(FLAG_BADGE03_GET) ? HEAL_LOCATION_HEARTHOME_CITY : HEAL_LOCATION_ETERNA_CITY);
    if (closed)
        return TRUE;
    for (i = 0; i < ARRAY_COUNT(sNewShapeMaps) && oldVersion < 12; i++)
    {
        if (map == sNewShapeMaps[i])
            return TRUE;
    }
    // The floors of the Lost Tower are different since version 1.4.
    if (oldVersion < 14 && gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(MAP_LOST_TOWER_1F)
     && gSaveBlock1Ptr->location.mapNum >= MAP_NUM(MAP_LOST_TOWER_1F) && gSaveBlock1Ptr->location.mapNum <= MAP_NUM(MAP_LOST_TOWER_5F))
        return TRUE;
    return MapGridGetCollisionAt(gSaveBlock1Ptr->pos.x + MAP_OFFSET, gSaveBlock1Ptr->pos.y + MAP_OFFSET) != 0;
}

// Before version 1.7 a Pokémon that can be met only once was gone when it fainted. In Platinum it comes back.
static const struct {
    u16 flag;
    u16 species;
} sOneTimeMons[] =
{
    {FLAG_SN_DONE_DRIFLOON,  SPECIES_DRIFLOON},
    {FLAG_SN_DONE_UXIE,      SPECIES_UXIE},
    {FLAG_SN_DONE_AZELF,     SPECIES_AZELF},
    {FLAG_SN_DONE_DIALGA,    SPECIES_DIALGA},
    {FLAG_SN_DONE_GIRATINA,  SPECIES_GIRATINA},
    {FLAG_SN_DONE_PALKIA,    SPECIES_PALKIA},
    {FLAG_SN_DONE_HEATRAN,   SPECIES_HEATRAN},
    {FLAG_SN_DONE_REGIGIGAS, SPECIES_REGIGIGAS},
    {FLAG_SN_DONE_REGIROCK,  SPECIES_REGIROCK},
    {FLAG_SN_DONE_REGICE,    SPECIES_REGICE},
    {FLAG_SN_DONE_REGISTEEL, SPECIES_REGISTEEL},
    {FLAG_SN_DONE_DARKRAI,   SPECIES_DARKRAI},
    {FLAG_SN_DONE_SHAYMIN,   SPECIES_SHAYMIN},
    {FLAG_SN_DONE_ARCEUS,    SPECIES_ARCEUS},
    {FLAG_SN_DONE_ARTICUNO,  SPECIES_ARTICUNO},
    {FLAG_SN_DONE_ZAPDOS,    SPECIES_ZAPDOS},
    {FLAG_SN_DONE_MOLTRES,   SPECIES_MOLTRES},
    {FLAG_SN_DONE_MEWTWO,    SPECIES_MEWTWO},
    {FLAG_SN_DONE_GROUDON,   SPECIES_GROUDON},
    {FLAG_SN_DONE_KYOGRE,    SPECIES_KYOGRE},
    {FLAG_SN_DONE_RAYQUAZA,  SPECIES_RAYQUAZA},
    {FLAG_SN_DONE_LATIAS,    SPECIES_LATIAS},
    {FLAG_SN_DONE_LATIOS,    SPECIES_LATIOS},
    {FLAG_SN_DONE_CELEBI,    SPECIES_CELEBI},
    {FLAG_SN_DONE_JIRACHI,   SPECIES_JIRACHI},
};

static bool32 IsSpeciesCaught(enum Species species)
{
    return GetSetPokedexFlag(SpeciesToNationalPokedexNum(species), FLAG_GET_CAUGHT);
}

static void BringBackOneTimeMons(void)
{
    for (u32 i = 0; i < ARRAY_COUNT(sOneTimeMons); i++)
    {
        if (!IsSpeciesCaught(sOneTimeMons[i].species))
            FlagClear(sOneTimeMons[i].flag);
    }
    if (FlagGet(FLAG_SN_DONE_MESPRIT) && !IsSpeciesCaught(SPECIES_MESPRIT))
        SinnohRestoreRoamer(SPECIES_MESPRIT, 50);
    if (FlagGet(FLAG_SN_DONE_CRESSELIA) && !IsSpeciesCaught(SPECIES_CRESSELIA))
        SinnohRestoreRoamer(SPECIES_CRESSELIA, 50);
}

void SinnohSetMapsVersion(void)
{
    if (VarGet(VAR_SN_MAPS_VERSION) < 15)
        BringBackOneTimeMons();
    VarSet(VAR_SN_MAPS_VERSION, SINNOH_MAPS_VERSION);
    // Nobody sets a clock at the start in Sinnoh: without this berries do not grow and no day ever passes.
    if (!FlagGet(FLAG_SYS_CLOCK_SET))
        InitTimeBasedEvents();
}
