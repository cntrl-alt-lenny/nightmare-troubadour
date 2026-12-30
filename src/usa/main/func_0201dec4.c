#include "game/wm_records.h"
typedef int BOOL;
typedef unsigned char u8;
typedef unsigned short u16;

extern int gWhState;
extern int gWhSendBytes;
extern int gWhReceiveBytes;
extern u8 gWhSendBuffer[0x20];
extern u8 data_02186dc0[];

extern void Wh_SetState(int state);
extern void Wh_SetError(int code);
extern void Wh_OnParentPackets(WmEvent *event);
extern int func_020535f0(WmCallback callback, void *receiveBuffer,
                         int receiveSize, void *sendBuffer, u16 sendSize, u16 unk14,
                         u16 unk18, int unk1c, int unk20, int unk24, int unk28);

BOOL func_0201dec4(void) {
    int result;

    if (gWhState == 4 || gWhState == 5 || gWhState == 6) {
        return 1;
    }
    Wh_SetState(4);
    result = func_020535f0(Wh_OnParentPackets, data_02186dc0, (u16)gWhReceiveBytes,
                           gWhSendBuffer, gWhSendBytes, 1, 0, 0, 0, 0, 0);
    if (result == 2) {
        return 1;
    }
    Wh_SetError(result);
    return 0;
}
