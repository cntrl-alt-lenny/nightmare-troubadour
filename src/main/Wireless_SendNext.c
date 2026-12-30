#include <nitro/os_thread.h>
#include <nitro/os_sync.h>

#define QUEUE_LENGTH 32
#define PACKET_SIZE 16             /* two bytes of header, then the data */

typedef struct { u16 data[PACKET_SIZE / 2]; } Packet;

extern BOOL Wh_SendData(const void *data, int size, void (*done)(BOOL ok));
extern void MI_CpuCopyBytes(const void *src, void *dst, u32 size);

extern u8 gWirelessSendPacket[PACKET_SIZE] __attribute__((aligned(32)));  /* the packet being sent */
extern int gWirelessSendIdle;          /* nothing is being sent */

extern Packet gWirelessSendQueue[QUEUE_LENGTH];
extern u16 gWirelessSendSizes[QUEUE_LENGTH];
extern OSMutex gWirelessSendQueueMutex;
extern u32 gWirelessSendHead;
extern u32 gWirelessSendCount;

BOOL Wireless_IsConnected(void);

void Wireless_OnSent(BOOL ok);

/* Sends the first packet of the queue. */
void Wireless_SendNext(void) {
    if (Wireless_IsConnected() != 0 && gWirelessSendCount != 0 && gWirelessSendIdle != 0) {
        gWirelessSendIdle = 0;
        MI_CpuCopyBytes(&gWirelessSendQueue[gWirelessSendHead], gWirelessSendPacket, gWirelessSendSizes[gWirelessSendHead]);
        Wh_SendData(gWirelessSendPacket, gWirelessSendSizes[gWirelessSendHead], Wireless_OnSent);
        OS_LockMutex(&gWirelessSendQueueMutex);
        gWirelessSendHead = (gWirelessSendHead + 1) & (QUEUE_LENGTH - 1);
        gWirelessSendCount--;
        OS_UnlockMutex(&gWirelessSendQueueMutex);
    }
}
