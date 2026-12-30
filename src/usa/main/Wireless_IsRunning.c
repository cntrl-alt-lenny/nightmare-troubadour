#include <nitro/os_thread.h>
#include "game/wireless.h"

extern int Wh_GetState(void);

BOOL Wireless_IsRunning(void) {
    return Wh_GetState() != WH_SYSSTATE_STOP;
}
