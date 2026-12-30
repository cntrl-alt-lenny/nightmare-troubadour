#include <nitro/os_thread.h>

/* The high byte of the header. Longer data has all its packets but the last on CHANNEL_PART. */
#define CHANNEL_PART 255

void Wireless_QueueReceived(u16 *src, int size, BOOL append);

void Wireless_OnReceive(u16 aid, void *data, u16 size) {
    if (data == 0) return;
    Wireless_QueueReceived(data, size, (*(u16 *)data >> 8) == CHANNEL_PART ? TRUE : FALSE);
}
