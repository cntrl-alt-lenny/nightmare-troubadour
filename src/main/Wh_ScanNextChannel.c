#include "game/wireless.h"
#include "game/wm_records.h"

typedef unsigned char u8;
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

#define CHANNELS_RADIO_OFF 0x8000

typedef struct {
    WmScanParameter request;
    u8 tail[0x20 - sizeof(WmScanParameter)];
} ScanParam;

#include "game/wm_parent_info.h"

extern void OS_HaltForever(void);
extern int WM_StartScan(WmCallback callback, struct WmScanParameter *msg);

extern u16 gWhWantedChannel;
extern int gWhState;

extern ScanParam gWhScanParam;
extern WmParentBuffer gWhParentInfo;

#define STOP_UNLESS(exp) ((void)((exp) || (OS_HaltForever(), 0)))

void WH_StateOutStartScan(union WmEvent *event);

void Wh_SetError(int code);

/* Scans the next channel allowed. */
BOOL Wh_ScanNextChannel(void) {
    int result;
    int channels;
    STOP_UNLESS(gWhState == WH_SYSSTATE_SCANNING);
    channels = WM_GetAllowedChannel();
    if (channels == CHANNELS_RADIO_OFF) {
        Wh_SetError(WM_ERRCODE_ILLEGAL_STATE);
        return FALSE;
    }
    if (channels == 0) {
        Wh_SetError(WH_ERRCODE_NO_RADIO);
        return FALSE;
    }
    if (gWhWantedChannel == 0) {
        while (TRUE) {
            gWhScanParam.request.channel++;
            if (gWhScanParam.request.channel > 16) gWhScanParam.request.channel = 1;
            if (channels & (1 << (gWhScanParam.request.channel - 1))) break;
        }
    } else {
        gWhScanParam.request.channel = gWhWantedChannel;
    }
    gWhScanParam.request.time = WM_GetDispersionScanPeriod();
    gWhScanParam.request.foundParent = &gWhParentInfo.parent;
    result = WM_StartScan(WH_StateOutStartScan, &gWhScanParam.request);
    if (result != WM_ERRCODE_OPERATING) {
        Wh_SetError(result);
        return FALSE;
    }
    return TRUE;
}
