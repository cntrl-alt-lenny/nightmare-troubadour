#include "game/wireless.h"
#include "game/wm_records.h"

typedef int BOOL;

#define FALSE 0
#define TRUE 1
#define ALIGNED(n) __attribute__((aligned(n)))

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

extern int WM_SetParentParameter(WmCallback callback, struct WmParentParameter *c);

extern WmParentParameter gWhParentParameters;

void Wh_OnParentParametersSet(union WmEvent *event);

void Wh_SetState(int state);

void Wh_SetError(int code);

/* Sets the parameters of the parent. */
BOOL Wh_SetParentParameters(void) {
    int result;
    Wh_SetState(WH_SYSSTATE_BUSY);
    result = WM_SetParentParameter(Wh_OnParentParametersSet, &gWhParentParameters);
    if (result == WM_ERRCODE_OPERATING) return TRUE;
    Wh_SetError(result);
    Wh_SetState(WH_SYSSTATE_ERROR);
    return FALSE;
}
