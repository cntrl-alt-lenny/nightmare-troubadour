#include "../game/wh_messages.h"

#include "game/wireless.h"
#include "game/wm_records.h"
#include "game/wm_sharing.h"

typedef unsigned short u16;
typedef int BOOL;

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

#define SHARING_PORT 13

typedef void (*TraceFunc)(const char *format, ...);

extern int WM_StartDataSharing(struct WmDataSharing *sharing, unsigned int port,
    unsigned int aids, int stride, int isDouble);

extern int gWhRole;
extern TraceFunc gWhLog;
extern int gWhState;

extern WmDataSharing gWhDataSharing;

#define LOG(args) if (gWhLog) gWhLog args

BOOL WH_StateInStartParentKeyShare(void);

void Wh_SetState(int state);

void Wh_SetError(int code);

void Wh_OnParentPackets(union WmEvent *event) {
    int result;
    if (event->head.error != WM_ERRCODE_SUCCESS) {
        Wh_SetError(event->head.error);
        Wh_SetState(WH_SYSSTATE_ERROR);
        return;
    }
    switch (event->head.state) {
    case WM_STATECODE_MP_START:
        if (gWhRole == ROLE_KEY_PARENT) {
            if (gWhState == WH_SYSSTATE_CONNECTED) {
                if (WH_StateInStartParentKeyShare()) return;
                LOG((gWhParentKeyShareFailedText));
                Wh_SetState(WH_SYSSTATE_ERROR);
                return;
            } else if (gWhState == WH_SYSSTATE_KEYSHARING) {
                return;
            } else {
                /* not connected yet: that comes first (without this empty branch the code differs) */
            }
        } else if (gWhRole == ROLE_DATA_PARENT) {
            u16 aids = 3;      /* the parent and one child */
            result = WM_StartDataSharing(&gWhDataSharing, SHARING_PORT, aids, 16, TRUE);
            if (result != WM_ERRCODE_SUCCESS) {
                Wh_SetError(result);
                Wh_SetState(WH_SYSSTATE_ERROR);
                return;
            }
            Wh_SetState(WH_SYSSTATE_DATASHARING);
            return;
        }
        Wh_SetState(WH_SYSSTATE_CONNECTED);
        return;
    case WM_STATECODE_MP_IND:
    case WM_STATECODE_MPACK_IND:
    default:
        LOG((gWhUnknownIndicateLog, event->head.state));
        break;
    case WM_STATECODE_MPEND_IND:
        break;
    }
}
