typedef void (*WmCallback)(void *event);

typedef struct WmScanParameter {
    void *unk0;
    unsigned short unk4;
    unsigned short unk6;
    unsigned char unk8[6];
} WmScanParameter;

typedef struct StartScanCommand {
    unsigned short unk0;
    unsigned short unk2;
    void *unk4;
    unsigned short unk8;
    unsigned char unkA[6];
} StartScanCommand;

typedef struct WmSystemWork {
    char pad0[0xc];
    StartScanCommand *unkC;
} WmSystemWork;

extern void *WMi_GetSystemWork(void);
extern int WMi_CheckStateEx(int count, ...);
extern void WMi_SetCallbackTable(int index, WmCallback callback);
extern int WMi_SendCommand(int command, int count, ...);

int WM_StartScan(WmCallback callback, WmScanParameter *param) {
    WmSystemWork *work;
    StartScanCommand *command;
    int result = WMi_CheckStateEx(3, 2, 3, 5);

    if (result != 0) {
        return result;
    }
    if (param == 0) {
        return 6;
    }
    if (param->unk0 == 0) {
        return 6;
    }
    if (param->unk4 < 1 || param->unk4 > 14) {
        return 6;
    }
    WMi_SetCallbackTable(10, callback);
    work = WMi_GetSystemWork();
    command = work->unkC;
    command->unk0 = 10;
    command->unk2 = param->unk4;
    command->unk4 = param->unk0;
    command->unk8 = param->unk6;
    command->unkA[0] = param->unk8[0];
    command->unkA[1] = param->unk8[1];
    command->unkA[2] = param->unk8[2];
    command->unkA[3] = param->unk8[3];
    command->unkA[4] = param->unk8[4];
    command->unkA[5] = param->unk8[5];
    result = WMi_SendCommand(10, 0);
    if (result == 0) {
        result = 2;
    }
    return result;
}
