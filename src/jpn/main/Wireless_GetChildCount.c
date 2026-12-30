#include <nitro/os_thread.h>

extern u16 Wh_GetPresentPlayers(void);

/* 0 or 1: only one child can join, and it has bit 1. */
int Wireless_GetChildCount(void) {
    int count = 0;
    if (Wh_GetPresentPlayers() & 2) count++;
    return count;
}
