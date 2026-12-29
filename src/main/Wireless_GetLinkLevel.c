#include <nitro/os_thread.h>

extern int WM_GetLinkLevel(void);

BOOL Wireless_IsRunning(void);

int Wireless_GetLinkLevel(void) {
    if (!Wireless_IsRunning()) return 0;
    return WM_GetLinkLevel();
}
