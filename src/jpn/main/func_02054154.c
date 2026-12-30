#include "../game/wireless_library.h"
#include "game/wm_sharing.h"
#include "game/wm_records.h"

/* The sharing buffer follows the shared work area at 0x160. */
typedef struct {
    WmWork work;
    WmDataSharing sharing;
} SharingWork;

extern void *WMi_GetSystemWork(void);
extern int WMi_CheckStateEx(int count, ...);
extern void DC_InvalidateRange(void *p, unsigned int size);
extern int WM_StartDataSharing(struct WmDataSharing *sharing, unsigned int port, unsigned int aids,
    int stride, int isDouble);

/* The callers pass a buffer, which is not used: the one in the work area is taken. */
int func_02054154(void (*callback)(WmEventHeader *), void *buffer) {
    SharingWork *area = WMi_GetSystemWork();
    WmEventHeader arg;
    int result;

    result = WMi_CheckStateEx(2, 9, 10);
    if (result != 0) {
        return result;
    }
    DC_InvalidateRange(&area->work.status->mpStarted, sizeof(area->work.status->mpStarted));
    if (area->work.status->mpStarted == 0) {
        return 3;
    }
    area->work.unk15c = 1;
    arg.error = WM_StartDataSharing(&area->sharing, 8, 0xffff, 2, 1);
    arg.command = 0x15;
    callback(&arg);
    return 2;
}
