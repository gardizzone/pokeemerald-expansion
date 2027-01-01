#include "global.h"
#include "event_data.h"
#include "overworld.h"
#include "region_map.h"
#include "rtc.h"
#include "sinnoh_dex_places.h"
#include "string_util.h"
#include "wild_encounter.h"
#include "constants/characters.h"
#include "constants/maps.h"
#include "constants/region_map_sections.h"
#include "data/sinnoh_dex_places.h"

static const u8 sLandChance[] = {20, 20, 10, 10, 10, 10, 5, 5, 4, 4, 1, 1};
static const u8 sWaterChance[] = {60, 30, 5, 4, 1};
static const u8 sFishingChance[] = {70, 30, 60, 20, 20, 40, 40, 15, 4, 1};
STATIC_ASSERT(ARRAY_COUNT(sLandChance) == NUM_LAND_MONS_ENCOUNTER_SLOTS, DexLandSlots);
STATIC_ASSERT(ARRAY_COUNT(sWaterChance) == NUM_WATER_MONS_ENCOUNTER_SLOTS, DexWaterSlots);
STATIC_ASSERT(ARRAY_COUNT(sFishingChance) == NUM_FISHING_MONS_ENCOUNTER_SLOTS, DexFishingSlots);

static u32 AddPlace(struct DexPlace *places, u32 count, u32 max, u32 mapSec, u32 method, u32 times, u32 percent)
{
    u32 i;
    // Floors and halves of the same place are shown once, with the best chance
    for (i = 0; i < count; i++)
    {
        if (places[i].mapSec == mapSec && places[i].method == method)
        {
            places[i].times |= times;
            if (places[i].percent < percent)
                places[i].percent = percent;
            return count;
        }
    }
    if (count >= max)
        return count;
    places[count].mapSec = mapSec;
    places[count].method = method;
    places[count].times = times;
    places[count].percent = percent;
    return count + 1;
}

static u32 SlotChance(const struct WildPokemonInfo *info, const u8 *chances, u32 first, u32 last, u16 species)
{
    u32 i, chance = 0;
    if (info == NULL)
        return 0;
    for (i = first; i < last; i++)
    {
        if (info->wildPokemon[i].species == species)
            chance += chances[i];
    }
    return chance;
}

u32 GetDexPlaces(enum Species species, struct DexPlace *places, u32 max)
{
    static const u8 sRodFirstSlot[] = {0, 2, 5, NUM_FISHING_MONS_ENCOUNTER_SLOTS};
    u32 i, j, time, chance, count = 0;

    for (i = 0; gWildMonHeaders[i].mapGroup != MAP_GROUP(MAP_UNDEFINED); i++)
    {
        const struct WildEncounterTypes *base = &gWildMonHeaders[i].encounterTypes[OW_TIME_OF_DAY_FALLBACK];
        u32 mapSec;
        // The maps of Sinnoh are the first groups: the old Hoenn and Kanto tables are not used
        if (gWildMonHeaders[i].mapGroup >= MAP_GROUP(MAP_PETALBURG_CITY))
            continue;
        mapSec = Overworld_GetMapHeaderByGroupAndId(gWildMonHeaders[i].mapGroup, gWildMonHeaders[i].mapNum)->regionMapSectionId;
        for (time = 0; time < TIMES_OF_DAY_COUNT; time++)
        {
            const struct WildPokemonInfo *land = gWildMonHeaders[i].encounterTypes[GenConfigTimeOfDay(time)].landMonsInfo;
            if (land == NULL)
                land = base->landMonsInfo;
            chance = SlotChance(land, sLandChance, 0, NUM_LAND_MONS_ENCOUNTER_SLOTS, species);
            if (chance != 0)
                count = AddPlace(places, count, max, mapSec, DEX_PLACE_LAND, 1 << time, chance);
        }
        chance = SlotChance(base->waterMonsInfo, sWaterChance, 0, NUM_WATER_MONS_ENCOUNTER_SLOTS, species);
        if (chance != 0)
            count = AddPlace(places, count, max, mapSec, DEX_PLACE_SURF, DEX_TIME_ANY, chance);
        for (j = 0; j < 3; j++)
        {
            chance = SlotChance(base->fishingMonsInfo, sFishingChance, sRodFirstSlot[j], sRodFirstSlot[j + 1], species);
            if (chance != 0)
                count = AddPlace(places, count, max, mapSec, DEX_PLACE_OLD_ROD + j, DEX_TIME_ANY, chance);
        }
    }
    if (IsGreatMarshDailyMon(species))
        count = AddPlace(places, count, max, MAPSEC_GREAT_MARSH, DEX_PLACE_LAND, DEX_TIME_ANY, 10);

    for (i = 0; i < ARRAY_COUNT(sSinnohSpecialPlaces); i++)
    {
        if (sSinnohSpecialPlaces[i].species == species)
            count = AddPlace(places, count, max, Overworld_GetMapHeaderByGroupAndId(sSinnohSpecialPlaces[i].map >> 8, sSinnohSpecialPlaces[i].map & 0xFF)->regionMapSectionId, sSinnohSpecialPlaces[i].method, DEX_TIME_ANY, 0);
    }
    if (IsHoneyTreeMon(species))
    {
        for (i = 0; i < ARRAY_COUNT(sSinnohHoneyMaps); i++)
            count = AddPlace(places, count, max, Overworld_GetMapHeaderByGroupAndId(sSinnohHoneyMaps[i] >> 8, sSinnohHoneyMaps[i] & 0xFF)->regionMapSectionId, DEX_PLACE_HONEY, DEX_TIME_ANY, 0);
    }
    return SinnohAddForeignDexPlaces(species, places, count, max, AddPlace);
}

void FormatDexPlace(u8 *dest, const struct DexPlace *place, u32 index, u32 count)
{
    static const u8 *const sMethods[] =
    {
        [DEX_PLACE_LAND]      = COMPOUND_STRING("Walk"),
        [DEX_PLACE_SURF]      = COMPOUND_STRING("Surf"),
        [DEX_PLACE_OLD_ROD]   = COMPOUND_STRING("Old Rod"),
        [DEX_PLACE_GOOD_ROD]  = COMPOUND_STRING("Good Rod"),
        [DEX_PLACE_SUPER_ROD] = COMPOUND_STRING("Super Rod"),
        [DEX_PLACE_HONEY]     = COMPOUND_STRING("Honey tree"),
        [DEX_PLACE_GIFT]      = COMPOUND_STRING("Gift"),
        [DEX_PLACE_EGG]       = COMPOUND_STRING("Egg"),
        [DEX_PLACE_TRADE]     = COMPOUND_STRING("Trade"),
        [DEX_PLACE_SPECIAL]   = COMPOUND_STRING("Special"),
    };
    bool32 morning = (place->times >> TIME_MORNING) & 1, day = (place->times >> TIME_DAY) & 1, night = (place->times >> TIME_NIGHT) & 1;

    if (count > 1)
    {
        dest = StringCopy(dest, COMPOUND_STRING("{A_BUTTON}"));
        dest = ConvertIntToDecimalStringN(dest, index + 1, STR_CONV_MODE_LEFT_ALIGN, 2);
        *dest++ = CHAR_SLASH;
        dest = ConvertIntToDecimalStringN(dest, count, STR_CONV_MODE_LEFT_ALIGN, 2);
        *dest++ = CHAR_SPACE;
    }
    dest = GetMapName(dest, place->mapSec, 0);
    dest = StringCopy(dest, COMPOUND_STRING(": "));
    dest = StringCopy(dest, sMethods[place->method]);
    if (place->percent != 0)
    {
        *dest++ = CHAR_SPACE;
        dest = ConvertIntToDecimalStringN(dest, min(place->percent, 100), STR_CONV_MODE_LEFT_ALIGN, 3);
        *dest++ = CHAR_PERCENT;
    }
    if (!(morning && day && night))
    {
        dest = StringCopy(dest, COMPOUND_STRING(", "));
        if (morning)
            dest = StringCopy(dest, COMPOUND_STRING("morn."));
        if (day)
        {
            if (morning)
                *dest++ = CHAR_SLASH;
            dest = StringCopy(dest, COMPOUND_STRING("day"));
        }
        if (night)
        {
            if (morning || day)
                *dest++ = CHAR_SLASH;
            dest = StringCopy(dest, COMPOUND_STRING("night"));
        }
    }
    *dest = EOS;
}
