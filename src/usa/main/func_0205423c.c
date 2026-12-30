#include "../game/wireless_library.h"
extern void *WMi_GetSystemWork(void);
extern int WMi_CheckStateEx(int count, ...);

int func_0205423c(WmCallback callback, int how, int threshold, int channel, unsigned short time) {
    WmWork *work = WMi_GetSystemWork();
    unsigned short *command;
    int result = WMi_CheckStateEx(1, 2);

    if (result != 0) {
        return result;
    }
    WMi_SetCallbackTable(0x1e, callback);
    command = work->unk00c;
    command[0] = 0x1e;
    command[1] = how;
    command[2] = threshold;
    command[3] = channel;
    command[4] = time;
    result = WMi_SendCommand(0x1e, 0);
    if (result == 0) {
        result = 2;
    }
    return result;
}
