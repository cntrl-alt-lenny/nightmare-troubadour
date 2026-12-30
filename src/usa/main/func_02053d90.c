#include "../game/wireless_library.h"
#include "game/wm_sharing.h"

extern void *WMi_GetSystemWork(void);
extern int WMi_CheckStateEx(int count, ...);
extern void func_02053b74(WmEvent *arg);
extern void func_02053a44(WmEvent *arg);

int func_02053d90(WmDataSharing *sharing) {
    WmWork *work = WMi_GetSystemWork();
    int result;

    result = WMi_CheckStateEx(2, 9, 10);
    if (result != 0) {
        return result;
    }
    if (sharing == 0) {
        return 6;
    }
    if (sharing->aids == 0 || (work->portCallbacks[sharing->port] != func_02053b74
            && work->portCallbacks[sharing->port] != func_02053a44)) {
        return 3;
    }
    func_02052d14(sharing->port, 0, 0);
    sharing->aids = 0;
    sharing->status = 0;
    return 0;
}
