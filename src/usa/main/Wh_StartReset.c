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

extern int WM_Reset(WmCallback callback);

void Wh_OnReset(union WmEvent *event);

void Wh_SetState(int state);

void Wh_SetError(int code);

BOOL Wh_StartReset(void) {
    int result;
    Wh_SetState(WH_SYSSTATE_BUSY);
    result = WM_Reset(Wh_OnReset);
    if (result == WM_ERRCODE_OPERATING) return TRUE;
    Wh_SetError(result);
    return FALSE;
}
