#include <nitro/mi.h>

#include "game/wireless.h"
#include "game/wm_records.h"

typedef unsigned char u8;
typedef int BOOL;

#define ALIGNED(n) __attribute__((aligned(n)))

extern int WM_SetGameInfo(WmCallback callback, void *data, unsigned int size, int d,
    unsigned short e, unsigned char f);

extern int gWhState;

extern WmParentParameter gWhParentParameters;
extern u8 gWhGameInfo[0x40];

void Wh_OnGameInfoSet(union WmEvent *event);

/* Sets the information that the parent sends out with its beacon. */
void Wh_SetGameInfo(const void *info, BOOL open) {
    MIi_CpuCopy16(info, gWhGameInfo, 0x30);
    gWhParentParameters.beaconInfo = gWhGameInfo;
    gWhParentParameters.beaconInfoSize = 0x30;
    if (gWhState != WH_SYSSTATE_CONNECTED) return;
    WM_SetGameInfo(Wh_OnGameInfoSet, gWhGameInfo, 0x30, gWhParentParameters.gameGroup, gWhParentParameters.groupId, open != 0 ? 1 : 0);
}
