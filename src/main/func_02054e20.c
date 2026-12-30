#include "game/wm_sharing.h"
#include "game/wm_records.h"

typedef struct {
    unsigned char pad00[0xc];
    int mpStarted;
} WmStatus;

typedef struct {
    void *unk0;
    WmStatus *status;
    unsigned char pad008[0x154];
    int unk15c;
    struct WmDataSharing unk160;
} WmWork;

extern void *WMi_GetSystemWork(void);
extern int WMi_CheckStateEx(int count, ...);
extern void DC_InvalidateRange(void *p, unsigned int size);
extern int WM_StartDataSharing(struct WmDataSharing *sharing, unsigned int port, unsigned int aids,
    int stride, int isDouble);

/* The callers pass a buffer, which is not used: the one in the work area is taken. */
int func_02054e20(void (*callback)(WmEventHeader *), void *buffer) {
    WmWork *work = WMi_GetSystemWork();
    WmEventHeader arg;
    int result;

    result = WMi_CheckStateEx(2, 9, 10);
    if (result != 0) {
        return result;
    }
    DC_InvalidateRange(&work->status->mpStarted, sizeof(work->status->mpStarted));
    if (work->status->mpStarted == 0) {
        return 3;
    }
    work->unk15c = 1;
    arg.error = WM_StartDataSharing(&work->unk160, 8, 0xffff, 2, 1);
    arg.command = 0x15;
    callback(&arg);
    return 2;
}
