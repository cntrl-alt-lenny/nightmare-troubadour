#include <nitro/os_thread.h>

extern int gWirelessTimer;

BOOL Wireless_HasActivity(void) {
    return gWirelessTimer > 0;
}
