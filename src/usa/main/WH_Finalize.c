#include "../game/wh_messages.h"

#include "game/wireless.h"

typedef int BOOL;

typedef void (*TraceFunc)(const char *format, ...);

extern int gWhRole;
extern TraceFunc gWhLog;
extern int gWhState;

#define LOG(args) if (gWhLog) gWhLog args

BOOL WH_StateInEndParentMP(void);
BOOL Wh_EndChildPackets(void);
void Wh_Reset(void);

void Wh_SetState(int state);

BOOL func_0201dc90(void);

BOOL Wh_EndChildKeyShare(void);

/* Ends whatever is going on. */
void WH_Finalize(void) {
    if (gWhState == WH_SYSSTATE_IDLE) {
        LOG((gWh_AlreadyIdleLog));
        return;
    }
    LOG((gWh_FinalizeLogFormat, gWhState));
    if (gWhState != WH_SYSSTATE_KEYSHARING && gWhState != WH_SYSSTATE_DATASHARING && gWhState != WH_SYSSTATE_CONNECTED) {
        Wh_SetState(WH_SYSSTATE_BUSY);
        Wh_Reset();
        return;
    }
    Wh_SetState(WH_SYSSTATE_BUSY);
    switch (gWhRole) {
    case ROLE_KEY_CHILD:
        if (!Wh_EndChildKeyShare()) Wh_Reset();
        break;
    case ROLE_PACKET_CHILD:
    case ROLE_DATA_CHILD:
        if (!Wh_EndChildPackets()) Wh_Reset();
        break;
    case ROLE_KEY_PARENT:
        if (!func_0201dc90()) Wh_Reset();
        break;
    case ROLE_PACKET_PARENT:
    case ROLE_DATA_PARENT:
        if (!WH_StateInEndParentMP()) Wh_Reset();
        break;
    }
}
