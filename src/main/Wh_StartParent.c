#include "game/wireless.h"
#include "game/wm_records.h"

typedef unsigned short u16;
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

extern int WM_StartParent(WmCallback callback);

extern u16 gWhPresentAids;
extern u16 gWhOwnAid;
extern int gWhState;

void Wh_OnParentEvent(union WmEvent *event);

void Wh_SetError(int code);

/* Starts the parent. */
BOOL Wh_StartParent(void) {
    int result;
    if (gWhState == WH_SYSSTATE_CONNECTED || gWhState == WH_SYSSTATE_KEYSHARING || gWhState == WH_SYSSTATE_DATASHARING)
        return TRUE;
    result = WM_StartParent(Wh_OnParentEvent);
    if (result != WM_ERRCODE_OPERATING) {
        Wh_SetError(result);
        return FALSE;
    }
    gWhOwnAid = 0;
    gWhPresentAids = 1;
    return TRUE;
}
