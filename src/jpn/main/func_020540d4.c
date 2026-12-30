#include "game/wm_sharing.h"
#include "game/wm_records.h"
typedef struct WmSystemWork {
    char pad0[0x15c];
    int unk15C;
    WmDataSharing unk160;
} WmSystemWork;

extern void *WMi_GetSystemWork(void);
extern int WMi_CheckStateEx(int count, ...);
extern int func_02053d50(WmDataSharing *arg0);

int func_020540d4(void (*callback)(WmEventHeader *)) {
    WmEventHeader event;
    WmSystemWork *work = WMi_GetSystemWork();
    int result = WMi_CheckStateEx(2, 9, 0xa);

    if (result != 0) {
        return result;
    }
    if (work->unk15C == 0) {
        return 3;
    }
    result = func_02053d50(&work->unk160);
    work->unk15C = 0;
    event.command = 0x16;
    event.error = result;
    callback(&event);
    return 2;
}
