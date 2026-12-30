#include "../game/wireless_library.h"
#include "game/wm_records.h"
#include "../game/wh_messages.h"

typedef int BOOL;
typedef unsigned short u16;

typedef void (*TraceFunc)(const char *format, ...);

extern TraceFunc gWhLog;
extern BOOL (*gWhAcceptChild)(WmParentEvent *event);
extern u16 gWhPresentAids;
extern const char data_02068c84[];
extern const char data_02068cb0[];

extern void Wh_SetError(int code);
extern void Wh_SetState(int state);
extern BOOL func_0201de7c(void);

void Wh_OnParentEvent(WmEvent *response) {
    WmParentEvent *event = &response->parent;
    u16 bit = 1 << event->aid;
    int result;

    if (event->error != 0) {
        Wh_SetError(event->error);
        Wh_SetState(9);
        return;
    }
    switch (event->state) {
    case 7:
        if (gWhLog) {
            gWhLog(data_02068c84, event->aid);
        }
        if (gWhAcceptChild != 0 && !gWhAcceptChild(event)) {
            result = WM_Disconnect(0, event->aid);
            if (result != 2) {
                Wh_SetError(result);
                Wh_SetState(9);
            }
            return;
        }
        gWhPresentAids |= bit;
        return;
    case 9:
        if (gWhLog) {
            gWhLog(data_02068cb0, event->aid);
        }
        gWhPresentAids &= ~bit;
        return;
    case 0:
        if (!func_0201de7c()) {
            Wh_SetState(9);
        }
        return;
    case 2:
        return;
    default:
        if (gWhLog) {
            gWhLog(gWhUnknownIndicateLog, event->state);
        }
        return;
    }
}
