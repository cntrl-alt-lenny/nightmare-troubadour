#include <nitro/os_thread.h>
#include <nitro/mi.h>
#include <nitro/os_sync.h>

#define QUEUE_LENGTH 32

extern u16 gWirelessReceivedData[0x200];
extern u16 gWirelessReceiveSizes[QUEUE_LENGTH];
extern OSMutex gWirelessReceiveMutex;
extern u32 gWirelessReceiveHead;
extern u32 gWirelessReceiveTail;

/* Adds received data to the queue, or to its last entry. */
void Wireless_QueueReceived(u16 *src, int size, BOOL append) {
    char *dst;
    u32 i, end;

    OS_LockMutex(&gWirelessReceiveMutex);
    i = gWirelessReceiveHead;
    dst = (char *)gWirelessReceivedData;
    end = gWirelessReceiveTail;
    while (i != end) {
        dst += gWirelessReceiveSizes[i];
        i = (i + 1) & (QUEUE_LENGTH - 1);
    }
    if (append) {
        MIi_CpuCopy16(src + 1, dst + (gWirelessReceiveSizes[end] + 2), size - 2);
        gWirelessReceiveSizes[gWirelessReceiveTail] += size - 2;
    } else {
        if (gWirelessReceiveSizes[end]) {
            MIi_CpuCopy16(src + 1, dst + (gWirelessReceiveSizes[end] + 2), size - 2);
            *(u16 *)dst = *src;
        } else {
            MIi_CpuCopy16(src, dst, size);
        }
        gWirelessReceiveSizes[gWirelessReceiveTail] += size;
        gWirelessReceiveTail = (gWirelessReceiveTail + 1) & (QUEUE_LENGTH - 1);
    }
    OS_UnlockMutex(&gWirelessReceiveMutex);
}
