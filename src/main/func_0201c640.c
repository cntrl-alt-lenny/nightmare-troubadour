typedef int BOOL;
typedef unsigned short u16;
typedef unsigned int u32;

typedef union {
    u16 words[0x160];
} WmParentBuffer;

typedef void (*TraceFunc)(const char *format, ...);

extern int gWhState;
extern TraceFunc gWhLog;
extern int gWhReceiveBytes;
extern int gWhSendBytes;
extern int gWhRole;
extern WmParentBuffer gWhParentInfo;
extern const char gWhReceiveBufferSizeLog[];
extern const char gWhSendBufferSizeFormat[];
extern const char gWhUnknownConnectModeFormat[];

extern void OS_HaltForever(void);
extern void Wh_SetState(int state);
extern void MI_CpuCopyBytes(const void *src, void *dst, unsigned int size);
extern void DC_FlushRange(void *start, u32 size);
extern BOOL func_0201d730(void);

BOOL func_0201c640(int role, const void *parent) {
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
        DC_FlushRange(&gWhParentInfo, 0xc0);
        return func_0201d730();
    }
    if (gWhLog) {
        gWhLog(gWhUnknownConnectModeFormat, role);
    }
    return 0;
}
