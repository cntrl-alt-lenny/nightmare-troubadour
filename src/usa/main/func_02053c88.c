#include "../game/wireless_library.h"
#include "game/wm_sharing.h"

extern void *WMi_GetSystemWork(void);
extern void DC_InvalidateRange(void *p, unsigned int size);
extern void func_02053b74(WmEvent *arg);
extern void func_02053a44(WmEvent *arg);

void func_02053c88(WmEvent *message) {
    WmSentEvent *event = &message->sent;
    WmWork *work = WMi_GetSystemWork();
    WmStatus *status = work->status;
    WmCallback callback = work->portCallbacks[event->port];
    WmDataSharing *sharing = work->portArgs[event->port];
    int aid;

    if (callback != func_02053b74 && callback != func_02053a44) {
        return;
    }
    if (sharing == 0) {
        return;
    }
    if (sharing != event->arg) {
        return;
    }
    DC_InvalidateRange(&status->ownAid, 2);
    aid = status->ownAid;
    if (event->error == 0) {
        if (aid != 0) {
            return;
        }
        sharing->sequences[sharing->sentIndex] = event->sequence >> 1;
        sharing->sentIndex = (sharing->sentIndex + 1) & 3;
    } else if (event->error == 10) {
        if (aid != 0) {
            sharing->sentIndex = (sharing->sentIndex + 3) & 3;
        }
        sharing->status = 4;
    } else {
        sharing->status = 5;
    }
}
