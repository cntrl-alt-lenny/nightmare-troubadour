#include "game/wh_messages.h"

#include "game/wm_records.h"

typedef unsigned char u8;
typedef unsigned int u32;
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

#define PACKET_PORT 14

typedef void (*TraceFunc)(const char *format, ...);

extern void DC_FlushRange(const void *start, u32 size);
extern int WM_SetMPDataToPortEx(WmCallback callback, void *arg, void *data, unsigned int size,
    unsigned short aids, unsigned short port, unsigned short priority);

extern int gWhSendBytes;
extern TraceFunc gWhLog;

extern u8 gWhSendBuffer[0x20];

#define LOG(args) if (gWhLog) gWhLog args

void Wh_OnDataSent(union WmEvent *event);

char *Wh_GetErrorName(int code);

/* Sends data, then tells the caller whether that worked. */
BOOL WH_StateInSetMPData(const void *data, int size, void (*done)(BOOL ok)) {
    int result;
    DC_FlushRange(gWhSendBuffer, gWhSendBytes);
    result = WM_SetMPDataToPortEx(Wh_OnDataSent, done, (void *)data, size, 0xffff, PACKET_PORT, 2);
    if (result != WM_ERRCODE_OPERATING) {
        LOG((gWhSetMpDataFailedLog, Wh_GetErrorName(result)));
        return FALSE;
    }
    return TRUE;
}
