#include <nitro/os_sync.h>
#include <nitro/os_thread.h>

#define QUEUE_LENGTH 32
#define REG_IME (*(volatile u16 *)0x04000208)

extern u16 gWirelessReceivedData[0x200];
extern u16 gWirelessReceiveSizes[QUEUE_LENGTH];
extern OSMutex gWirelessReceiveMutex;
extern u32 gWirelessReceiveHead;
extern u32 gWirelessReceiveTail;

extern void MIi_CpuCopy16(const void *src, void *dst, int size);

static inline u16 DisableInterrupts(void) {
    u16 old = REG_IME;
    REG_IME = 0;
    return old;
}

static inline u16 RestoreInterrupts(u16 enable) {
    u16 old = REG_IME;
    REG_IME = enable;
    return old;
}

/* Takes the first entry out of the queue if it comes from the given sender. */
int func_0201a42c(int sender, u16 *dst) {
    u32 head = gWirelessReceiveHead;

    if (gWirelessReceiveTail != head) {
        int size;
        u16 ime;
        int total;
        u32 i, end;
        int from, count, j;

        if (gWirelessReceivedData[0] >> 8 != sender) {
            return 0;
        }
        size = gWirelessReceiveSizes[head];
        MIi_CpuCopy16(gWirelessReceivedData, dst, size);
        *dst &= 0xff;
        ime = DisableInterrupts();
        OS_LockMutex(&gWirelessReceiveMutex);
        total = 0;
        gWirelessReceiveSizes[gWirelessReceiveHead] = 0;
        gWirelessReceiveHead = (gWirelessReceiveHead + 1) & (QUEUE_LENGTH - 1);
        end = gWirelessReceiveTail;
        i = gWirelessReceiveHead;
        while (i != end) {
            total += gWirelessReceiveSizes[i];
            i = (i + 1) & (QUEUE_LENGTH - 1);
        }
        total += gWirelessReceiveSizes[end];
        count = total / 2;
        j = 0;
        if (count > 0) {
            from = size / 2;
            do {
                gWirelessReceivedData[j] = gWirelessReceivedData[from];
                j++;
                from++;
            } while (j < count);
        }
        OS_UnlockMutex(&gWirelessReceiveMutex);
        RestoreInterrupts(ime);
        return size;
    }
    return 0;
}
