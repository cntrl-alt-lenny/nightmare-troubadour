typedef int BOOL;
typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 unk0;
    u16 error;
} WmEventHeader;

extern int gWhSendBytes;
extern int gWhReceiveBytes;
extern u8 gWhSendBuffer[0x20];
extern u8 data_02188680[];

extern void Wh_SetError(int code);
extern void WH_StateOutStartChildMP(WmEventHeader *event);
extern int func_0205427c(void (*callback)(WmEventHeader *event), void *receiveBuffer,
                         u16 receiveSize, void *sendBuffer, u16 sendSize, int unk14,
                         int unk18, int unk1c, int unk20, int unk24, int unk28);

BOOL func_0201d4e4(void) {
    int result;

    result = func_0205427c(WH_StateOutStartChildMP, data_02188680, gWhReceiveBytes,
                           gWhSendBuffer, gWhSendBytes, 1, 0, 0, 0, 0, 0);
    if (result == 2) {
        return 1;
    }
    Wh_SetError(result);
    return 0;
}
