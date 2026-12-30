#include "game/wireless_parent.h"
typedef int BOOL;
typedef unsigned char u8;
typedef unsigned short u16;

#include "game/wm_records.h"

typedef void (*ScanCallback)(ParentInfo *parent);

extern int gWhState;
extern ScanCallback data_02186c40;
extern u16 gWhWantedChannel;
extern ScanParam gWhScanParam;
extern u16 data_02186c14;

extern void OS_HaltForever(void);
extern void Wh_SetState(int state);
extern BOOL Wh_ScanNextChannel(void);

BOOL func_0201da5c(ScanCallback callback, const u16 *mac, u16 channel) {
    if (gWhState == 4) {
        OS_HaltForever();
    }
    Wh_SetState(2);
    data_02186c40 = callback;
    gWhWantedChannel = channel;
    gWhScanParam.request.channel = 0;
    data_02186c14 = 0;
    gWhScanParam.request.macWords[2] = mac[2];
    gWhScanParam.request.macWords[1] = mac[1];
    gWhScanParam.request.macWords[0] = mac[0];
    if (Wh_ScanNextChannel()) {
        return 1;
    }
    Wh_SetState(9);
    return 0;
}
