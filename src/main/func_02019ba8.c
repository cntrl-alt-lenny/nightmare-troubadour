#include "game/wireless_library.h"
#include <nitro/os_thread.h>
#include <nitro/os_sync.h>
typedef unsigned short u16;
typedef int BOOL;

typedef void (*ReceiveFunc)(u16 aid, void *data, u16 size);

extern int gWirelessSendIdle;
extern OSMutex gWirelessReceiveMutex;
extern OSMutex gWirelessSendQueueMutex;

extern BOOL Wh_Init(void);
extern void Wh_SetReceiver(ReceiveFunc callback);
extern void VBlank_SetWirelessCallback(void (*callback)(void));
extern void Wh_SetGameGroup(u32 gameGroup);
extern void Wireless_StartSearch(void);
extern void Wireless_OnIndication(union WmEvent *event);
extern void Wireless_OnReceive(u16 aid, void *data, u16 size);
extern void Wireless_SendNext(void);

void func_02019ba8(void) {
    gWirelessSendIdle = 1;
    Wh_Init();
    WM_SetIndCallback(Wireless_OnIndication);
    Wh_SetReceiver(Wireless_OnReceive);
    VBlank_SetWirelessCallback(Wireless_SendNext);
    Wh_SetGameGroup(0x53);
    OS_InitMutex(&gWirelessReceiveMutex);
    OS_InitMutex(&gWirelessSendQueueMutex);
    Wireless_StartSearch();
}
