#ifndef GUARD_SINNOH_SCENE_H
#define GUARD_SINNOH_SCENE_H

#include "constants/sinnoh_scene.h"

extern u8 gSinnohMoveBuf0[];
extern u8 gSinnohMoveBuf1[];
extern u8 gSinnohMoveBuf2[];
extern u8 gSinnohMoveBuf3[];

void SinnohPathToPlayer(void);
void SinnohPathTo(void);
void SinnohPlayerFaceObject(void);
void SinnohGetObjectPos(void);
void SinnohSelectObject(void);

// Raise this when maps change shape: the first time an older save is continued, the part of the map
// stored in the save is dropped, and a player left in a wall goes back to the last Pokémon Center.
#define SINNOH_MAPS_VERSION 15

bool32 SinnohIsSaveFromOlderMaps(void);
bool32 SinnohIsPlayerLostInNewMap(void);
void SinnohSetMapsVersion(void);

#endif // GUARD_SINNOH_SCENE_H
