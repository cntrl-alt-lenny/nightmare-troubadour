#include <nitro/os_thread.h>

extern int gWirelessActivity;

BOOL Wireless_HasActivity(void) {
    return gWirelessActivity > 0;
}
