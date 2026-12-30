#include "game/wireless.h"

typedef int BOOL;

#define FALSE 0
#define TRUE 1

extern int gWhState;

void Wh_SetState(int state);

BOOL Wh_StopScan(void) {
    if (gWhState != WH_SYSSTATE_SCANNING) return FALSE;
    Wh_SetState(WH_SYSSTATE_BUSY);
    return TRUE;
}
