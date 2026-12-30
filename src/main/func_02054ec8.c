typedef void (*WmCallback)(void *event);

typedef struct WmSystemWork {
    char pad0[0xc];
    unsigned short *unkC;
} WmSystemWork;

extern void *WMi_GetSystemWork(void);
extern int WMi_CheckStateEx(int count, ...);
extern void WMi_SetCallbackTable(int index, WmCallback callback);
extern int WMi_SendCommand(int command, int count, ...);

int func_02054ec8(WmCallback callback, int how, int threshold, int channel, unsigned short time) {
    WmSystemWork *work = WMi_GetSystemWork();
    unsigned short *command;
    int result = WMi_CheckStateEx(1, 2);

    if (result != 0) {
        return result;
    }
    WMi_SetCallbackTable(0x1e, callback);
    command = work->unkC;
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
