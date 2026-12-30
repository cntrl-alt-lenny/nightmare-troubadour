typedef void (*WmCallback)(void *event);

typedef struct WmStatus {
    unsigned short unk0;
    char pad2[0x17c];
    unsigned short unk17E;
} WmStatus;

typedef struct WmSystemWork {
    char pad0[4];
    WmStatus *unk4;
} WmSystemWork;

extern void *WMi_GetSystemWork(void);
extern int WMi_CheckStateEx(int count, ...);
extern void DC_InvalidateRange(void *p, unsigned int size);
extern void WMi_SetCallbackTable(int index, WmCallback callback);
extern int WMi_SendCommand(int command, int count, ...);

int WM_Disconnect(WmCallback callback, unsigned int aid) {
    WmSystemWork *work = WMi_GetSystemWork();
    int result = WMi_CheckStateEx(5, 7, 9, 8, 10, 11);

    if (result != 0) {
        return result;
    }
    if (work->unk4->unk0 == 7 || work->unk4->unk0 == 9) {
        if (aid < 1 || aid > 15) {
            return 6;
        }
        DC_InvalidateRange(&work->unk4->unk17E, sizeof(work->unk4->unk17E));
        if ((work->unk4->unk17E & (1 << aid)) == 0) {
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
