#include "game/wh_messages.h"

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

enum {
    WM_STATECODE_PARENT_START = 0,
    WM_STATECODE_BEACON_SENT = 2,
    WM_STATECODE_SCAN_START,
    WM_STATECODE_PARENT_NOT_FOUND,
    WM_STATECODE_PARENT_FOUND,
    WM_STATECODE_CONNECT_START,
    WM_STATECODE_CONNECTED,
    WM_STATECODE_BEACON_LOST,
    WM_STATECODE_DISCONNECTED,
    WM_STATECODE_MP_START,
    WM_STATECODE_MPEND_IND,
    WM_STATECODE_MP_IND,
    WM_STATECODE_MPACK_IND,
    WM_STATECODE_PORT_RECV = 21,
    WM_STATECODE_DISCONNECTED_FROM_MYSELF = 26,
    EVENT_COUNT
};

#define PACKET_PORT 14

typedef void (*TraceFunc)(const char *format, ...);
typedef void (*ReceiveFunc)(u16 aid, void *data, u16 length);

extern int func_020539a0(int port, WmCallback callback, int arg);

extern TraceFunc gWhLog;
extern ReceiveFunc gWhOnReceive;

#define LOG(args) if (gWhLog) gWhLog args

void Wh_OnPortEvent(union WmEvent *event);

void Wh_SetState(int state);

void Wh_SetReceiver(ReceiveFunc callback) {
    gWhOnReceive = callback;
    if (func_020539a0(PACKET_PORT, Wh_OnPortEvent, 0) != WM_ERRCODE_SUCCESS) {
        Wh_SetState(WH_SYSSTATE_ERROR);
        LOG((gWhWmNotInitializedMessage));
    }
}
