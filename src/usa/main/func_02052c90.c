#include "../game/wireless_library.h"

extern void *WMi_GetSystemWork(void);
extern int WMi_CheckStateEx(int count, ...);
extern void DC_InvalidateRange(void *p, unsigned int size);

int func_02052c90(void) {
    WmWork *work = WMi_GetSystemWork();

    if (WMi_CheckStateEx(2, 7, 8) != 0) {
        return 0;
    }
    DC_InvalidateRange(&work->status->mpStarted, sizeof(work->status->mpStarted));
    if (work->status->mpStarted == 1) {
        return 0;
    }
    DC_InvalidateRange(&work->status->mpSendSize, 4);
    return (work->status->mpSendSize + 0x1f) & ~0x1f;
}
