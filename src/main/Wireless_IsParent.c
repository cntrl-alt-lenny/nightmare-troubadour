#include <nitro/os_thread.h>
#include "game/wireless.h"

extern int Wh_GetRole(void);

BOOL Wireless_IsParent(void) {
    return Wh_GetRole() == ROLE_PACKET_PARENT;
}
