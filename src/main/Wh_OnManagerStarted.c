#include "game/wireless.h"
#include "game/wm_records.h"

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

extern int WM_SetIndCallback(WmCallback callback);

void Wh_OnIndication(union WmEvent *event);

void Wh_SetState(int state);

void Wh_SetError(int code);

void Wh_OnManagerStarted(union WmEvent *event) {
    int result;
    if (event->head.error != WM_ERRCODE_SUCCESS) {
        Wh_SetError(event->head.error);
        Wh_SetState(WH_SYSSTATE_FATAL);
        return;
    }
    result = WM_SetIndCallback(Wh_OnIndication);
    if (result != WM_ERRCODE_SUCCESS) {
        Wh_SetError(result);
        Wh_SetState(WH_SYSSTATE_FATAL);
        return;
    }
    Wh_SetState(WH_SYSSTATE_IDLE);
}
