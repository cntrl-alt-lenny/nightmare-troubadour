#include "game/wm_records.h"
typedef int BOOL;
typedef unsigned char u8;
typedef unsigned short u16;

extern int gWhSendBytes;
extern int gWhReceiveBytes;
extern u8 gWhSendBuffer[0x20];
extern u8 data_02186cc0[];

extern void Wh_SetError(int code);
extern void WH_StateOutStartChildMP(WmEvent *event);
extern int func_020535b0(WmCallback callback, void *receiveBuffer,
                         int receiveSize, void *sendBuffer, u16 sendSize, u16 unk14,
                         u16 unk18, int unk1c, int unk20, int unk24, int unk28);

BOOL func_0201d2f4(void) {
    int result;

    result = func_020535b0(WH_StateOutStartChildMP, data_02186cc0, (u16)gWhReceiveBytes,
                           gWhSendBuffer, gWhSendBytes, 1, 0, 0, 0, 0, 0);
    if (result == 2) {
        return 1;
    }
    Wh_SetError(result);
    return 0;
}
