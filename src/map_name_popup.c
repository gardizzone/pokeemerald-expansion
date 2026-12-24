#include "global.h"
#include "battle_pyramid.h"
#include "bg.h"
#include "event_data.h"
#include "field_weather.h"
#include "gpu_regs.h"
#include "graphics.h"
#include "international_string_util.h"
#include "main.h"
#include "menu.h"
#include "map_name_popup.h"
#include "palette.h"
#include "region_map.h"
#include "rtc.h"
#include "start_menu.h"
#include "strings.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "constants/battle_frontier.h"
#include "constants/layouts.h"
#include "constants/map_types.h"
#include "constants/region_map_sections.h"
#include "constants/weather.h"
#include "config/general.h"
#include "config/overworld.h"

// enums
enum MapPopUp_Themes
{
    MAPPOPUP_THEME_WOOD,
    MAPPOPUP_THEME_MARBLE,
    MAPPOPUP_THEME_STONE,
    MAPPOPUP_THEME_BRICK,
    MAPPOPUP_THEME_UNDERWATER,
    MAPPOPUP_THEME_STONE2,
    // One per place in Sinnoh
    MAPPOPUP_THEME_TWINLEAF_TOWN,
    MAPPOPUP_THEME_SANDGEM_TOWN,
    MAPPOPUP_THEME_JUBILIFE_CITY,
    MAPPOPUP_THEME_OREBURGH_CITY,
    MAPPOPUP_THEME_FLOAROMA_TOWN,
    MAPPOPUP_THEME_ETERNA_CITY,
    MAPPOPUP_THEME_HEARTHOME_CITY,
    MAPPOPUP_THEME_SOLACEON_TOWN,
    MAPPOPUP_THEME_CELESTIC_TOWN,
    MAPPOPUP_THEME_VEILSTONE_CITY,
    MAPPOPUP_THEME_PASTORIA_CITY,
    MAPPOPUP_THEME_CANALAVE_CITY,
    MAPPOPUP_THEME_SNOWPOINT_CITY,
    MAPPOPUP_THEME_SUNYSHORE_CITY,
    MAPPOPUP_THEME_POKEMON_LEAGUE,
    MAPPOPUP_THEME_ROUTE_201,
    MAPPOPUP_THEME_ROUTE_202,
    MAPPOPUP_THEME_ROUTE_203,
    MAPPOPUP_THEME_ROUTE_204,
    MAPPOPUP_THEME_ROUTE_205,
    MAPPOPUP_THEME_ROUTE_206,
    MAPPOPUP_THEME_ROUTE_207,
    MAPPOPUP_THEME_ROUTE_208,
    MAPPOPUP_THEME_ROUTE_209,
    MAPPOPUP_THEME_ROUTE_210,
    MAPPOPUP_THEME_ROUTE_211,
    MAPPOPUP_THEME_ROUTE_212,
    MAPPOPUP_THEME_ROUTE_213,
    MAPPOPUP_THEME_ROUTE_214,
    MAPPOPUP_THEME_ROUTE_215,
    MAPPOPUP_THEME_ROUTE_216,
    MAPPOPUP_THEME_ROUTE_217,
    MAPPOPUP_THEME_ROUTE_218,
    MAPPOPUP_THEME_ROUTE_219,
    MAPPOPUP_THEME_ROUTE_220,
    MAPPOPUP_THEME_ROUTE_221,
    MAPPOPUP_THEME_ROUTE_222,
    MAPPOPUP_THEME_ROUTE_223,
    MAPPOPUP_THEME_ROUTE_224,
    MAPPOPUP_THEME_ROUTE_225,
    MAPPOPUP_THEME_ROUTE_226,
    MAPPOPUP_THEME_ROUTE_227,
    MAPPOPUP_THEME_ROUTE_228,
    MAPPOPUP_THEME_ROUTE_229,
    MAPPOPUP_THEME_ROUTE_230,
    MAPPOPUP_THEME_FIGHT_AREA,
    MAPPOPUP_THEME_SURVIVAL_AREA,
    MAPPOPUP_THEME_RESORT_AREA,
    MAPPOPUP_THEME_LAKE_VERITY,
    MAPPOPUP_THEME_LAKE_VALOR,
    MAPPOPUP_THEME_LAKE_ACUITY,
    MAPPOPUP_THEME_VERITY_LAKEFRONT,
    MAPPOPUP_THEME_VALOR_LAKEFRONT,
    MAPPOPUP_THEME_ACUITY_LAKEFRONT,
    MAPPOPUP_THEME_OREBURGH_GATE,
    MAPPOPUP_THEME_OREBURGH_MINE,
    MAPPOPUP_THEME_RAVAGED_PATH,
    MAPPOPUP_THEME_FLOAROMA_MEADOW,
    MAPPOPUP_THEME_VALLEY_WINDWORKS,
    MAPPOPUP_THEME_FUEGO_IRONWORKS,
    MAPPOPUP_THEME_ETERNA_FOREST,
    MAPPOPUP_THEME_OLD_CHATEAU,
    MAPPOPUP_THEME_WAYWARD_CAVE,
    MAPPOPUP_THEME_MT_CORONET,
    MAPPOPUP_THEME_MT_STARK,
    MAPPOPUP_THEME_IRON_ISLAND,
    MAPPOPUP_THEME_AMITY_SQUARE,
    MAPPOPUP_THEME_GREAT_MARSH,
    MAPPOPUP_THEME_TROPHY_GARDEN,
    MAPPOPUP_THEME_SPRING_PATH,
    MAPPOPUP_THEME_SENDOFF_SPRING,
    MAPPOPUP_THEME_TURNBACK_CAVE,
    MAPPOPUP_THEME_MANIAC_TUNNEL,
    MAPPOPUP_THEME_SOLACEON_RUINS,
    MAPPOPUP_THEME_SNOWPOINT_TEMPLE,
    MAPPOPUP_THEME_VICTORY_ROAD,
    MAPPOPUP_THEME_SPEAR_PILLAR,
    MAPPOPUP_THEME_HALL_OF_ORIGIN,
    MAPPOPUP_THEME_DISTORTION_WORLD,
    MAPPOPUP_THEME_FLOWER_PARADISE,
    MAPPOPUP_THEME_SEABREAK_PATH,
    MAPPOPUP_THEME_FULLMOON_ISLAND,
    MAPPOPUP_THEME_NEWMOON_ISLAND,
    MAPPOPUP_THEME_ICEBERG_RUINS,
    MAPPOPUP_THEME_IRON_RUINS,
    MAPPOPUP_THEME_ROCK_PEAK_RUINS,
};

enum MapPopUp_Themes_BW
{
    MAPPOPUP_THEME_BW_DEFAULT,
};

// static functions
static void Task_MapNamePopUpWindow(u8 taskId);
static void UpdateSecondaryPopUpWindow(u8 secondaryPopUpWindowId);
static void ShowMapNamePopUpWindow(void);
static void LoadMapNamePopUpWindowBg(void);

// EWRAM
EWRAM_DATA u8 gPopupTaskId = 0;

// .rodata
static const u8 sMapPopUp_Table[][960] =
{
    [MAPPOPUP_THEME_WOOD]       = INCGFX_U8("graphics/map_popup/wood.png", ".4bpp"),
    [MAPPOPUP_THEME_MARBLE]     = INCGFX_U8("graphics/map_popup/marble.png", ".4bpp"),
    [MAPPOPUP_THEME_STONE]      = INCGFX_U8("graphics/map_popup/stone.png", ".4bpp"),
    [MAPPOPUP_THEME_BRICK]      = INCGFX_U8("graphics/map_popup/brick.png", ".4bpp"),
    [MAPPOPUP_THEME_UNDERWATER] = INCGFX_U8("graphics/map_popup/underwater.png", ".4bpp"),
    [MAPPOPUP_THEME_STONE2]     = INCGFX_U8("graphics/map_popup/stone2.png", ".4bpp"),
    [MAPPOPUP_THEME_TWINLEAF_TOWN]    = INCGFX_U8("graphics/map_popup/sinnoh/twinleaf_town.png", ".4bpp"),
    [MAPPOPUP_THEME_SANDGEM_TOWN]     = INCGFX_U8("graphics/map_popup/sinnoh/sandgem_town.png", ".4bpp"),
    [MAPPOPUP_THEME_JUBILIFE_CITY]    = INCGFX_U8("graphics/map_popup/sinnoh/jubilife_city.png", ".4bpp"),
    [MAPPOPUP_THEME_OREBURGH_CITY]    = INCGFX_U8("graphics/map_popup/sinnoh/oreburgh_city.png", ".4bpp"),
    [MAPPOPUP_THEME_FLOAROMA_TOWN]    = INCGFX_U8("graphics/map_popup/sinnoh/floaroma_town.png", ".4bpp"),
    [MAPPOPUP_THEME_ETERNA_CITY]      = INCGFX_U8("graphics/map_popup/sinnoh/eterna_city.png", ".4bpp"),
    [MAPPOPUP_THEME_HEARTHOME_CITY]   = INCGFX_U8("graphics/map_popup/sinnoh/hearthome_city.png", ".4bpp"),
    [MAPPOPUP_THEME_SOLACEON_TOWN]    = INCGFX_U8("graphics/map_popup/sinnoh/solaceon_town.png", ".4bpp"),
    [MAPPOPUP_THEME_CELESTIC_TOWN]    = INCGFX_U8("graphics/map_popup/sinnoh/celestic_town.png", ".4bpp"),
    [MAPPOPUP_THEME_VEILSTONE_CITY]   = INCGFX_U8("graphics/map_popup/sinnoh/veilstone_city.png", ".4bpp"),
    [MAPPOPUP_THEME_PASTORIA_CITY]    = INCGFX_U8("graphics/map_popup/sinnoh/pastoria_city.png", ".4bpp"),
    [MAPPOPUP_THEME_CANALAVE_CITY]    = INCGFX_U8("graphics/map_popup/sinnoh/canalave_city.png", ".4bpp"),
    [MAPPOPUP_THEME_SNOWPOINT_CITY]   = INCGFX_U8("graphics/map_popup/sinnoh/snowpoint_city.png", ".4bpp"),
    [MAPPOPUP_THEME_SUNYSHORE_CITY]   = INCGFX_U8("graphics/map_popup/sinnoh/sunyshore_city.png", ".4bpp"),
    [MAPPOPUP_THEME_POKEMON_LEAGUE]   = INCGFX_U8("graphics/map_popup/sinnoh/pokemon_league.png", ".4bpp"),
    [MAPPOPUP_THEME_ROUTE_201]        = INCGFX_U8("graphics/map_popup/sinnoh/route_201.png", ".4bpp"),
    [MAPPOPUP_THEME_ROUTE_202]        = INCGFX_U8("graphics/map_popup/sinnoh/route_202.png", ".4bpp"),
    [MAPPOPUP_THEME_ROUTE_203]        = INCGFX_U8("graphics/map_popup/sinnoh/route_203.png", ".4bpp"),
    [MAPPOPUP_THEME_ROUTE_204]        = INCGFX_U8("graphics/map_popup/sinnoh/route_204.png", ".4bpp"),
    [MAPPOPUP_THEME_ROUTE_205]        = INCGFX_U8("graphics/map_popup/sinnoh/route_205.png", ".4bpp"),
    [MAPPOPUP_THEME_ROUTE_206]        = INCGFX_U8("graphics/map_popup/sinnoh/route_206.png", ".4bpp"),
    [MAPPOPUP_THEME_ROUTE_207]        = INCGFX_U8("graphics/map_popup/sinnoh/route_207.png", ".4bpp"),
    [MAPPOPUP_THEME_ROUTE_208]        = INCGFX_U8("graphics/map_popup/sinnoh/route_208.png", ".4bpp"),
    [MAPPOPUP_THEME_ROUTE_209]        = INCGFX_U8("graphics/map_popup/sinnoh/route_209.png", ".4bpp"),
    [MAPPOPUP_THEME_ROUTE_210]        = INCGFX_U8("graphics/map_popup/sinnoh/route_210.png", ".4bpp"),
    [MAPPOPUP_THEME_ROUTE_211]        = INCGFX_U8("graphics/map_popup/sinnoh/route_211.png", ".4bpp"),
    [MAPPOPUP_THEME_ROUTE_212]        = INCGFX_U8("graphics/map_popup/sinnoh/route_212.png", ".4bpp"),
    [MAPPOPUP_THEME_ROUTE_213]        = INCGFX_U8("graphics/map_popup/sinnoh/route_213.png", ".4bpp"),
    [MAPPOPUP_THEME_ROUTE_214]        = INCGFX_U8("graphics/map_popup/sinnoh/route_214.png", ".4bpp"),
    [MAPPOPUP_THEME_ROUTE_215]        = INCGFX_U8("graphics/map_popup/sinnoh/route_215.png", ".4bpp"),
    [MAPPOPUP_THEME_ROUTE_216]        = INCGFX_U8("graphics/map_popup/sinnoh/route_216.png", ".4bpp"),
    [MAPPOPUP_THEME_ROUTE_217]        = INCGFX_U8("graphics/map_popup/sinnoh/route_217.png", ".4bpp"),
    [MAPPOPUP_THEME_ROUTE_218]        = INCGFX_U8("graphics/map_popup/sinnoh/route_218.png", ".4bpp"),
    [MAPPOPUP_THEME_ROUTE_219]        = INCGFX_U8("graphics/map_popup/sinnoh/route_219.png", ".4bpp"),
    [MAPPOPUP_THEME_ROUTE_220]        = INCGFX_U8("graphics/map_popup/sinnoh/route_220.png", ".4bpp"),
    [MAPPOPUP_THEME_ROUTE_221]        = INCGFX_U8("graphics/map_popup/sinnoh/route_221.png", ".4bpp"),
    [MAPPOPUP_THEME_ROUTE_222]        = INCGFX_U8("graphics/map_popup/sinnoh/route_222.png", ".4bpp"),
    [MAPPOPUP_THEME_ROUTE_223]        = INCGFX_U8("graphics/map_popup/sinnoh/route_223.png", ".4bpp"),
    [MAPPOPUP_THEME_ROUTE_224]        = INCGFX_U8("graphics/map_popup/sinnoh/route_224.png", ".4bpp"),
    [MAPPOPUP_THEME_ROUTE_225]        = INCGFX_U8("graphics/map_popup/sinnoh/route_225.png", ".4bpp"),
    [MAPPOPUP_THEME_ROUTE_226]        = INCGFX_U8("graphics/map_popup/sinnoh/route_226.png", ".4bpp"),
    [MAPPOPUP_THEME_ROUTE_227]        = INCGFX_U8("graphics/map_popup/sinnoh/route_227.png", ".4bpp"),
    [MAPPOPUP_THEME_ROUTE_228]        = INCGFX_U8("graphics/map_popup/sinnoh/route_228.png", ".4bpp"),
    [MAPPOPUP_THEME_ROUTE_229]        = INCGFX_U8("graphics/map_popup/sinnoh/route_229.png", ".4bpp"),
    [MAPPOPUP_THEME_ROUTE_230]        = INCGFX_U8("graphics/map_popup/sinnoh/route_230.png", ".4bpp"),
    [MAPPOPUP_THEME_FIGHT_AREA]       = INCGFX_U8("graphics/map_popup/sinnoh/fight_area.png", ".4bpp"),
    [MAPPOPUP_THEME_SURVIVAL_AREA]    = INCGFX_U8("graphics/map_popup/sinnoh/survival_area.png", ".4bpp"),
    [MAPPOPUP_THEME_RESORT_AREA]      = INCGFX_U8("graphics/map_popup/sinnoh/resort_area.png", ".4bpp"),
    [MAPPOPUP_THEME_LAKE_VERITY]      = INCGFX_U8("graphics/map_popup/sinnoh/lake_verity.png", ".4bpp"),
    [MAPPOPUP_THEME_LAKE_VALOR]       = INCGFX_U8("graphics/map_popup/sinnoh/lake_valor.png", ".4bpp"),
    [MAPPOPUP_THEME_LAKE_ACUITY]      = INCGFX_U8("graphics/map_popup/sinnoh/lake_acuity.png", ".4bpp"),
    [MAPPOPUP_THEME_VERITY_LAKEFRONT] = INCGFX_U8("graphics/map_popup/sinnoh/verity_lakefront.png", ".4bpp"),
    [MAPPOPUP_THEME_VALOR_LAKEFRONT]  = INCGFX_U8("graphics/map_popup/sinnoh/valor_lakefront.png", ".4bpp"),
    [MAPPOPUP_THEME_ACUITY_LAKEFRONT] = INCGFX_U8("graphics/map_popup/sinnoh/acuity_lakefront.png", ".4bpp"),
    [MAPPOPUP_THEME_OREBURGH_GATE]    = INCGFX_U8("graphics/map_popup/sinnoh/oreburgh_gate.png", ".4bpp"),
    [MAPPOPUP_THEME_OREBURGH_MINE]    = INCGFX_U8("graphics/map_popup/sinnoh/oreburgh_mine.png", ".4bpp"),
    [MAPPOPUP_THEME_RAVAGED_PATH]     = INCGFX_U8("graphics/map_popup/sinnoh/ravaged_path.png", ".4bpp"),
    [MAPPOPUP_THEME_FLOAROMA_MEADOW]  = INCGFX_U8("graphics/map_popup/sinnoh/floaroma_meadow.png", ".4bpp"),
    [MAPPOPUP_THEME_VALLEY_WINDWORKS] = INCGFX_U8("graphics/map_popup/sinnoh/valley_windworks.png", ".4bpp"),
    [MAPPOPUP_THEME_FUEGO_IRONWORKS]  = INCGFX_U8("graphics/map_popup/sinnoh/fuego_ironworks.png", ".4bpp"),
    [MAPPOPUP_THEME_ETERNA_FOREST]    = INCGFX_U8("graphics/map_popup/sinnoh/eterna_forest.png", ".4bpp"),
    [MAPPOPUP_THEME_OLD_CHATEAU]      = INCGFX_U8("graphics/map_popup/sinnoh/old_chateau.png", ".4bpp"),
    [MAPPOPUP_THEME_WAYWARD_CAVE]     = INCGFX_U8("graphics/map_popup/sinnoh/wayward_cave.png", ".4bpp"),
    [MAPPOPUP_THEME_MT_CORONET]       = INCGFX_U8("graphics/map_popup/sinnoh/mt_coronet.png", ".4bpp"),
    [MAPPOPUP_THEME_MT_STARK]         = INCGFX_U8("graphics/map_popup/sinnoh/mt_stark.png", ".4bpp"),
    [MAPPOPUP_THEME_IRON_ISLAND]      = INCGFX_U8("graphics/map_popup/sinnoh/iron_island.png", ".4bpp"),
    [MAPPOPUP_THEME_AMITY_SQUARE]     = INCGFX_U8("graphics/map_popup/sinnoh/amity_square.png", ".4bpp"),
    [MAPPOPUP_THEME_GREAT_MARSH]      = INCGFX_U8("graphics/map_popup/sinnoh/great_marsh.png", ".4bpp"),
    [MAPPOPUP_THEME_TROPHY_GARDEN]    = INCGFX_U8("graphics/map_popup/sinnoh/trophy_garden.png", ".4bpp"),
    [MAPPOPUP_THEME_SPRING_PATH]      = INCGFX_U8("graphics/map_popup/sinnoh/spring_path.png", ".4bpp"),
    [MAPPOPUP_THEME_SENDOFF_SPRING]   = INCGFX_U8("graphics/map_popup/sinnoh/sendoff_spring.png", ".4bpp"),
    [MAPPOPUP_THEME_TURNBACK_CAVE]    = INCGFX_U8("graphics/map_popup/sinnoh/turnback_cave.png", ".4bpp"),
    [MAPPOPUP_THEME_MANIAC_TUNNEL]    = INCGFX_U8("graphics/map_popup/sinnoh/maniac_tunnel.png", ".4bpp"),
    [MAPPOPUP_THEME_SOLACEON_RUINS]   = INCGFX_U8("graphics/map_popup/sinnoh/solaceon_ruins.png", ".4bpp"),
    [MAPPOPUP_THEME_SNOWPOINT_TEMPLE] = INCGFX_U8("graphics/map_popup/sinnoh/snowpoint_temple.png", ".4bpp"),
    [MAPPOPUP_THEME_VICTORY_ROAD]     = INCGFX_U8("graphics/map_popup/sinnoh/victory_road.png", ".4bpp"),
    [MAPPOPUP_THEME_SPEAR_PILLAR]     = INCGFX_U8("graphics/map_popup/sinnoh/spear_pillar.png", ".4bpp"),
    [MAPPOPUP_THEME_HALL_OF_ORIGIN]   = INCGFX_U8("graphics/map_popup/sinnoh/hall_of_origin.png", ".4bpp"),
    [MAPPOPUP_THEME_DISTORTION_WORLD] = INCGFX_U8("graphics/map_popup/sinnoh/distortion_world.png", ".4bpp"),
    [MAPPOPUP_THEME_FLOWER_PARADISE]  = INCGFX_U8("graphics/map_popup/sinnoh/flower_paradise.png", ".4bpp"),
    [MAPPOPUP_THEME_SEABREAK_PATH]    = INCGFX_U8("graphics/map_popup/sinnoh/seabreak_path.png", ".4bpp"),
    [MAPPOPUP_THEME_FULLMOON_ISLAND]  = INCGFX_U8("graphics/map_popup/sinnoh/fullmoon_island.png", ".4bpp"),
    [MAPPOPUP_THEME_NEWMOON_ISLAND]   = INCGFX_U8("graphics/map_popup/sinnoh/newmoon_island.png", ".4bpp"),
    [MAPPOPUP_THEME_ICEBERG_RUINS]    = INCGFX_U8("graphics/map_popup/sinnoh/iceberg_ruins.png", ".4bpp"),
    [MAPPOPUP_THEME_IRON_RUINS]       = INCGFX_U8("graphics/map_popup/sinnoh/iron_ruins.png", ".4bpp"),
    [MAPPOPUP_THEME_ROCK_PEAK_RUINS]  = INCGFX_U8("graphics/map_popup/sinnoh/rock_peak_ruins.png", ".4bpp"),
};

static const u8 sMapPopUp_OutlineTable[][960] =
{
    [MAPPOPUP_THEME_WOOD]       = INCGFX_U8("graphics/map_popup/wood_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_MARBLE]     = INCGFX_U8("graphics/map_popup/marble_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_STONE]      = INCGFX_U8("graphics/map_popup/stone_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_BRICK]      = INCGFX_U8("graphics/map_popup/brick_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_UNDERWATER] = INCGFX_U8("graphics/map_popup/underwater_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_STONE2]     = INCGFX_U8("graphics/map_popup/stone2_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_TWINLEAF_TOWN]    = INCGFX_U8("graphics/map_popup/sinnoh/twinleaf_town_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_SANDGEM_TOWN]     = INCGFX_U8("graphics/map_popup/sinnoh/sandgem_town_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_JUBILIFE_CITY]    = INCGFX_U8("graphics/map_popup/sinnoh/jubilife_city_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_OREBURGH_CITY]    = INCGFX_U8("graphics/map_popup/sinnoh/oreburgh_city_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_FLOAROMA_TOWN]    = INCGFX_U8("graphics/map_popup/sinnoh/floaroma_town_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_ETERNA_CITY]      = INCGFX_U8("graphics/map_popup/sinnoh/eterna_city_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_HEARTHOME_CITY]   = INCGFX_U8("graphics/map_popup/sinnoh/hearthome_city_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_SOLACEON_TOWN]    = INCGFX_U8("graphics/map_popup/sinnoh/solaceon_town_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_CELESTIC_TOWN]    = INCGFX_U8("graphics/map_popup/sinnoh/celestic_town_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_VEILSTONE_CITY]   = INCGFX_U8("graphics/map_popup/sinnoh/veilstone_city_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_PASTORIA_CITY]    = INCGFX_U8("graphics/map_popup/sinnoh/pastoria_city_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_CANALAVE_CITY]    = INCGFX_U8("graphics/map_popup/sinnoh/canalave_city_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_SNOWPOINT_CITY]   = INCGFX_U8("graphics/map_popup/sinnoh/snowpoint_city_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_SUNYSHORE_CITY]   = INCGFX_U8("graphics/map_popup/sinnoh/sunyshore_city_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_POKEMON_LEAGUE]   = INCGFX_U8("graphics/map_popup/sinnoh/pokemon_league_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_ROUTE_201]        = INCGFX_U8("graphics/map_popup/sinnoh/route_201_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_ROUTE_202]        = INCGFX_U8("graphics/map_popup/sinnoh/route_202_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_ROUTE_203]        = INCGFX_U8("graphics/map_popup/sinnoh/route_203_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_ROUTE_204]        = INCGFX_U8("graphics/map_popup/sinnoh/route_204_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_ROUTE_205]        = INCGFX_U8("graphics/map_popup/sinnoh/route_205_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_ROUTE_206]        = INCGFX_U8("graphics/map_popup/sinnoh/route_206_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_ROUTE_207]        = INCGFX_U8("graphics/map_popup/sinnoh/route_207_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_ROUTE_208]        = INCGFX_U8("graphics/map_popup/sinnoh/route_208_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_ROUTE_209]        = INCGFX_U8("graphics/map_popup/sinnoh/route_209_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_ROUTE_210]        = INCGFX_U8("graphics/map_popup/sinnoh/route_210_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_ROUTE_211]        = INCGFX_U8("graphics/map_popup/sinnoh/route_211_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_ROUTE_212]        = INCGFX_U8("graphics/map_popup/sinnoh/route_212_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_ROUTE_213]        = INCGFX_U8("graphics/map_popup/sinnoh/route_213_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_ROUTE_214]        = INCGFX_U8("graphics/map_popup/sinnoh/route_214_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_ROUTE_215]        = INCGFX_U8("graphics/map_popup/sinnoh/route_215_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_ROUTE_216]        = INCGFX_U8("graphics/map_popup/sinnoh/route_216_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_ROUTE_217]        = INCGFX_U8("graphics/map_popup/sinnoh/route_217_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_ROUTE_218]        = INCGFX_U8("graphics/map_popup/sinnoh/route_218_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_ROUTE_219]        = INCGFX_U8("graphics/map_popup/sinnoh/route_219_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_ROUTE_220]        = INCGFX_U8("graphics/map_popup/sinnoh/route_220_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_ROUTE_221]        = INCGFX_U8("graphics/map_popup/sinnoh/route_221_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_ROUTE_222]        = INCGFX_U8("graphics/map_popup/sinnoh/route_222_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_ROUTE_223]        = INCGFX_U8("graphics/map_popup/sinnoh/route_223_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_ROUTE_224]        = INCGFX_U8("graphics/map_popup/sinnoh/route_224_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_ROUTE_225]        = INCGFX_U8("graphics/map_popup/sinnoh/route_225_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_ROUTE_226]        = INCGFX_U8("graphics/map_popup/sinnoh/route_226_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_ROUTE_227]        = INCGFX_U8("graphics/map_popup/sinnoh/route_227_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_ROUTE_228]        = INCGFX_U8("graphics/map_popup/sinnoh/route_228_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_ROUTE_229]        = INCGFX_U8("graphics/map_popup/sinnoh/route_229_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_ROUTE_230]        = INCGFX_U8("graphics/map_popup/sinnoh/route_230_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_FIGHT_AREA]       = INCGFX_U8("graphics/map_popup/sinnoh/fight_area_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_SURVIVAL_AREA]    = INCGFX_U8("graphics/map_popup/sinnoh/survival_area_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_RESORT_AREA]      = INCGFX_U8("graphics/map_popup/sinnoh/resort_area_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_LAKE_VERITY]      = INCGFX_U8("graphics/map_popup/sinnoh/lake_verity_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_LAKE_VALOR]       = INCGFX_U8("graphics/map_popup/sinnoh/lake_valor_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_LAKE_ACUITY]      = INCGFX_U8("graphics/map_popup/sinnoh/lake_acuity_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_VERITY_LAKEFRONT] = INCGFX_U8("graphics/map_popup/sinnoh/verity_lakefront_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_VALOR_LAKEFRONT]  = INCGFX_U8("graphics/map_popup/sinnoh/valor_lakefront_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_ACUITY_LAKEFRONT] = INCGFX_U8("graphics/map_popup/sinnoh/acuity_lakefront_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_OREBURGH_GATE]    = INCGFX_U8("graphics/map_popup/sinnoh/oreburgh_gate_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_OREBURGH_MINE]    = INCGFX_U8("graphics/map_popup/sinnoh/oreburgh_mine_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_RAVAGED_PATH]     = INCGFX_U8("graphics/map_popup/sinnoh/ravaged_path_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_FLOAROMA_MEADOW]  = INCGFX_U8("graphics/map_popup/sinnoh/floaroma_meadow_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_VALLEY_WINDWORKS] = INCGFX_U8("graphics/map_popup/sinnoh/valley_windworks_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_FUEGO_IRONWORKS]  = INCGFX_U8("graphics/map_popup/sinnoh/fuego_ironworks_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_ETERNA_FOREST]    = INCGFX_U8("graphics/map_popup/sinnoh/eterna_forest_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_OLD_CHATEAU]      = INCGFX_U8("graphics/map_popup/sinnoh/old_chateau_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_WAYWARD_CAVE]     = INCGFX_U8("graphics/map_popup/sinnoh/wayward_cave_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_MT_CORONET]       = INCGFX_U8("graphics/map_popup/sinnoh/mt_coronet_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_MT_STARK]         = INCGFX_U8("graphics/map_popup/sinnoh/mt_stark_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_IRON_ISLAND]      = INCGFX_U8("graphics/map_popup/sinnoh/iron_island_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_AMITY_SQUARE]     = INCGFX_U8("graphics/map_popup/sinnoh/amity_square_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_GREAT_MARSH]      = INCGFX_U8("graphics/map_popup/sinnoh/great_marsh_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_TROPHY_GARDEN]    = INCGFX_U8("graphics/map_popup/sinnoh/trophy_garden_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_SPRING_PATH]      = INCGFX_U8("graphics/map_popup/sinnoh/spring_path_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_SENDOFF_SPRING]   = INCGFX_U8("graphics/map_popup/sinnoh/sendoff_spring_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_TURNBACK_CAVE]    = INCGFX_U8("graphics/map_popup/sinnoh/turnback_cave_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_MANIAC_TUNNEL]    = INCGFX_U8("graphics/map_popup/sinnoh/maniac_tunnel_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_SOLACEON_RUINS]   = INCGFX_U8("graphics/map_popup/sinnoh/solaceon_ruins_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_SNOWPOINT_TEMPLE] = INCGFX_U8("graphics/map_popup/sinnoh/snowpoint_temple_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_VICTORY_ROAD]     = INCGFX_U8("graphics/map_popup/sinnoh/victory_road_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_SPEAR_PILLAR]     = INCGFX_U8("graphics/map_popup/sinnoh/spear_pillar_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_HALL_OF_ORIGIN]   = INCGFX_U8("graphics/map_popup/sinnoh/hall_of_origin_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_DISTORTION_WORLD] = INCGFX_U8("graphics/map_popup/sinnoh/distortion_world_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_FLOWER_PARADISE]  = INCGFX_U8("graphics/map_popup/sinnoh/flower_paradise_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_SEABREAK_PATH]    = INCGFX_U8("graphics/map_popup/sinnoh/seabreak_path_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_FULLMOON_ISLAND]  = INCGFX_U8("graphics/map_popup/sinnoh/fullmoon_island_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_NEWMOON_ISLAND]   = INCGFX_U8("graphics/map_popup/sinnoh/newmoon_island_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_ICEBERG_RUINS]    = INCGFX_U8("graphics/map_popup/sinnoh/iceberg_ruins_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_IRON_RUINS]       = INCGFX_U8("graphics/map_popup/sinnoh/iron_ruins_outline.png", ".4bpp"),
    [MAPPOPUP_THEME_ROCK_PEAK_RUINS]  = INCGFX_U8("graphics/map_popup/sinnoh/rock_peak_ruins_outline.png", ".4bpp"),
};

static const u16 sMapPopUp_PaletteTable[][16] =
{
    [MAPPOPUP_THEME_WOOD]       = INCGFX_U16("graphics/map_popup/wood.png", ".gbapal"),
    [MAPPOPUP_THEME_MARBLE]     = INCGFX_U16("graphics/map_popup/marble_outline.png", ".gbapal"),
    [MAPPOPUP_THEME_STONE]      = INCGFX_U16("graphics/map_popup/stone_outline.png", ".gbapal"),
    [MAPPOPUP_THEME_BRICK]      = INCGFX_U16("graphics/map_popup/brick_outline.png", ".gbapal"),
    [MAPPOPUP_THEME_UNDERWATER] = INCGFX_U16("graphics/map_popup/underwater_outline.png", ".gbapal"),
    [MAPPOPUP_THEME_STONE2]     = INCGFX_U16("graphics/map_popup/stone2_outline.png", ".gbapal"),
    [MAPPOPUP_THEME_TWINLEAF_TOWN]    = INCGFX_U16("graphics/map_popup/sinnoh/twinleaf_town.png", ".gbapal"),
    [MAPPOPUP_THEME_SANDGEM_TOWN]     = INCGFX_U16("graphics/map_popup/sinnoh/sandgem_town.png", ".gbapal"),
    [MAPPOPUP_THEME_JUBILIFE_CITY]    = INCGFX_U16("graphics/map_popup/sinnoh/jubilife_city.png", ".gbapal"),
    [MAPPOPUP_THEME_OREBURGH_CITY]    = INCGFX_U16("graphics/map_popup/sinnoh/oreburgh_city.png", ".gbapal"),
    [MAPPOPUP_THEME_FLOAROMA_TOWN]    = INCGFX_U16("graphics/map_popup/sinnoh/floaroma_town.png", ".gbapal"),
    [MAPPOPUP_THEME_ETERNA_CITY]      = INCGFX_U16("graphics/map_popup/sinnoh/eterna_city.png", ".gbapal"),
    [MAPPOPUP_THEME_HEARTHOME_CITY]   = INCGFX_U16("graphics/map_popup/sinnoh/hearthome_city.png", ".gbapal"),
    [MAPPOPUP_THEME_SOLACEON_TOWN]    = INCGFX_U16("graphics/map_popup/sinnoh/solaceon_town.png", ".gbapal"),
    [MAPPOPUP_THEME_CELESTIC_TOWN]    = INCGFX_U16("graphics/map_popup/sinnoh/celestic_town.png", ".gbapal"),
    [MAPPOPUP_THEME_VEILSTONE_CITY]   = INCGFX_U16("graphics/map_popup/sinnoh/veilstone_city.png", ".gbapal"),
    [MAPPOPUP_THEME_PASTORIA_CITY]    = INCGFX_U16("graphics/map_popup/sinnoh/pastoria_city.png", ".gbapal"),
    [MAPPOPUP_THEME_CANALAVE_CITY]    = INCGFX_U16("graphics/map_popup/sinnoh/canalave_city.png", ".gbapal"),
    [MAPPOPUP_THEME_SNOWPOINT_CITY]   = INCGFX_U16("graphics/map_popup/sinnoh/snowpoint_city.png", ".gbapal"),
    [MAPPOPUP_THEME_SUNYSHORE_CITY]   = INCGFX_U16("graphics/map_popup/sinnoh/sunyshore_city.png", ".gbapal"),
    [MAPPOPUP_THEME_POKEMON_LEAGUE]   = INCGFX_U16("graphics/map_popup/sinnoh/pokemon_league.png", ".gbapal"),
    [MAPPOPUP_THEME_ROUTE_201]        = INCGFX_U16("graphics/map_popup/sinnoh/route_201.png", ".gbapal"),
    [MAPPOPUP_THEME_ROUTE_202]        = INCGFX_U16("graphics/map_popup/sinnoh/route_202.png", ".gbapal"),
    [MAPPOPUP_THEME_ROUTE_203]        = INCGFX_U16("graphics/map_popup/sinnoh/route_203.png", ".gbapal"),
    [MAPPOPUP_THEME_ROUTE_204]        = INCGFX_U16("graphics/map_popup/sinnoh/route_204.png", ".gbapal"),
    [MAPPOPUP_THEME_ROUTE_205]        = INCGFX_U16("graphics/map_popup/sinnoh/route_205.png", ".gbapal"),
    [MAPPOPUP_THEME_ROUTE_206]        = INCGFX_U16("graphics/map_popup/sinnoh/route_206.png", ".gbapal"),
    [MAPPOPUP_THEME_ROUTE_207]        = INCGFX_U16("graphics/map_popup/sinnoh/route_207.png", ".gbapal"),
    [MAPPOPUP_THEME_ROUTE_208]        = INCGFX_U16("graphics/map_popup/sinnoh/route_208.png", ".gbapal"),
    [MAPPOPUP_THEME_ROUTE_209]        = INCGFX_U16("graphics/map_popup/sinnoh/route_209.png", ".gbapal"),
    [MAPPOPUP_THEME_ROUTE_210]        = INCGFX_U16("graphics/map_popup/sinnoh/route_210.png", ".gbapal"),
    [MAPPOPUP_THEME_ROUTE_211]        = INCGFX_U16("graphics/map_popup/sinnoh/route_211.png", ".gbapal"),
    [MAPPOPUP_THEME_ROUTE_212]        = INCGFX_U16("graphics/map_popup/sinnoh/route_212.png", ".gbapal"),
    [MAPPOPUP_THEME_ROUTE_213]        = INCGFX_U16("graphics/map_popup/sinnoh/route_213.png", ".gbapal"),
    [MAPPOPUP_THEME_ROUTE_214]        = INCGFX_U16("graphics/map_popup/sinnoh/route_214.png", ".gbapal"),
    [MAPPOPUP_THEME_ROUTE_215]        = INCGFX_U16("graphics/map_popup/sinnoh/route_215.png", ".gbapal"),
    [MAPPOPUP_THEME_ROUTE_216]        = INCGFX_U16("graphics/map_popup/sinnoh/route_216.png", ".gbapal"),
    [MAPPOPUP_THEME_ROUTE_217]        = INCGFX_U16("graphics/map_popup/sinnoh/route_217.png", ".gbapal"),
    [MAPPOPUP_THEME_ROUTE_218]        = INCGFX_U16("graphics/map_popup/sinnoh/route_218.png", ".gbapal"),
    [MAPPOPUP_THEME_ROUTE_219]        = INCGFX_U16("graphics/map_popup/sinnoh/route_219.png", ".gbapal"),
    [MAPPOPUP_THEME_ROUTE_220]        = INCGFX_U16("graphics/map_popup/sinnoh/route_220.png", ".gbapal"),
    [MAPPOPUP_THEME_ROUTE_221]        = INCGFX_U16("graphics/map_popup/sinnoh/route_221.png", ".gbapal"),
    [MAPPOPUP_THEME_ROUTE_222]        = INCGFX_U16("graphics/map_popup/sinnoh/route_222.png", ".gbapal"),
    [MAPPOPUP_THEME_ROUTE_223]        = INCGFX_U16("graphics/map_popup/sinnoh/route_223.png", ".gbapal"),
    [MAPPOPUP_THEME_ROUTE_224]        = INCGFX_U16("graphics/map_popup/sinnoh/route_224.png", ".gbapal"),
    [MAPPOPUP_THEME_ROUTE_225]        = INCGFX_U16("graphics/map_popup/sinnoh/route_225.png", ".gbapal"),
    [MAPPOPUP_THEME_ROUTE_226]        = INCGFX_U16("graphics/map_popup/sinnoh/route_226.png", ".gbapal"),
    [MAPPOPUP_THEME_ROUTE_227]        = INCGFX_U16("graphics/map_popup/sinnoh/route_227.png", ".gbapal"),
    [MAPPOPUP_THEME_ROUTE_228]        = INCGFX_U16("graphics/map_popup/sinnoh/route_228.png", ".gbapal"),
    [MAPPOPUP_THEME_ROUTE_229]        = INCGFX_U16("graphics/map_popup/sinnoh/route_229.png", ".gbapal"),
    [MAPPOPUP_THEME_ROUTE_230]        = INCGFX_U16("graphics/map_popup/sinnoh/route_230.png", ".gbapal"),
    [MAPPOPUP_THEME_FIGHT_AREA]       = INCGFX_U16("graphics/map_popup/sinnoh/fight_area.png", ".gbapal"),
    [MAPPOPUP_THEME_SURVIVAL_AREA]    = INCGFX_U16("graphics/map_popup/sinnoh/survival_area.png", ".gbapal"),
    [MAPPOPUP_THEME_RESORT_AREA]      = INCGFX_U16("graphics/map_popup/sinnoh/resort_area.png", ".gbapal"),
    [MAPPOPUP_THEME_LAKE_VERITY]      = INCGFX_U16("graphics/map_popup/sinnoh/lake_verity.png", ".gbapal"),
    [MAPPOPUP_THEME_LAKE_VALOR]       = INCGFX_U16("graphics/map_popup/sinnoh/lake_valor.png", ".gbapal"),
    [MAPPOPUP_THEME_LAKE_ACUITY]      = INCGFX_U16("graphics/map_popup/sinnoh/lake_acuity.png", ".gbapal"),
    [MAPPOPUP_THEME_VERITY_LAKEFRONT] = INCGFX_U16("graphics/map_popup/sinnoh/verity_lakefront.png", ".gbapal"),
    [MAPPOPUP_THEME_VALOR_LAKEFRONT]  = INCGFX_U16("graphics/map_popup/sinnoh/valor_lakefront.png", ".gbapal"),
    [MAPPOPUP_THEME_ACUITY_LAKEFRONT] = INCGFX_U16("graphics/map_popup/sinnoh/acuity_lakefront.png", ".gbapal"),
    [MAPPOPUP_THEME_OREBURGH_GATE]    = INCGFX_U16("graphics/map_popup/sinnoh/oreburgh_gate.png", ".gbapal"),
    [MAPPOPUP_THEME_OREBURGH_MINE]    = INCGFX_U16("graphics/map_popup/sinnoh/oreburgh_mine.png", ".gbapal"),
    [MAPPOPUP_THEME_RAVAGED_PATH]     = INCGFX_U16("graphics/map_popup/sinnoh/ravaged_path.png", ".gbapal"),
    [MAPPOPUP_THEME_FLOAROMA_MEADOW]  = INCGFX_U16("graphics/map_popup/sinnoh/floaroma_meadow.png", ".gbapal"),
    [MAPPOPUP_THEME_VALLEY_WINDWORKS] = INCGFX_U16("graphics/map_popup/sinnoh/valley_windworks.png", ".gbapal"),
    [MAPPOPUP_THEME_FUEGO_IRONWORKS]  = INCGFX_U16("graphics/map_popup/sinnoh/fuego_ironworks.png", ".gbapal"),
    [MAPPOPUP_THEME_ETERNA_FOREST]    = INCGFX_U16("graphics/map_popup/sinnoh/eterna_forest.png", ".gbapal"),
    [MAPPOPUP_THEME_OLD_CHATEAU]      = INCGFX_U16("graphics/map_popup/sinnoh/old_chateau.png", ".gbapal"),
    [MAPPOPUP_THEME_WAYWARD_CAVE]     = INCGFX_U16("graphics/map_popup/sinnoh/wayward_cave.png", ".gbapal"),
    [MAPPOPUP_THEME_MT_CORONET]       = INCGFX_U16("graphics/map_popup/sinnoh/mt_coronet.png", ".gbapal"),
    [MAPPOPUP_THEME_MT_STARK]         = INCGFX_U16("graphics/map_popup/sinnoh/mt_stark.png", ".gbapal"),
    [MAPPOPUP_THEME_IRON_ISLAND]      = INCGFX_U16("graphics/map_popup/sinnoh/iron_island.png", ".gbapal"),
    [MAPPOPUP_THEME_AMITY_SQUARE]     = INCGFX_U16("graphics/map_popup/sinnoh/amity_square.png", ".gbapal"),
    [MAPPOPUP_THEME_GREAT_MARSH]      = INCGFX_U16("graphics/map_popup/sinnoh/great_marsh.png", ".gbapal"),
    [MAPPOPUP_THEME_TROPHY_GARDEN]    = INCGFX_U16("graphics/map_popup/sinnoh/trophy_garden.png", ".gbapal"),
    [MAPPOPUP_THEME_SPRING_PATH]      = INCGFX_U16("graphics/map_popup/sinnoh/spring_path.png", ".gbapal"),
    [MAPPOPUP_THEME_SENDOFF_SPRING]   = INCGFX_U16("graphics/map_popup/sinnoh/sendoff_spring.png", ".gbapal"),
    [MAPPOPUP_THEME_TURNBACK_CAVE]    = INCGFX_U16("graphics/map_popup/sinnoh/turnback_cave.png", ".gbapal"),
    [MAPPOPUP_THEME_MANIAC_TUNNEL]    = INCGFX_U16("graphics/map_popup/sinnoh/maniac_tunnel.png", ".gbapal"),
    [MAPPOPUP_THEME_SOLACEON_RUINS]   = INCGFX_U16("graphics/map_popup/sinnoh/solaceon_ruins.png", ".gbapal"),
    [MAPPOPUP_THEME_SNOWPOINT_TEMPLE] = INCGFX_U16("graphics/map_popup/sinnoh/snowpoint_temple.png", ".gbapal"),
    [MAPPOPUP_THEME_VICTORY_ROAD]     = INCGFX_U16("graphics/map_popup/sinnoh/victory_road.png", ".gbapal"),
    [MAPPOPUP_THEME_SPEAR_PILLAR]     = INCGFX_U16("graphics/map_popup/sinnoh/spear_pillar.png", ".gbapal"),
    [MAPPOPUP_THEME_HALL_OF_ORIGIN]   = INCGFX_U16("graphics/map_popup/sinnoh/hall_of_origin.png", ".gbapal"),
    [MAPPOPUP_THEME_DISTORTION_WORLD] = INCGFX_U16("graphics/map_popup/sinnoh/distortion_world.png", ".gbapal"),
    [MAPPOPUP_THEME_FLOWER_PARADISE]  = INCGFX_U16("graphics/map_popup/sinnoh/flower_paradise.png", ".gbapal"),
    [MAPPOPUP_THEME_SEABREAK_PATH]    = INCGFX_U16("graphics/map_popup/sinnoh/seabreak_path.png", ".gbapal"),
    [MAPPOPUP_THEME_FULLMOON_ISLAND]  = INCGFX_U16("graphics/map_popup/sinnoh/fullmoon_island.png", ".gbapal"),
    [MAPPOPUP_THEME_NEWMOON_ISLAND]   = INCGFX_U16("graphics/map_popup/sinnoh/newmoon_island.png", ".gbapal"),
    [MAPPOPUP_THEME_ICEBERG_RUINS]    = INCGFX_U16("graphics/map_popup/sinnoh/iceberg_ruins.png", ".gbapal"),
    [MAPPOPUP_THEME_IRON_RUINS]       = INCGFX_U16("graphics/map_popup/sinnoh/iron_ruins.png", ".gbapal"),
    [MAPPOPUP_THEME_ROCK_PEAK_RUINS]  = INCGFX_U16("graphics/map_popup/sinnoh/rock_peak_ruins.png", ".gbapal"),
};

static const u16 sMapPopUp_Palette_Underwater[16] = INCGFX_U16("graphics/map_popup/underwater.pal", ".gbapal");

// -1 in the size excludes MAPSEC_NONE.
// The MAPSEC values for Kanto (between MAPSEC_DYNAMIC and MAPSEC_AQUA_HIDEOUT) are also excluded,
// and this is then handled by subtracting KANTO_MAPSEC_COUNT here and in LoadMapNamePopUpWindowBg.
static const u8 sMapSectionToThemeId[MAPSEC_COUNT - KANTO_MAPSEC_COUNT - 1] =
{
    [MAPSEC_LITTLEROOT_TOWN] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_OLDALE_TOWN] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_DEWFORD_TOWN] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_LAVARIDGE_TOWN] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_FALLARBOR_TOWN] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_VERDANTURF_TOWN] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_PACIFIDLOG_TOWN] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_PETALBURG_CITY] = MAPPOPUP_THEME_BRICK,
    [MAPSEC_SLATEPORT_CITY] = MAPPOPUP_THEME_MARBLE,
    [MAPSEC_MAUVILLE_CITY] = MAPPOPUP_THEME_MARBLE,
    [MAPSEC_RUSTBORO_CITY] = MAPPOPUP_THEME_MARBLE,
    [MAPSEC_FORTREE_CITY] = MAPPOPUP_THEME_BRICK,
    [MAPSEC_LILYCOVE_CITY] = MAPPOPUP_THEME_MARBLE,
    [MAPSEC_MOSSDEEP_CITY] = MAPPOPUP_THEME_BRICK,
    [MAPSEC_SOOTOPOLIS_CITY] = MAPPOPUP_THEME_MARBLE,
    [MAPSEC_EVER_GRANDE_CITY] = MAPPOPUP_THEME_BRICK,
    [MAPSEC_ROUTE_101] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_ROUTE_102] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_ROUTE_103] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_ROUTE_104] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_ROUTE_105] = MAPPOPUP_THEME_UNDERWATER,
    [MAPSEC_ROUTE_106] = MAPPOPUP_THEME_UNDERWATER,
    [MAPSEC_ROUTE_107] = MAPPOPUP_THEME_UNDERWATER,
    [MAPSEC_ROUTE_108] = MAPPOPUP_THEME_UNDERWATER,
    [MAPSEC_ROUTE_109] = MAPPOPUP_THEME_UNDERWATER,
    [MAPSEC_ROUTE_110] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_ROUTE_111] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_ROUTE_112] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_ROUTE_113] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_ROUTE_114] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_ROUTE_115] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_ROUTE_116] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_ROUTE_117] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_ROUTE_118] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_ROUTE_119] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_ROUTE_120] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_ROUTE_121] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_ROUTE_122] = MAPPOPUP_THEME_UNDERWATER,
    [MAPSEC_ROUTE_123] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_ROUTE_124] = MAPPOPUP_THEME_UNDERWATER,
    [MAPSEC_ROUTE_125] = MAPPOPUP_THEME_UNDERWATER,
    [MAPSEC_ROUTE_126] = MAPPOPUP_THEME_UNDERWATER,
    [MAPSEC_ROUTE_127] = MAPPOPUP_THEME_UNDERWATER,
    [MAPSEC_ROUTE_128] = MAPPOPUP_THEME_UNDERWATER,
    [MAPSEC_ROUTE_129] = MAPPOPUP_THEME_UNDERWATER,
    [MAPSEC_ROUTE_130] = MAPPOPUP_THEME_UNDERWATER,
    [MAPSEC_ROUTE_131] = MAPPOPUP_THEME_UNDERWATER,
    [MAPSEC_ROUTE_132] = MAPPOPUP_THEME_UNDERWATER,
    [MAPSEC_ROUTE_133] = MAPPOPUP_THEME_UNDERWATER,
    [MAPSEC_ROUTE_134] = MAPPOPUP_THEME_UNDERWATER,
    [MAPSEC_UNDERWATER_124] = MAPPOPUP_THEME_STONE2,
    [MAPSEC_UNDERWATER_126] = MAPPOPUP_THEME_STONE2,
    [MAPSEC_UNDERWATER_127] = MAPPOPUP_THEME_STONE2,
    [MAPSEC_UNDERWATER_128] = MAPPOPUP_THEME_STONE2,
    [MAPSEC_UNDERWATER_SOOTOPOLIS] = MAPPOPUP_THEME_STONE2,
    [MAPSEC_GRANITE_CAVE] = MAPPOPUP_THEME_STONE,
    [MAPSEC_MT_CHIMNEY] = MAPPOPUP_THEME_STONE,
    [MAPSEC_SAFARI_ZONE] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_BATTLE_FRONTIER] = MAPPOPUP_THEME_MARBLE,
    [MAPSEC_PETALBURG_WOODS] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_RUSTURF_TUNNEL] = MAPPOPUP_THEME_STONE,
    [MAPSEC_ABANDONED_SHIP] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_NEW_MAUVILLE] = MAPPOPUP_THEME_MARBLE,
    [MAPSEC_METEOR_FALLS] = MAPPOPUP_THEME_STONE,
    [MAPSEC_METEOR_FALLS2] = MAPPOPUP_THEME_STONE,
    [MAPSEC_MT_PYRE] = MAPPOPUP_THEME_STONE,
    [MAPSEC_AQUA_HIDEOUT_OLD] = MAPPOPUP_THEME_STONE,
    [MAPSEC_SHOAL_CAVE] = MAPPOPUP_THEME_STONE,
    [MAPSEC_SEAFLOOR_CAVERN] = MAPPOPUP_THEME_STONE,
    [MAPSEC_UNDERWATER_SEAFLOOR_CAVERN] = MAPPOPUP_THEME_STONE2,
    [MAPSEC_VICTORY_ROAD] = MAPPOPUP_THEME_VICTORY_ROAD,
    [MAPSEC_MIRAGE_ISLAND] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_CAVE_OF_ORIGIN] = MAPPOPUP_THEME_STONE,
    [MAPSEC_SOUTHERN_ISLAND] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_FIERY_PATH] = MAPPOPUP_THEME_STONE,
    [MAPSEC_FIERY_PATH2] = MAPPOPUP_THEME_STONE,
    [MAPSEC_JAGGED_PASS] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_JAGGED_PASS2] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_SEALED_CHAMBER] = MAPPOPUP_THEME_STONE,
    [MAPSEC_UNDERWATER_SEALED_CHAMBER] = MAPPOPUP_THEME_STONE2,
    [MAPSEC_SCORCHED_SLAB] = MAPPOPUP_THEME_STONE,
    [MAPSEC_ISLAND_CAVE] = MAPPOPUP_THEME_STONE,
    [MAPSEC_DESERT_RUINS] = MAPPOPUP_THEME_STONE,
    [MAPSEC_ANCIENT_TOMB] = MAPPOPUP_THEME_STONE,
    [MAPSEC_INSIDE_OF_TRUCK] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_SKY_PILLAR] = MAPPOPUP_THEME_STONE,
    [MAPSEC_SECRET_BASE] = MAPPOPUP_THEME_STONE,
    [MAPSEC_DYNAMIC] = MAPPOPUP_THEME_MARBLE,
    [MAPSEC_AQUA_HIDEOUT - KANTO_MAPSEC_COUNT] = MAPPOPUP_THEME_STONE,
    [MAPSEC_MAGMA_HIDEOUT - KANTO_MAPSEC_COUNT] = MAPPOPUP_THEME_STONE,
    [MAPSEC_MIRAGE_TOWER - KANTO_MAPSEC_COUNT] = MAPPOPUP_THEME_STONE,
    [MAPSEC_BIRTH_ISLAND - KANTO_MAPSEC_COUNT] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_FARAWAY_ISLAND - KANTO_MAPSEC_COUNT] = MAPPOPUP_THEME_WOOD,
    [MAPSEC_ARTISAN_CAVE - KANTO_MAPSEC_COUNT] = MAPPOPUP_THEME_STONE,
    [MAPSEC_MARINE_CAVE - KANTO_MAPSEC_COUNT] = MAPPOPUP_THEME_STONE,
    [MAPSEC_UNDERWATER_MARINE_CAVE - KANTO_MAPSEC_COUNT] = MAPPOPUP_THEME_STONE2,
    [MAPSEC_TERRA_CAVE - KANTO_MAPSEC_COUNT] = MAPPOPUP_THEME_STONE,
    [MAPSEC_UNDERWATER_105 - KANTO_MAPSEC_COUNT] = MAPPOPUP_THEME_STONE2,
    [MAPSEC_UNDERWATER_125 - KANTO_MAPSEC_COUNT] = MAPPOPUP_THEME_STONE2,
    [MAPSEC_UNDERWATER_129 - KANTO_MAPSEC_COUNT] = MAPPOPUP_THEME_STONE2,
    [MAPSEC_DESERT_UNDERPASS - KANTO_MAPSEC_COUNT] = MAPPOPUP_THEME_STONE,
    [MAPSEC_ALTERING_CAVE - KANTO_MAPSEC_COUNT] = MAPPOPUP_THEME_STONE,
    [MAPSEC_NAVEL_ROCK - KANTO_MAPSEC_COUNT] = MAPPOPUP_THEME_STONE,
    [MAPSEC_TRAINER_HILL - KANTO_MAPSEC_COUNT] = MAPPOPUP_THEME_MARBLE,
    [MAPSEC_TWINLEAF_TOWN] = MAPPOPUP_THEME_TWINLEAF_TOWN,
    [MAPSEC_SANDGEM_TOWN] = MAPPOPUP_THEME_SANDGEM_TOWN, 
    [MAPSEC_JUBILIFE_CITY] = MAPPOPUP_THEME_JUBILIFE_CITY, 
    [MAPSEC_OREBURGH_CITY] = MAPPOPUP_THEME_OREBURGH_CITY,
    [MAPSEC_FLOAROMA_TOWN] = MAPPOPUP_THEME_FLOAROMA_TOWN, 
    [MAPSEC_ETERNA_CITY] = MAPPOPUP_THEME_ETERNA_CITY,
    [MAPSEC_HEARTHOME_CITY] = MAPPOPUP_THEME_HEARTHOME_CITY,
    [MAPSEC_SOLACEON_TOWN] = MAPPOPUP_THEME_SOLACEON_TOWN,
    [MAPSEC_CELESTIC_TOWN] = MAPPOPUP_THEME_CELESTIC_TOWN,
    [MAPSEC_VEILSTONE_CITY] = MAPPOPUP_THEME_VEILSTONE_CITY,
    [MAPSEC_PASTORIA_CITY] = MAPPOPUP_THEME_PASTORIA_CITY,
    [MAPSEC_CANALAVE_CITY] = MAPPOPUP_THEME_CANALAVE_CITY,
    [MAPSEC_SNOWPOINT_CITY] = MAPPOPUP_THEME_SNOWPOINT_CITY,
    [MAPSEC_SUNYSHORE_CITY] = MAPPOPUP_THEME_SUNYSHORE_CITY,
    [MAPSEC_ROUTE_201] = MAPPOPUP_THEME_ROUTE_201, 
    [MAPSEC_ROUTE_202] = MAPPOPUP_THEME_ROUTE_202,
    [MAPSEC_ROUTE_203] = MAPPOPUP_THEME_ROUTE_203,
    [MAPSEC_ROUTE_204] = MAPPOPUP_THEME_ROUTE_204,
    [MAPSEC_ROUTE_205] = MAPPOPUP_THEME_ROUTE_205,
    [MAPSEC_ROUTE_206] = MAPPOPUP_THEME_ROUTE_206,
    [MAPSEC_ROUTE_207] = MAPPOPUP_THEME_ROUTE_207,
    [MAPSEC_ROUTE_208] = MAPPOPUP_THEME_ROUTE_208, 
    [MAPSEC_ROUTE_209] = MAPPOPUP_THEME_ROUTE_209, 
    [MAPSEC_ROUTE_210] = MAPPOPUP_THEME_ROUTE_210, 
    [MAPSEC_ROUTE_211] = MAPPOPUP_THEME_ROUTE_211,
    [MAPSEC_ROUTE_212] = MAPPOPUP_THEME_ROUTE_212, 
    [MAPSEC_ROUTE_213] = MAPPOPUP_THEME_ROUTE_213,
    [MAPSEC_ROUTE_214] = MAPPOPUP_THEME_ROUTE_214, 
    [MAPSEC_ROUTE_215] = MAPPOPUP_THEME_ROUTE_215,
    [MAPSEC_ROUTE_216] = MAPPOPUP_THEME_ROUTE_216,
    [MAPSEC_ROUTE_217] = MAPPOPUP_THEME_ROUTE_217, 
    [MAPSEC_ROUTE_218] = MAPPOPUP_THEME_ROUTE_218, 
    [MAPSEC_ROUTE_219] = MAPPOPUP_THEME_ROUTE_219, 
    [MAPSEC_ROUTE_220] = MAPPOPUP_THEME_ROUTE_220, 
    [MAPSEC_ROUTE_221] = MAPPOPUP_THEME_ROUTE_221, 
    [MAPSEC_ROUTE_222] = MAPPOPUP_THEME_ROUTE_222,
    [MAPSEC_ROUTE_223] = MAPPOPUP_THEME_ROUTE_223,
    [MAPSEC_ROUTE_224] = MAPPOPUP_THEME_ROUTE_224,
    [MAPSEC_ROUTE_225] = MAPPOPUP_THEME_ROUTE_225,
    [MAPSEC_ROUTE_226] = MAPPOPUP_THEME_ROUTE_226, 
    [MAPSEC_ROUTE_227] = MAPPOPUP_THEME_ROUTE_227,
    [MAPSEC_ROUTE_228] = MAPPOPUP_THEME_ROUTE_228,
    [MAPSEC_ROUTE_229] = MAPPOPUP_THEME_ROUTE_229, 
    [MAPSEC_ROUTE_230] = MAPPOPUP_THEME_ROUTE_230, 
    [MAPSEC_FIGHT_AREA] = MAPPOPUP_THEME_FIGHT_AREA,
    [MAPSEC_SURVIVAL_AREA] = MAPPOPUP_THEME_SURVIVAL_AREA,
    [MAPSEC_RESORT_AREA] = MAPPOPUP_THEME_RESORT_AREA,
    [MAPSEC_LAKE_VERITY] = MAPPOPUP_THEME_LAKE_VERITY,
    [MAPSEC_LAKE_VALOR] = MAPPOPUP_THEME_LAKE_VALOR,
    [MAPSEC_LAKE_ACUITY] = MAPPOPUP_THEME_LAKE_ACUITY,
    [MAPSEC_OREBURGH_GATE] = MAPPOPUP_THEME_OREBURGH_GATE,
    [MAPSEC_OREBURGH_MINE] = MAPPOPUP_THEME_OREBURGH_MINE,
    [MAPSEC_RAVAGED_PATH] = MAPPOPUP_THEME_RAVAGED_PATH,
    [MAPSEC_FLOAROMA_MEADOW] = MAPPOPUP_THEME_FLOAROMA_MEADOW,
    [MAPSEC_VALLEY_WINDWORKS] = MAPPOPUP_THEME_VALLEY_WINDWORKS,
    [MAPSEC_FUEGO_IRONWORKS] = MAPPOPUP_THEME_FUEGO_IRONWORKS,
    [MAPSEC_ETERNA_FOREST] = MAPPOPUP_THEME_ETERNA_FOREST,
    [MAPSEC_OLD_CHATEAU] = MAPPOPUP_THEME_OLD_CHATEAU,
    [MAPSEC_WAYWARD_CAVE] = MAPPOPUP_THEME_WAYWARD_CAVE,
    [MAPSEC_MT_CORONET] = MAPPOPUP_THEME_MT_CORONET,
    [MAPSEC_MT_STARK] = MAPPOPUP_THEME_MT_STARK,
    [MAPSEC_IRON_ISLAND] = MAPPOPUP_THEME_IRON_ISLAND,
    [MAPSEC_POKEMON_LEAGUE] = MAPPOPUP_THEME_POKEMON_LEAGUE,
    [MAPSEC_VERITY_LAKEFRONT] = MAPPOPUP_THEME_VERITY_LAKEFRONT,
    [MAPSEC_VALOR_LAKEFRONT] = MAPPOPUP_THEME_VALOR_LAKEFRONT,
    [MAPSEC_ACUITY_LAKEFRONT] = MAPPOPUP_THEME_ACUITY_LAKEFRONT,
    [MAPSEC_AMITY_SQUARE] = MAPPOPUP_THEME_AMITY_SQUARE,
    [MAPSEC_GREAT_MARSH] = MAPPOPUP_THEME_GREAT_MARSH,
    [MAPSEC_TROPHY_GARDEN] = MAPPOPUP_THEME_TROPHY_GARDEN,
    [MAPSEC_SPRING_PATH] = MAPPOPUP_THEME_SPRING_PATH,
    [MAPSEC_SENDOFF_SPRING] = MAPPOPUP_THEME_SENDOFF_SPRING,
    [MAPSEC_TURNBACK_CAVE] = MAPPOPUP_THEME_TURNBACK_CAVE,
    [MAPSEC_MANIAC_TUNNEL] = MAPPOPUP_THEME_MANIAC_TUNNEL,
    [MAPSEC_SOLACEON_RUINS] = MAPPOPUP_THEME_SOLACEON_RUINS,
    [MAPSEC_SNOWPOINT_TEMPLE] = MAPPOPUP_THEME_SNOWPOINT_TEMPLE,
    [MAPSEC_SPEAR_PILLAR] = MAPPOPUP_THEME_SPEAR_PILLAR,
    [MAPSEC_HALL_OF_ORIGIN] = MAPPOPUP_THEME_HALL_OF_ORIGIN,
    [MAPSEC_DISTORTION_WORLD] = MAPPOPUP_THEME_DISTORTION_WORLD,
    [MAPSEC_FLOWER_PARADISE] = MAPPOPUP_THEME_FLOWER_PARADISE,
    [MAPSEC_SEABREAK_PATH] = MAPPOPUP_THEME_SEABREAK_PATH,
    [MAPSEC_FULLMOON_ISLAND] = MAPPOPUP_THEME_FULLMOON_ISLAND,
    [MAPSEC_NEWMOON_ISLAND] = MAPPOPUP_THEME_NEWMOON_ISLAND,
    [MAPSEC_ICEBERG_RUINS] = MAPPOPUP_THEME_ICEBERG_RUINS,
    [MAPSEC_IRON_RUINS] = MAPPOPUP_THEME_IRON_RUINS,
    [MAPSEC_ROCK_PEAK_RUINS] = MAPPOPUP_THEME_ROCK_PEAK_RUINS,
};

#if OW_POPUP_GENERATION == GEN_5
// Gen5 assets
static const u8 sMapPopUpTilesPrimary_BW[] = INCGFX_U8("graphics/map_popup/bw/bw_primary.png", ".4bpp");
static const u8 sMapPopUpTilesSecondary_BW[] = INCGFX_U8("graphics/map_popup/bw/bw_secondary.png", ".4bpp");
static const u16 sMapPopUpTilesPalette_BW_Black[16] = INCGFX_U16("graphics/map_popup/bw/black.pal", ".gbapal");
static const u16 sMapPopUpTilesPalette_BW_White[16] = INCGFX_U16("graphics/map_popup/bw/white.pal", ".gbapal");
#else
static const u8 sMapPopUpTilesPrimary_BW[] = {0};
static const u8 sMapPopUpTilesSecondary_BW[] = {0};
static const u16 sMapPopUpTilesPalette_BW_Black[] = {0};
static const u16 sMapPopUpTilesPalette_BW_White[] = {0};
#endif

static const u8 sRegionMapSectionId_To_PopUpThemeIdMapping_BW[] =
{
    [MAPSEC_LITTLEROOT_TOWN] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_OLDALE_TOWN] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_DEWFORD_TOWN] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_LAVARIDGE_TOWN] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_FALLARBOR_TOWN] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_VERDANTURF_TOWN] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_PACIFIDLOG_TOWN] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_PETALBURG_CITY] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_SLATEPORT_CITY] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_MAUVILLE_CITY] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_RUSTBORO_CITY] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_FORTREE_CITY] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_LILYCOVE_CITY] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_MOSSDEEP_CITY] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_SOOTOPOLIS_CITY] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_EVER_GRANDE_CITY] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_101] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_102] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_103] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_104] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_105] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_106] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_107] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_108] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_109] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_110] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_111] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_112] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_113] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_114] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_115] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_116] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_117] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_118] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_119] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_120] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_121] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_122] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_123] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_124] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_125] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_126] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_127] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_128] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_129] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_130] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_131] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_132] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_133] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_134] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_UNDERWATER_124] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_UNDERWATER_126] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_UNDERWATER_127] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_UNDERWATER_128] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_UNDERWATER_SOOTOPOLIS] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_GRANITE_CAVE] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_MT_CHIMNEY] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_SAFARI_ZONE] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_BATTLE_FRONTIER] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_PETALBURG_WOODS] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_RUSTURF_TUNNEL] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ABANDONED_SHIP] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_NEW_MAUVILLE] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_METEOR_FALLS] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_METEOR_FALLS2] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_MT_PYRE] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_AQUA_HIDEOUT_OLD] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_SHOAL_CAVE] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_SEAFLOOR_CAVERN] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_UNDERWATER_SEAFLOOR_CAVERN] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_VICTORY_ROAD] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_MIRAGE_ISLAND] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_CAVE_OF_ORIGIN] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_SOUTHERN_ISLAND] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_FIERY_PATH] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_FIERY_PATH2] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_JAGGED_PASS] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_JAGGED_PASS2] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_SEALED_CHAMBER] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_UNDERWATER_SEALED_CHAMBER] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_SCORCHED_SLAB] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ISLAND_CAVE] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_DESERT_RUINS] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ANCIENT_TOMB] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_INSIDE_OF_TRUCK] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_SKY_PILLAR] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_SECRET_BASE] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_DYNAMIC] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_AQUA_HIDEOUT] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_MAGMA_HIDEOUT] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_MIRAGE_TOWER] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_BIRTH_ISLAND] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_FARAWAY_ISLAND] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ARTISAN_CAVE] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_MARINE_CAVE] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_UNDERWATER_MARINE_CAVE] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_TERRA_CAVE] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_UNDERWATER_105] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_UNDERWATER_125] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_UNDERWATER_129] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_DESERT_UNDERPASS] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ALTERING_CAVE] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_NAVEL_ROCK] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_TRAINER_HILL] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_TWINLEAF_TOWN] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_SANDGEM_TOWN] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_JUBILIFE_CITY] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_OREBURGH_CITY] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_FLOAROMA_TOWN] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ETERNA_CITY] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_HEARTHOME_CITY] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_SOLACEON_TOWN] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_CELESTIC_TOWN] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_VEILSTONE_CITY] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_PASTORIA_CITY] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_CANALAVE_CITY] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_SNOWPOINT_CITY] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_SUNYSHORE_CITY] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_201] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_202] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_203] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_204] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_205] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_206] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_207] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_208] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_209] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_210] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_211] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_212] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_213] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_214] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_215] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_216] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_217] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_218] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_219] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_220] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_221] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_222] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_223] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_224] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_225] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_226] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_227] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_228] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_229] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ROUTE_230] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_FIGHT_AREA] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_SURVIVAL_AREA] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_RESORT_AREA] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_LAKE_VERITY] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_LAKE_VALOR] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_LAKE_ACUITY] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_OREBURGH_GATE] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_OREBURGH_MINE] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_RAVAGED_PATH] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_FLOAROMA_MEADOW] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_VALLEY_WINDWORKS] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_FUEGO_IRONWORKS] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ETERNA_FOREST] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_OLD_CHATEAU] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_WAYWARD_CAVE] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_MT_CORONET] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_MT_STARK] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_IRON_ISLAND] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_POKEMON_LEAGUE] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_VERITY_LAKEFRONT] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_VALOR_LAKEFRONT] = MAPPOPUP_THEME_BW_DEFAULT,
    [MAPSEC_ACUITY_LAKEFRONT] = MAPPOPUP_THEME_BW_DEFAULT,
};

static const u8 sText_PyramidFloor1[] = _("PYRAMID FLOOR 1");
static const u8 sText_PyramidFloor2[] = _("PYRAMID FLOOR 2");
static const u8 sText_PyramidFloor3[] = _("PYRAMID FLOOR 3");
static const u8 sText_PyramidFloor4[] = _("PYRAMID FLOOR 4");
static const u8 sText_PyramidFloor5[] = _("PYRAMID FLOOR 5");
static const u8 sText_PyramidFloor6[] = _("PYRAMID FLOOR 6");
static const u8 sText_PyramidFloor7[] = _("PYRAMID FLOOR 7");
static const u8 sText_Pyramid[] = _("PYRAMID");

static const u8 *const sBattlePyramid_MapHeaderStrings[FRONTIER_STAGES_PER_CHALLENGE + 1] =
{
    sText_PyramidFloor1,
    sText_PyramidFloor2,
    sText_PyramidFloor3,
    sText_PyramidFloor4,
    sText_PyramidFloor5,
    sText_PyramidFloor6,
    sText_PyramidFloor7,
    sText_Pyramid,
};

static bool8 UNUSED StartMenu_ShowMapNamePopup(void)
{
    HideStartMenu();
    ShowMapNamePopup();
    return TRUE;
}

// States and data defines for Task_MapNamePopUpWindow
enum {
    STATE_SLIDE_IN,
    STATE_WAIT,
    STATE_SLIDE_OUT,
    STATE_UNUSED,
    STATE_ERASE,
    STATE_END,
    STATE_PRINT, // For some reason the first state is numerically last.
};

#define POPUP_OFFSCREEN_Y  ((OW_POPUP_GENERATION == GEN_5) ? 24 : 40)
#define POPUP_SLIDE_SPEED  2

#define tState         data[0]
#define tOnscreenTimer data[1]
#define tYOffset       data[2]
#define tIncomingPopUp data[3]
#define tPrintTimer    data[4]

void ShowMapNamePopup(void)
{
    if (FlagGet(FLAG_HIDE_MAP_NAME_POPUP) != TRUE)
    {
        if (!FuncIsActiveTask(Task_MapNamePopUpWindow))
        {
            // New pop up window
            if (OW_POPUP_GENERATION == GEN_5)
            {
                gPopupTaskId = CreateTask(Task_MapNamePopUpWindow, 100);

                if (OW_POPUP_BW_ALPHA_BLEND && !IsWeatherAlphaBlend())
                    SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_TGT1_BG0 | BLDCNT_TGT2_ALL | BLDCNT_EFFECT_BLEND);
            }
            else
            {
                gPopupTaskId = CreateTask(Task_MapNamePopUpWindow, 90);
                SetGpuReg(REG_OFFSET_BG0VOFS, POPUP_OFFSCREEN_Y);
            }

            gTasks[gPopupTaskId].tState = STATE_PRINT;
            gTasks[gPopupTaskId].tYOffset = POPUP_OFFSCREEN_Y;
        }
        else
        {
            // There's already a pop up window running.
            // Hurry the old pop up offscreen so the new one can appear.
            if (gTasks[gPopupTaskId].tState != STATE_SLIDE_OUT)
                gTasks[gPopupTaskId].tState = STATE_SLIDE_OUT;
            gTasks[gPopupTaskId].tIncomingPopUp = TRUE;
        }
    }
}

static void Task_MapNamePopUpWindow(u8 taskId)
{
    struct Task *task = &gTasks[taskId];

    switch (task->tState)
    {
    case STATE_PRINT:
        // Wait, then create and print the pop up window
        if (++task->tPrintTimer > 30)
        {
            task->tState = STATE_SLIDE_IN;
            task->tPrintTimer = 0;
            ShowMapNamePopUpWindow();
            if (OW_POPUP_GENERATION == GEN_5)
            {
                EnableInterrupts(INTR_FLAG_HBLANK);
                SetHBlankCallback(HBlankCB_DoublePopupWindow);
            }
        }
        break;
    case STATE_SLIDE_IN:
        // Slide the window onscreen.
        task->tYOffset -= POPUP_SLIDE_SPEED;
        if (task->tYOffset <= 0 )
        {
            task->tYOffset = 0;
            task->tState = STATE_WAIT;
            gTasks[gPopupTaskId].tOnscreenTimer = 0;
        }
        break;
    case STATE_WAIT:
        // Wait while the window is fully onscreen.
        if (++task->tOnscreenTimer > 120)
        {
            task->tOnscreenTimer = 0;
            task->tState = STATE_SLIDE_OUT;
        }
        break;
    case STATE_SLIDE_OUT:
        // Slide the window offscreen.
        task->tYOffset += POPUP_SLIDE_SPEED;
        if (task->tYOffset >= POPUP_OFFSCREEN_Y)
        {
            task->tYOffset = POPUP_OFFSCREEN_Y;
            if (task->tIncomingPopUp)
            {
                // A new pop up window is incoming,
                // return to the first state to show it.
                task->tState = STATE_PRINT;
                task->tPrintTimer = 0;
                task->tIncomingPopUp = FALSE;
            }
            else
            {
                task->tState = STATE_ERASE;
                return;
            }
        }
        break;
    case STATE_ERASE:
        ClearStdWindowAndFrame(GetMapNamePopUpWindowId(), TRUE);
        if (OW_POPUP_GENERATION == GEN_5)
            ClearStdWindowAndFrame(GetSecondaryPopUpWindowId(), TRUE);
        task->tState = STATE_END;
        break;
    case STATE_END:
        HideMapNamePopUpWindow();
        return;
    }
    if (OW_POPUP_GENERATION != GEN_5)
        SetGpuReg(REG_OFFSET_BG0VOFS, task->tYOffset);
}

void HideMapNamePopUpWindow(void)
{
    if (FuncIsActiveTask(Task_MapNamePopUpWindow))
    {
    #ifdef UBFIX
        if (GetMapNamePopUpWindowId() != WINDOW_NONE)
    #endif // UBFIX
        {
            ClearStdWindowAndFrame(GetMapNamePopUpWindowId(), TRUE);
            RemoveMapNamePopUpWindow();
        }

        if (OW_POPUP_GENERATION == GEN_5)
        {
            if (GetSecondaryPopUpWindowId() != WINDOW_NONE)
            {
                ClearStdWindowAndFrame(GetSecondaryPopUpWindowId(), TRUE);
                RemoveSecondaryPopUpWindow();
            }

            DisableInterrupts(INTR_FLAG_HBLANK);
            SetHBlankCallback(NULL);

            if (OW_POPUP_BW_ALPHA_BLEND && !IsWeatherAlphaBlend())
            {
                SetGpuReg(REG_OFFSET_WININ, WININ_WIN0_BG_ALL | WININ_WIN0_OBJ | WININ_WIN1_BG_ALL | WININ_WIN1_OBJ);
                SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_TGT2_BG1 | BLDCNT_TGT2_BG2 | BLDCNT_TGT2_BG3 | BLDCNT_TGT2_OBJ | BLDCNT_EFFECT_BLEND);
                SetGpuReg(REG_OFFSET_BLDALPHA, BLDALPHA_BLEND(8, 10));
            }
        }

        SetGpuReg_ForcedBlank(REG_OFFSET_BG0VOFS, 0);
        DestroyTask(gPopupTaskId);
    }
}

static void UpdateSecondaryPopUpWindow(u8 secondaryPopUpWindowId)
{
    u8 mapDisplayHeader[24];
    u8 *withoutPrefixPtr = &(mapDisplayHeader[0]);

    if (OW_POPUP_BW_TIME_MODE != OW_POPUP_BW_TIME_NONE)
    {
        RtcCalcLocalTime();
        FormatDecimalTimeWithoutSeconds(withoutPrefixPtr, gLocalTime.hours, gLocalTime.minutes, OW_POPUP_BW_TIME_MODE == OW_POPUP_BW_TIME_24_HR);
        AddTextPrinterParameterized(secondaryPopUpWindowId, FONT_SMALL, mapDisplayHeader, GetStringRightAlignXOffset(FONT_SMALL, mapDisplayHeader, DISPLAY_WIDTH) - 5, 8, TEXT_SKIP_DRAW, NULL);
    }
    CopyWindowToVram(secondaryPopUpWindowId, COPYWIN_FULL);
}

static void MapNamePopupAppendFloorNum(u8 *map_name, s8 floorNum)
{
    if (floorNum == 0)
        return;
    u8 *dest = map_name;
    while (*dest != EOS)
        dest++;
    *dest++ = CHAR_SPACE;
    if (floorNum == FLOOR_ROOFTOP)
    {
        StringCopy(dest, gText_Rooftop);
        return;
    }
    if (floorNum < 0)
    {
        *dest++ = CHAR_B;
        floorNum *= -1;
    }
    dest = ConvertIntToDecimalStringN(dest, floorNum, STR_CONV_MODE_LEFT_ALIGN, 2);
    *dest++ = CHAR_F;
    *dest = EOS;
}

static bool32 IsCeladonDeptStore(const struct MapHeader *mapHeader)
{
    if (mapHeader->regionMapSectionId != MAPSEC_NONE)
        return FALSE;
    if (mapHeader->mapLayoutId != LAYOUT_CELADON_CITY_DEPARTMENT_STORE_1F
     && mapHeader->mapLayoutId != LAYOUT_CELADON_CITY_DEPARTMENT_STORE_2F
     && mapHeader->mapLayoutId != LAYOUT_CELADON_CITY_DEPARTMENT_STORE_3F
     && mapHeader->mapLayoutId != LAYOUT_CELADON_CITY_DEPARTMENT_STORE_4F
     && mapHeader->mapLayoutId != LAYOUT_CELADON_CITY_DEPARTMENT_STORE_5F
     && mapHeader->mapLayoutId != LAYOUT_CELADON_CITY_DEPARTMENT_STORE_ROOF
     && mapHeader->mapLayoutId != LAYOUT_CELADON_CITY_DEPARTMENT_STORE_ELEVATOR)
    {
        return FALSE;
    }
    return TRUE;
}

u8 *GetPopUpMapName(u8 *dest, const struct MapHeader *mapHeader)
{
    if (IsCeladonDeptStore(mapHeader))
        StringCopy(dest, COMPOUND_STRING("CELADON DEPT."));
    else
        GetMapName(dest, mapHeader->regionMapSectionId, 0);
    if (mapHeader->floorNumber == 0)
        return dest;
    MapNamePopupAppendFloorNum(dest, mapHeader->floorNumber);
    return dest;
}

static void ShowMapNamePopUpWindow(void)
{
    u8 mapDisplayHeader[MAP_POPUP_STRING_BUFFER_LENGTH];
    u8 *withoutPrefixPtr;
    u8 x;
    const u8 *mapDisplayHeaderSource;
    u8 mapNamePopUpWindowId, secondaryPopUpWindowId;

    if (CurrentBattlePyramidLocation() != PYRAMID_LOCATION_NONE)
    {
        if (gMapHeader.mapLayoutId == LAYOUT_BATTLE_FRONTIER_BATTLE_PYRAMID_TOP)
        {
            withoutPrefixPtr = &(mapDisplayHeader[MAP_POPUP_PREFIX_BUFFER_LENGTH]);
            mapDisplayHeaderSource = sBattlePyramid_MapHeaderStrings[FRONTIER_STAGES_PER_CHALLENGE];
        }
        else
        {
            withoutPrefixPtr = &(mapDisplayHeader[MAP_POPUP_PREFIX_BUFFER_LENGTH]);
            mapDisplayHeaderSource = sBattlePyramid_MapHeaderStrings[gSaveBlock2Ptr->frontier.curChallengeBattleNum];
        }
        StringCopy(withoutPrefixPtr, mapDisplayHeaderSource);
    }
    else
    {
        withoutPrefixPtr = &(mapDisplayHeader[MAP_POPUP_PREFIX_BUFFER_LENGTH]);
        GetPopUpMapName(withoutPrefixPtr, &gMapHeader);
    }

    if (OW_POPUP_GENERATION == GEN_5)
    {
        if (OW_POPUP_BW_ALPHA_BLEND && !IsWeatherAlphaBlend())
            SetGpuRegBits(REG_OFFSET_WININ, WININ_WIN0_CLR);

        mapNamePopUpWindowId = AddMapNamePopUpWindow();
        secondaryPopUpWindowId = AddSecondaryPopUpWindow();
    }
    else
    {
        AddMapNamePopUpWindow();
    }

    LoadMapNamePopUpWindowBg();

    mapDisplayHeader[0] = EXT_CTRL_CODE_BEGIN;
    mapDisplayHeader[1] = EXT_CTRL_CODE_BACKGROUND;
    mapDisplayHeader[2] = TEXT_COLOR_TRANSPARENT;
    mapDisplayHeader[3] = EXT_CTRL_CODE_BEGIN;
    mapDisplayHeader[4] = EXT_CTRL_CODE_ACCENT;
    mapDisplayHeader[5] = TEXT_COLOR_TRANSPARENT;

    if (OW_POPUP_GENERATION == GEN_5)
    {
        AddTextPrinterParameterized(mapNamePopUpWindowId, FONT_SHORT, mapDisplayHeader, 8, 2, TEXT_SKIP_DRAW, NULL);
        CopyWindowToVram(mapNamePopUpWindowId, COPYWIN_FULL);
        UpdateSecondaryPopUpWindow(secondaryPopUpWindowId);
    }
    else
    {
        u32 fontId = GetFontIdToFit(withoutPrefixPtr, FONT_NORMAL, -1, 80);
        x = GetStringCenterAlignXOffset(fontId, withoutPrefixPtr, 80);
        AddTextPrinterParameterized(GetMapNamePopUpWindowId(), fontId, mapDisplayHeader, x, 3, TEXT_SKIP_DRAW, NULL);
        CopyWindowToVram(GetMapNamePopUpWindowId(), COPYWIN_FULL);
    }
}

#define TILE_TOP_EDGE_START 0x21D
#define TILE_TOP_EDGE_END   0x228
#define TILE_LEFT_EDGE_TOP  0x229
#define TILE_RIGHT_EDGE_TOP 0x22A
#define TILE_LEFT_EDGE_MID  0x22B
#define TILE_RIGHT_EDGE_MID 0x22C
#define TILE_LEFT_EDGE_BOT  0x22D
#define TILE_RIGHT_EDGE_BOT 0x22E
#define TILE_BOT_EDGE_START 0x22F
#define TILE_BOT_EDGE_END   0x23A

static void DrawMapNamePopUpFrame(u8 bg, u8 x, u8 y, u8 deltaX, u8 deltaY, u8 unused)
{
    s32 i;

    // Draw top edge
    for (i = 0; i < 1 + TILE_TOP_EDGE_END - TILE_TOP_EDGE_START; i++)
        FillBgTilemapBufferRect(bg, TILE_TOP_EDGE_START + i, i - 1 + x, y - 1, 1, 1, 14);

    // Draw sides
    FillBgTilemapBufferRect(bg, TILE_LEFT_EDGE_TOP,       x - 1,     y, 1, 1, 14);
    FillBgTilemapBufferRect(bg, TILE_RIGHT_EDGE_TOP, deltaX + x,     y, 1, 1, 14);
    FillBgTilemapBufferRect(bg, TILE_LEFT_EDGE_MID,       x - 1, y + 1, 1, 1, 14);
    FillBgTilemapBufferRect(bg, TILE_RIGHT_EDGE_MID, deltaX + x, y + 1, 1, 1, 14);
    FillBgTilemapBufferRect(bg, TILE_LEFT_EDGE_BOT,       x - 1, y + 2, 1, 1, 14);
    FillBgTilemapBufferRect(bg, TILE_RIGHT_EDGE_BOT, deltaX + x, y + 2, 1, 1, 14);

    // Draw bottom edge
    for (i = 0; i < 1 + TILE_BOT_EDGE_END - TILE_BOT_EDGE_START; i++)
        FillBgTilemapBufferRect(bg, TILE_BOT_EDGE_START + i, i - 1 + x, y + deltaY, 1, 1, 14);
}

static void LoadMapNamePopUpWindowBg(void)
{
    u8 popUpThemeId;
    u8 popupWindowId = GetMapNamePopUpWindowId();
    mapsec_u16_t regionMapSectionId = gMapHeader.regionMapSectionId;
    u8 secondaryPopUpWindowId;

    if (OW_POPUP_GENERATION == GEN_5)
        secondaryPopUpWindowId = GetSecondaryPopUpWindowId();

    if (OW_POPUP_GENERATION == GEN_5)
    {
        popUpThemeId = sRegionMapSectionId_To_PopUpThemeIdMapping_BW[regionMapSectionId];
        switch (popUpThemeId)
        {
        // add additional gen 5-style pop-up themes as cases here
        default: // MAPPOPUP_THEME_BW_DEFAULT
            if (OW_POPUP_BW_COLOR == OW_POPUP_BW_COLOR_WHITE)
                LoadPalette(sMapPopUpTilesPalette_BW_White, BG_PLTT_ID(14), sizeof(sMapPopUpTilesPalette_BW_White));
            else
                LoadPalette(sMapPopUpTilesPalette_BW_Black, BG_PLTT_ID(14), sizeof(sMapPopUpTilesPalette_BW_Black));

            CopyToWindowPixelBuffer(popupWindowId, sMapPopUpTilesPrimary_BW, sizeof(sMapPopUpTilesPrimary_BW), 0);
            CopyToWindowPixelBuffer(secondaryPopUpWindowId, sMapPopUpTilesSecondary_BW, sizeof(sMapPopUpTilesSecondary_BW), 0);
            break;
        }

        PutWindowTilemap(popupWindowId);
        PutWindowTilemap(secondaryPopUpWindowId);
    }
    else
    {
        popUpThemeId = sMapSectionToThemeId[regionMapSectionId];
        LoadBgTiles(GetWindowAttribute(popupWindowId, WINDOW_BG), sMapPopUp_OutlineTable[popUpThemeId], 0x400, 0x21D);
        CallWindowFunction(popupWindowId, DrawMapNamePopUpFrame);
        PutWindowTilemap(popupWindowId);
        if (gMapHeader.weather == WEATHER_UNDERWATER_BUBBLES)
            LoadPalette(&sMapPopUp_Palette_Underwater, BG_PLTT_ID(14), sizeof(sMapPopUp_Palette_Underwater));
        else
            LoadPalette(sMapPopUp_PaletteTable[popUpThemeId], BG_PLTT_ID(14), sizeof(sMapPopUp_PaletteTable[0]));
        BlitBitmapToWindow(popupWindowId, sMapPopUp_Table[popUpThemeId], 0, 0, 80, 24);
    }
}
