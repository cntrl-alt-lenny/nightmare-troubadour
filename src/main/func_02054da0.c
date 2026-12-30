#include "game/wm_sharing.h"
#include "game/wm_records.h"
typedef struct WmSystemWork {
    char pad0[0x15c];
    int unk15C;
    WmDataSharing unk160;
} WmSystemWork;

extern void *WMi_GetSystemWork(void);
extern int WMi_CheckStateEx(int count, ...);
extern int func_02054a1c(WmDataSharing *arg0);

int func_02054da0(void (*callback)(WmEventHeader *)) {
    WmEventHeader event;
    WmSystemWork *work = WMi_GetSystemWork();
    int result = WMi_CheckStateEx(2, 9, 0xa);

    if (result != 0) {
        return result;
    }
    if (work->unk15C == 0) {
        return 3;
    }
    result = func_02054a1c(&work->unk160);
    work->unk15C = 0;
    event.command = 0x16;
    event.error = result;
    callback(&event);
    return 2;
}
