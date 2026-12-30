#include <nitro/os_thread.h>
#include <nitro/os_sync.h>

#define QUEUE_LENGTH 32
#define PACKET_SIZE 16             /* two bytes of header, then the data */
#define REG_IME (*(volatile u16 *)0x04000208)

/* The high byte of the header. Longer data has all its packets but the last on CHANNEL_PART. */
#define CHANNEL_PART 255

typedef struct { u16 data[PACKET_SIZE / 2]; } Packet;

extern void MI_CpuCopyBytes(const void *src, void *dst, u32 size);

extern Packet gWirelessSendQueue[QUEUE_LENGTH];
extern u16 gWirelessSendSizes[QUEUE_LENGTH];
extern OSMutex gWirelessSendQueueMutex;
extern u32 gWirelessSendHead;
extern u32 gWirelessSendCount;

static inline u16 DisableIme(void) {
    u16 previous = REG_IME;
    REG_IME = 0;
    return previous;
}

static inline u16 RestoreIme(u16 value) {
    u16 previous = REG_IME;
    REG_IME = value;
    return previous;
}

/* Queues a packet to send; longer data is cut into several. */
BOOL Wireless_Send(int channel, void *buffer, int size) {
    u16 *data = buffer;
    u16 packet[PACKET_SIZE / 2];
    int header;
    int i;
    int remaining;
    u16 irq;
    u32 index;

    if (size > PACKET_SIZE) {
        header = data[0];
        for (i = 2; i + 14 < size; ) {
            packet[0] = 0;
            MI_CpuCopyBytes((char *)data + i, packet + 1, 14);
            i += 14;
            if (Wireless_Send(CHANNEL_PART, packet, PACKET_SIZE) == 0) return 0;
        }
        remaining = size - i;
        packet[0] = header;
        MI_CpuCopyBytes((char *)data + i, packet + 1, remaining);
        return Wireless_Send(channel, packet, remaining + 2);
    }
    if (gWirelessSendCount >= QUEUE_LENGTH - 1) return 0;
    data[0] |= channel << 8;
    irq = DisableIme();
    OS_LockMutex(&gWirelessSendQueueMutex);
    index = (gWirelessSendHead + gWirelessSendCount) & (QUEUE_LENGTH - 1);
    MI_CpuCopyBytes(data, &gWirelessSendQueue[index], size);
    gWirelessSendSizes[index] = size;
    gWirelessSendCount++;
    OS_UnlockMutex(&gWirelessSendQueueMutex);
    RestoreIme(irq);
    return 1;
}
