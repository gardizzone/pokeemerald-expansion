#ifndef GUARD_SINNOH_DEX_PLACES_H
#define GUARD_SINNOH_DEX_PLACES_H

// Where, how and when each species can be met in Sinnoh (Pokédex area screen).
enum DexPlaceMethod
{
    DEX_PLACE_LAND,
    DEX_PLACE_SURF,
    DEX_PLACE_OLD_ROD,
    DEX_PLACE_GOOD_ROD,
    DEX_PLACE_SUPER_ROD,
    DEX_PLACE_HONEY,
    DEX_PLACE_GIFT,
    DEX_PLACE_EGG,
    DEX_PLACE_TRADE,
    DEX_PLACE_SPECIAL,
};

#define DEX_TIME_ANY ((1 << TIMES_OF_DAY_COUNT) - 1)
#define MAX_DEX_PLACES 48

struct DexPlace
{
    u16 mapSec;
    u8 method;
    u8 times;   // bit field of enum TimeOfDay
    u8 percent; // 0 = not shown
};

u32 SinnohAddForeignDexPlaces(u16 species, struct DexPlace *places, u32 count, u32 max, u32 (*add)(struct DexPlace *, u32, u32, u32, u32, u32, u32));
bool32 IsHoneyTreeMon(u16 species);
u32 GetDexPlaces(enum Species species, struct DexPlace *places, u32 max);
void FormatDexPlace(u8 *dest, const struct DexPlace *place, u32 index, u32 count);

#endif // GUARD_SINNOH_DEX_PLACES_H
