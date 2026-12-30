#include "../game/wh_messages.h"

#include "game/wireless.h"
#include "game/wm_records.h"

typedef unsigned short u16;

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

#define PACKET_PORT 14

typedef void (*TraceFunc)(const char *format, ...);
typedef void (*ReceiveFunc)(u16 aid, void *data, u16 length);

extern int func_02052cd4(int port, WmCallback callback, void *arg);

extern TraceFunc gWhLog;
extern ReceiveFunc gWhOnReceive;

#define LOG(args) if (gWhLog) gWhLog args

void Wh_OnPortEvent(union WmEvent *event);

void Wh_SetState(int state);

void Wh_SetReceiver(ReceiveFunc callback) {
    gWhOnReceive = callback;
    if (func_02052cd4(PACKET_PORT, Wh_OnPortEvent, 0) != WM_ERRCODE_SUCCESS) {
        Wh_SetState(WH_SYSSTATE_ERROR);
        LOG((gWhWmNotInitializedMessage));
    }
}
