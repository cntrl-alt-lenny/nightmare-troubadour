#include "game/wireless.h"
#include "game/wm_records.h"

typedef int BOOL;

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

BOOL Wh_LeaveParent(void);
void WH_Finalize(void);

void Wh_SetState(int state);

void Wh_SetError(int code);

void Wh_OnChildPacketsEnded(union WmEvent *event) {
    if (event->head.error != WM_ERRCODE_SUCCESS) {
        Wh_SetError(event->head.error);
        WH_Finalize();
        return;
    }
    if (Wh_LeaveParent()) return;
    Wh_SetState(WH_SYSSTATE_ERROR);
}
