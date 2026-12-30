#include <nitro/os_thread.h>
#include <nitro/mi.h>

#define QUEUE_LENGTH 32

extern u16 gWirelessReceiveSizes[QUEUE_LENGTH];
extern u32 gWirelessReceiveHead;
extern u32 gWirelessReceiveTail;

void Wireless_ClearReceived(void) {
    gWirelessReceiveHead = 0;
    gWirelessReceiveTail = 0;
    MI_CpuFill8(gWirelessReceiveSizes, 0, sizeof(gWirelessReceiveSizes));
}
