#include "game/wm_records.h"

typedef unsigned int u32;

#define ALIGNED(n) __attribute__((aligned(n)))

extern WmParentParameter gWhParentParameters;

void Wh_SetGameGroup(u32 gameGroup) {
    gWhParentParameters.gameGroup = gameGroup;
}
