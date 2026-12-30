typedef int BOOL;
typedef unsigned short u16;

typedef struct {
    u16 unk0;
    u16 error;
} WmEventHeader;

typedef void (*TraceFunc)(const char *format, ...);

extern TraceFunc gWhLog;
extern u16 data_021884d4;
extern const char data_02069800[];

extern void Wh_SetState(int state);
extern void Wh_SetError(int code);
extern BOOL func_0201d730(void);

void WH_StateOutEndScan(WmEventHeader *event) {
    if (event->error != 0) {
        Wh_SetError(event->error);
        return;
    }
    Wh_SetState(1);
    if (!data_021884d4) {
        return;
    }
    if (func_0201d730()) {
        return;
    }
    if (gWhLog) {
        gWhLog(data_02069800);
    }
    Wh_SetState(9);
}
