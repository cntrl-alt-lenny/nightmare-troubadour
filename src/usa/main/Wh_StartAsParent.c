#include "../game/wh_messages.h"

#include "game/wireless.h"
#include "game/wm_records.h"

typedef unsigned short u16;
typedef int BOOL;

#define FALSE 0
#define ALIGNED(n) __attribute__((aligned(n)))

typedef void (*TraceFunc)(const char *format, ...);

extern void OS_HaltForever(void);
extern u16 WM_GetDispersionBeaconPeriod(void);

extern int gWhSendBytes;
extern int gWhRole;
extern TraceFunc gWhLog;
extern int gWhState;
extern int gWhReceiveBytes;

extern WmParentParameter gWhParentParameters;

#define STOP_UNLESS(exp) ((void)((exp) || (OS_HaltForever(), 0)))
#define LOG(args) if (gWhLog) gWhLog args

void Wh_SetState(int state);

BOOL Wh_SetParentParameters(void);

/* Starts as parent. */
BOOL Wh_StartAsParent(int mode, u16 sessionId, u16 channel) {
    STOP_UNLESS(gWhState == WH_SYSSTATE_IDLE);
    gWhReceiveBytes = 0x80;
    gWhSendBytes = 0x20;
    LOG((gWhReceiveBufferSizeLog, gWhReceiveBytes));
    LOG((gWhSendBufferSizeFormat, gWhSendBytes));
    gWhRole = mode;
    Wh_SetState(WH_SYSSTATE_BUSY);
    gWhParentParameters.groupId = sessionId;
    gWhParentParameters.channel = channel;
    gWhParentParameters.beaconInterval = WM_GetDispersionBeaconPeriod();
    gWhParentParameters.parentPacketSize = 16;
    gWhParentParameters.childPacketSize = 16;
    gWhParentParameters.maxChildren = 1;
    gWhParentParameters.unk16 = 0;
    gWhParentParameters.unk12 = 0;
    gWhParentParameters.openToChildren = 1;
    gWhParentParameters.sharesKeys = mode == ROLE_KEY_PARENT ? 1 : 0;
    switch (mode) {
    case ROLE_PACKET_PARENT:
    case ROLE_KEY_PARENT:
    case ROLE_DATA_PARENT:
        return Wh_SetParentParameters();
    }
    LOG((gWhUnknownConnectModeFormat, mode));
    return FALSE;
}
