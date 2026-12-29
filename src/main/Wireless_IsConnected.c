#include <nitro/os_thread.h>
#include "game/wireless.h"

extern int Wh_GetState(void);

BOOL Wireless_IsParent(void);
int Wireless_GetChildCount(void);

BOOL Wireless_IsConnected(void) {
    if (Wh_GetState() == WH_SYSSTATE_CONNECTED) {
        if (Wireless_IsParent() != 0) return Wireless_GetChildCount() >= 1;
        return 1;
    }
    return 0;
}
