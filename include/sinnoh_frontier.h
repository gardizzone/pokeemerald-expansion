#ifndef GUARD_SINNOH_FRONTIER_H
#define GUARD_SINNOH_FRONTIER_H

#include "constants/sinnoh_frontier.h"

struct ScriptContext;

u32 SinnohFrontier_GetWinStreak(void);
bool32 SinnohFrontier_IsFacility(u32 facility);
void SinnohFrontier_CapPartyLevels(void);

#endif // GUARD_SINNOH_FRONTIER_H
