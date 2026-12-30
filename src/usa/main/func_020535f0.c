#include "../game/wireless_library.h"
extern void *WMi_GetSystemWork(void);
extern int WMi_CheckStateEx(int count, ...);
extern void DC_InvalidateRange(void *p, unsigned int size);
extern int func_02052ba4(void);
extern int func_02052c90(void);

int func_020535f0(WmCallback callback, void *recvBuffer, unsigned short recvSize, void *sendBuffer,
    unsigned short sendSize, unsigned short arg5, unsigned short arg6, int arg7, int arg8,
    int arg9, int arg10) {
    WmWork *work = WMi_GetSystemWork();
    int result = WMi_CheckStateEx(2, 7, 8);
    int sendLength;

    if (result != 0) {
        return result;
    }
    DC_InvalidateRange(&work->status->ownAid, sizeof(work->status->ownAid));
    DC_InvalidateRange(&work->status->unkc2, sizeof(work->status->unkc2));
    if (work->status->ownAid != 0 && work->status->unkc2 != 1) {
        return 3;
    }
    DC_InvalidateRange(&work->status->mpStarted, sizeof(work->status->mpStarted));
    if (work->status->mpStarted == 1) {
        return 3;
    }
    if (recvSize < func_02052ba4()) {
        return 6;
    }
    if ((recvSize & 0x3f) != 0) {
        return 6;
    }
    sendLength = sendSize;
    if (sendLength < func_02052c90()) {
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
