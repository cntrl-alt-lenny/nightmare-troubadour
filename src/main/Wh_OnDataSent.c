#include "game/wm_records.h"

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

void Wh_SetError(int code);

void Wh_OnDataSent(union WmEvent *event) {
    WmSentEvent *arg = &event->sent;
    if (arg->error != WM_ERRCODE_SUCCESS && arg->error != WM_ERRCODE_SEND_FAILED) {
        Wh_SetError(arg->error);
        return;
    }
    if (arg->done != 0) arg->done(arg->error == WM_ERRCODE_SUCCESS ? TRUE : FALSE);
}
