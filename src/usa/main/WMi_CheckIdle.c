#include "../game/wireless_library.h"
#include <nitro/os_cache.h>
#include <nitro/wm.h>

int WMi_CheckIdle(void) {
    int r = WMi_CheckInitialized();
    if (r != 0) {
        return r;
    }
    DC_InvalidateRange(&gWmSystemWork->status->state, sizeof(gWmSystemWork->status->state));
    unsigned short v = gWmSystemWork->status->state;
    return (v <= 1) ? 3 : 0;
}
