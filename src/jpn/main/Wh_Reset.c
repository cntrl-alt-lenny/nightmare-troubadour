#include "game/wireless.h"

typedef int BOOL;

BOOL Wh_StartReset(void);

void Wh_SetState(int state);

void Wh_Reset(void) {
    if (!Wh_StartReset()) Wh_SetState(WH_SYSSTATE_FATAL);
}
