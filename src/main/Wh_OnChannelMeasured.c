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

#define NO_CHANNEL_LEFT 24 /* no channel left to measure */

typedef void (*TraceFunc)(const char *format, ...);

extern u16 gWhLowestLoad;
extern u16 gWhQuietChannels;
extern TraceFunc gWhLog;

#define LOG(args) if (gWhLog) gWhLog args

int Wh_MeasureNextChannel(int channel);

void Wh_SetState(int state);

void Wh_SetError(int code);

void Wh_OnChannelMeasured(MeasureCallback *arg) {
    int result;
    u16 load, channel;
    if (arg->error != WM_ERRCODE_SUCCESS) {
        Wh_SetError(arg->error);
        Wh_SetState(WH_SYSSTATE_ERROR);
        return;
    }
    LOG((gWhChannelLoadLog, arg->channel, arg->load));
    load = arg->load;
    channel = arg->channel;
    if (gWhLowestLoad > load) {
        gWhLowestLoad = load;
        gWhQuietChannels = 1 << (channel - 1);
    } else if (gWhLowestLoad == load) {
        gWhQuietChannels |= 1 << (channel - 1);
    }
    result = Wh_MeasureNextChannel((u16)(channel + 1));
    if (result == NO_CHANNEL_LEFT) {
        Wh_SetState(WH_SYSSTATE_MEASURECHANNEL);
        return;
    }
    if (result != WM_ERRCODE_OPERATING) Wh_SetState(WH_SYSSTATE_ERROR);
}
