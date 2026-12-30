#include "../game/wireless_library.h"

extern void *WMi_GetSystemWork(void);
extern int WMi_CheckStateEx(int count, ...);
extern void DC_InvalidateRange(void *p, unsigned int size);

int func_02052ba4(void) {
    WmWork *work = WMi_GetSystemWork();
    int isParent;
    int packetSize;

    if (WMi_CheckStateEx(2, 7, 8) != 0) {
        return 0;
    }
    DC_InvalidateRange(&work->status->mpStarted, sizeof(work->status->mpStarted));
    if (work->status->mpStarted == 1) {
        return 0;
    }
    DC_InvalidateRange(&work->status->ownAid, sizeof(work->status->ownAid));
    isParent = (work->status->ownAid == 0);
    DC_InvalidateRange(&work->status->mpReceiveSize, sizeof(work->status->mpReceiveSize));
    packetSize = work->status->mpReceiveSize;
    if (isParent != 1) {
        return ((packetSize + 0x51) & ~0x1f) << 1;
    }
    DC_InvalidateRange(&work->status->maxChildren, sizeof(work->status->maxChildren));
    return (((packetSize + 12) * work->status->maxChildren + 0x29) & ~0x1f) << 1;
}
