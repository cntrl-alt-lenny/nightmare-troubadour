#include "../game/wireless_library.h"
extern void *WMi_GetSystemWork(void);
extern int WMi_CheckStateEx(int count, ...);
extern void DC_InvalidateRange(void *p, unsigned int size);

int WM_Disconnect(WmCallback callback, unsigned int aid) {
    WmWork *work = WMi_GetSystemWork();
    int result = WMi_CheckStateEx(5, 7, 9, 8, 10, 11);

    if (result != 0) {
        return result;
    }
    if (work->status->state == 7 || work->status->state == 9) {
        if (aid < 1 || aid > 15) {
            return 6;
        }
        DC_InvalidateRange(&work->status->childAids, sizeof(work->status->childAids));
        if ((work->status->childAids & (1 << aid)) == 0) {
            return 7;
        }
    } else {
        if (aid != 0) {
            return 6;
        }
    }
    WMi_SetCallbackTable(13, callback);
    result = WMi_SendCommand(13, 1, 1 << aid);
    if (result == 0) {
        result = 2;
    }
    return result;
}
