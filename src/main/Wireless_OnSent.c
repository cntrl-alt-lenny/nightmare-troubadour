#include <nitro/os_thread.h>

extern int gWirelessSendIdle;          /* nothing is being sent */

void Wireless_OnSent(BOOL ok) {
    gWirelessSendIdle = 1;
}
