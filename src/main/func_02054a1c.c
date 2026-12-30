#include "game/wireless_library.h"
#include "game/wm_sharing.h"

extern void *WMi_GetSystemWork(void);
extern int WMi_CheckStateEx(int count, ...);
extern void func_02054800(WmEvent *arg);
extern void func_020546d0(WmEvent *arg);

int func_02054a1c(WmDataSharing *sharing) {
    WmWork *work = WMi_GetSystemWork();
    int result;

    result = WMi_CheckStateEx(2, 9, 10);
    if (result != 0) {
        return result;
    }
    if (sharing == 0) {
        return 6;
    }
    if (sharing->aids == 0 || (work->portCallbacks[sharing->port] != func_02054800
            && work->portCallbacks[sharing->port] != func_020546d0)) {
        return 3;
    }
    func_020539a0(sharing->port, 0, 0);
    sharing->aids = 0;
    sharing->status = 0;
    return 0;
}
