typedef void (*WmCallback)(void *event);

typedef struct WmStatus {
    char pad0[0xc];
    int unkC;
    char pad10[0xb2];
    unsigned short unkC2;
    char padC4[0xc0];
    unsigned short unk184;
} WmStatus;

typedef struct WmSystemWork {
    char pad0[4];
    WmStatus *unk4;
} WmSystemWork;

extern void *WMi_GetSystemWork(void);
extern int WMi_CheckStateEx(int count, ...);
extern void DC_InvalidateRange(void *p, unsigned int size);
extern int func_02053830(void);
extern int func_0205391c(void);
extern void WMi_SetCallbackTable(int index, WmCallback callback);
extern int WMi_SendCommand(int command, int count, ...);

int func_0205427c(WmCallback callback, void *recvBuffer, int recvSize, void *sendBuffer,
    unsigned short sendSize, unsigned short arg5, unsigned short arg6, int arg7, int arg8,
    int arg9, int arg10) {
    WmSystemWork *work = WMi_GetSystemWork();
    int result = WMi_CheckStateEx(2, 7, 8);
    int sendLength;

    if (result != 0) {
        return result;
    }
    DC_InvalidateRange(&work->unk4->unk184, sizeof(work->unk4->unk184));
    DC_InvalidateRange(&work->unk4->unkC2, sizeof(work->unk4->unkC2));
    if (work->unk4->unk184 != 0 && work->unk4->unkC2 != 1) {
        return 3;
    }
    DC_InvalidateRange(&work->unk4->unkC, sizeof(work->unk4->unkC));
    if (work->unk4->unkC == 1) {
        return 3;
    }
    if (recvSize < func_02053830()) {
        return 6;
    }
    if ((recvSize & 0x3f) != 0) {
        return 6;
    }
    sendLength = sendSize;
    if (sendLength < func_0205391c()) {
        return 6;
    }
    if ((sendLength & 0x1f) != 0) {
        return 6;
    }
    WMi_SetCallbackTable(14, callback);
    result = WMi_SendCommand(14, 10, recvBuffer, (unsigned int)recvSize >> 1, sendBuffer,
        sendSize, arg5, arg6, arg7, arg8, arg9, arg10);
    if (result == 0) {
        result = 2;
    }
    return result;
}
