#include "game/wireless_parent.h"
typedef int BOOL;
typedef unsigned char u8;
typedef unsigned short u16;

#define PARENT_MAX 32

typedef void (*ScanCallback)(ParentInfo *parent);

extern int gWirelessState;
extern int gWirelessMode;
extern int data_02184ba4;
extern u16 data_02184b98;
extern const u16 data_020624c4[3];
extern const u16 data_020624cc[3];
extern ParentInfo gWirelessParents[PARENT_MAX];
extern int gWirelessParentTimers[PARENT_MAX];

extern int Wh_GetState(void);
extern void Wireless_ClearReceived(void);
extern BOOL Wh_End(void);
extern BOOL func_0201da5c(ScanCallback callback, const u16 *mac, u16 channel);
extern BOOL func_0201cbac(void);
extern BOOL func_0201c498(int role, const void *parent);
extern void WH_Finalize(void);
extern BOOL Wh_StopScan(void);
extern BOOL Wireless_IsParent(void);
extern void Wh_Reset(void);
extern u16 Wh_ChooseChannel(void);
extern BOOL Wh_StartAsParent(int mode, u16 sessionId, u16 channel);
extern void Wireless_AddParent(ParentInfo *parent);

void Wireless_Update(void) {
    int i;
    u16 channel;

    switch (Wh_GetState()) {
    case 0:
        gWirelessState = 0;
        Wireless_ClearReceived();
        if (gWirelessMode == 1) {
            gWirelessState = 1;
        }
        return;
    case 1:
        Wireless_ClearReceived();
        switch (gWirelessMode) {
        case 0:
        case 1:
            Wh_End();
            return;
        case 2:
            func_0201da5c(Wireless_AddParent, data_020624c4, 0);
            return;
        case 3:
            func_0201cbac();
            return;
        case 4:
            func_0201c498(1, &gWirelessParents[data_02184ba4]);
            return;
        }
        break;
    case 2:
        gWirelessState = 2;
        for (i = 0; i < PARENT_MAX; i++) {
            if (gWirelessParentTimers[i] > 0) {
                gWirelessParentTimers[i]--;
            }
        }
        switch (gWirelessMode) {
        case 0:
        case 1:
            WH_Finalize();
            return;
        case 3:
        case 4:
            Wh_StopScan();
            return;
        }
        break;
    case 4:
        gWirelessState = Wireless_IsParent() ? 3 : 4;
        switch (gWirelessMode) {
        case 2:
            Wh_Reset();
            return;
        case 0:
        case 1:
            WH_Finalize();
            return;
        }
        return;
    case 7:
        channel = Wh_ChooseChannel();
        Wh_StartAsParent(0, ++data_02184b98, channel);
        return;
    case 8:
    case 9:
    case 10:
        gWirelessState = 1;
        Wireless_ClearReceived();
        switch (gWirelessMode) {
        case 2:
            func_0201da5c(Wireless_AddParent, data_020624cc, 0);
            return;
        case 0:
            WH_Finalize();
            return;
        }
        return;
    }
}
