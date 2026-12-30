typedef int BOOL;
typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    void *foundParent;
    u16 channel;
    u16 time;
    u16 macWords[3];
    u8 pade[0x12];
} ScanParam;

typedef void (*ScanCallback)(void *parent);

extern int gWhState;
extern ScanCallback data_02188500;
extern u16 gWhWantedChannel;
extern ScanParam gWhScanParam;
extern u16 data_021884d4;

extern void OS_HaltForever(void);
extern void Wh_SetState(int state);
extern BOOL Wh_ScanNextChannel(void);

BOOL func_0201dc04(ScanCallback callback, const u16 *mac, u16 channel) {
    if (gWhState == 4) {
        OS_HaltForever();
    }
    Wh_SetState(2);
    data_02188500 = callback;
    gWhWantedChannel = channel;
    gWhScanParam.channel = 0;
    data_021884d4 = 0;
    gWhScanParam.macWords[2] = mac[2];
    gWhScanParam.macWords[1] = mac[1];
    gWhScanParam.macWords[0] = mac[0];
    if (Wh_ScanNextChannel()) {
        return 1;
    }
    Wh_SetState(9);
    return 0;
}
