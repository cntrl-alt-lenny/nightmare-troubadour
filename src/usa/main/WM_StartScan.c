#include "../game/wireless_library.h"
typedef struct StartScanCommand {
    unsigned short unk0;
    unsigned short unk2;
    void *unk4;
    unsigned short unk8;
    unsigned char unkA[6];
} StartScanCommand;

extern void *WMi_GetSystemWork(void);
extern int WMi_CheckStateEx(int count, ...);

int WM_StartScan(WmCallback callback, WmScanParameter *param) {
    WmWork *work;
    StartScanCommand *command;
    int result = WMi_CheckStateEx(3, 2, 3, 5);

    if (result != 0) {
        return result;
    }
    if (param == 0) {
        return 6;
    }
    if (param->foundParent == 0) {
        return 6;
    }
    if (param->channel < 1 || param->channel > 14) {
        return 6;
    }
    WMi_SetCallbackTable(10, callback);
    work = WMi_GetSystemWork();
    command = work->unk00c;
    command->unk0 = 10;
    command->unk2 = param->channel;
    command->unk4 = param->foundParent;
    command->unk8 = param->time;
    command->unkA[0] = param->mac[0];
    command->unkA[1] = param->mac[1];
    command->unkA[2] = param->mac[2];
    command->unkA[3] = param->mac[3];
    command->unkA[4] = param->mac[4];
    command->unkA[5] = param->mac[5];
    result = WMi_SendCommand(10, 0);
    if (result == 0) {
        result = 2;
    }
    return result;
}
