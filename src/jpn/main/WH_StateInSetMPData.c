#include "../game/wireless_library.h"
#include <nitro/os_cache.h>
#include "../game/wh_messages.h"

#include "game/wm_records.h"

extern void func_020484c8(const void *start, unsigned int size);

typedef unsigned char u8;
typedef unsigned int u32;
typedef int BOOL;

#define FALSE 0
#define TRUE 1
#define ALIGNED(n) __attribute__((aligned(n)))

#define PACKET_PORT 14

typedef void (*TraceFunc)(const char *format, ...);

extern int gWhSendBytes;
extern TraceFunc gWhLog;

extern u8 gWhSendBuffer[0x20];

#define LOG(args) if (gWhLog) gWhLog args

void Wh_OnDataSent(union WmEvent *event);

char *Wh_GetErrorName(int code);

/* Sends data, then tells the caller whether that worked. */
BOOL WH_StateInSetMPData(const void *data, int size, void (*done)(BOOL ok)) {
    int result;
    func_020484c8(gWhSendBuffer, gWhSendBytes);
    result = WM_SetMPDataToPortEx(Wh_OnDataSent, done, (void *)data, size, 0xffff, PACKET_PORT, 2);
    if (result != WM_ERRCODE_OPERATING) {
        LOG((gWhSetMpDataFailedLog, Wh_GetErrorName(result)));
        return FALSE;
    }
    return TRUE;
}
