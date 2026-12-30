#include "game/wm_records.h"

typedef unsigned short u16;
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

typedef void (*ReceiveFunc)(u16 aid, void *data, u16 length);

extern u16 gWhPresentAids;
extern u16 gWhOwnAid;
extern int gWhSendBytes;
extern BOOL (*gWhAcceptChild)(WmParentEvent *);
extern int gWhFirstError;
extern int gWhReceiveBytes;
extern ReceiveFunc gWhOnReceive;

extern WmParentParameter gWhParentParameters;

BOOL Wh_StartManager(void);

BOOL Wh_Init(void) {
    gWhReceiveBytes = 0;
    gWhSendBytes = 0;
    gWhOnReceive = 0;
    gWhOwnAid = 0;
    gWhPresentAids = 1;
    gWhFirstError = WM_ERRCODE_SUCCESS;
    gWhParentParameters.beaconInfo = 0;
    gWhParentParameters.beaconInfoSize = 0;
    gWhAcceptChild = 0;
    if (!Wh_StartManager()) return FALSE;
    return TRUE;
}
