#include "game/wireless.h"
#include "game/wm_records.h"

typedef int BOOL;

#define FALSE 0
#define TRUE 1

enum {
    WM_ERRCODE_SUCCESS,
    WM_ERRCODE_FAILED,
    WM_ERRCODE_OPERATING,
    WM_ERRCODE_ILLEGAL_STATE,
    WM_ERRCODE_FIFO_ERROR = 8,
    WM_ERRCODE_TIMEOUT,
    WM_ERRCODE_NO_ENTRY = 11,
    WM_ERRCODE_OVER_MAX_ENTRY,
    WM_ERRCODE_INVALID_POLLBITMAP,
    WM_ERRCODE_SEND_FAILED = 15,
    WH_ERRCODE_DISCONNECTED = 20,
    WH_ERRCODE_PARENT_NOT_FOUND,
    WH_ERRCODE_NO_RADIO,
    ERROR_COUNT
};

extern void OS_HaltForever(void);
extern int WM_End(WmCallback callback);

extern int gWhState;

#define STOP_UNLESS(exp) ((void)((exp) || (OS_HaltForever(), 0)))

void Wh_OnEnded(union WmEvent *event);

void Wh_SetState(int state);

BOOL Wh_End(void) {
    STOP_UNLESS(gWhState == WH_SYSSTATE_IDLE);
    Wh_SetState(WH_SYSSTATE_BUSY);
    if (WM_End(Wh_OnEnded) == WM_ERRCODE_OPERATING) return TRUE;
    Wh_SetState(WH_SYSSTATE_ERROR);
    return FALSE;
}
