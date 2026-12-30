#include "game/wm_parent_info.h"
#include <nitro/os_cache.h>
#include "../game/wh_messages.h"

extern void func_02048508(const void *start, unsigned int size);

typedef int BOOL;
typedef unsigned short u16;
typedef unsigned int u32;

typedef void (*TraceFunc)(const char *format, ...);

extern int gWhState;
extern TraceFunc gWhLog;
extern int gWhReceiveBytes;
extern int gWhSendBytes;
extern int gWhRole;
extern WmParentBuffer gWhParentInfo;

extern void OS_HaltForever(void);
extern void Wh_SetState(int state);
extern void MI_CpuCopyBytes(const void *src, void *dst, unsigned int size);
extern BOOL func_0201d588(void);

BOOL func_0201c498(int role, const void *parent) {
    if (gWhState != 1) {
        OS_HaltForever();
    }
    gWhReceiveBytes = 0xc0;
    gWhSendBytes = 0x20;
    if (gWhLog) {
        gWhLog(gWhReceiveBufferSizeLog, gWhReceiveBytes);
    }
    if (gWhLog) {
        gWhLog(gWhSendBufferSizeFormat, gWhSendBytes);
    }
    gWhRole = role;
    Wh_SetState(3);
    switch (role) {
    case 1:
    case 3:
    case 5:
        MI_CpuCopyBytes(parent, &gWhParentInfo, 0xc0);
        func_02048508(&gWhParentInfo, 0xc0);
        return func_0201d588();
    }
    if (gWhLog) {
        gWhLog(gWhUnknownConnectModeFormat, role);
    }
    return 0;
}
