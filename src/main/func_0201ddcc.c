typedef int BOOL;
typedef unsigned short u16;

typedef struct {
    u16 unk0;
    u16 error;
} WmEventHeader;

typedef void (*TraceFunc)(const char *format, ...);

extern TraceFunc gWhLog;
extern const char data_020698bc[];

extern void Wh_SetError(int code);
extern void Wh_Reset(void);
extern BOOL WH_StateInEndParentMP(void);

void func_0201ddcc(WmEventHeader *event) {
    if (event->error != 0) {
        Wh_SetError(event->error);
        Wh_Reset();
        return;
    }
    if (WH_StateInEndParentMP()) {
        return;
    }
    if (gWhLog) {
        gWhLog(data_020698bc);
    }
    Wh_Reset();
}
