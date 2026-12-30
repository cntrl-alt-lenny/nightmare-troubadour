typedef int BOOL;
typedef unsigned short u16;

typedef struct {
    u16 unk0;
    u16 error;
} WmEventHeader;

typedef union {
    u16 words[0x160];
} WmParentBuffer;

typedef void (*TraceFunc)(const char *format, ...);

extern int gWhState;
extern TraceFunc gWhLog;
extern WmParentBuffer gWhParentInfo;
extern const char data_020697d4[];

extern void Wh_SetState(int state);
extern void Wh_SetError(int code);
extern void func_0201d57c(WmEventHeader *event);
extern int func_02053b50(void (*callback)(WmEventHeader *event), void *parent, void *unk8,
                         int unkc, int unk10);

BOOL func_0201d730(void) {
    int result;

    if (gWhState == 4 || gWhState == 5 || gWhState == 6) {
        if (gWhLog) {
            gWhLog(data_020697d4);
        }
        return 1;
    }
    Wh_SetState(3);
    result = func_02053b50(func_0201d57c, &gWhParentInfo, 0, 1, 0);
    if (result == 2) {
        return 1;
    }
    Wh_SetError(result);
    return 0;
}
