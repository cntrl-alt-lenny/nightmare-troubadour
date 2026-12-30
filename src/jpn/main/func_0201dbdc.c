#include "game/wm_records.h"
typedef int BOOL;
typedef unsigned short u16;

typedef void (*TraceFunc)(const char *format, ...);

extern TraceFunc gWhLog;
extern const char data_02068c3c[];

extern void Wh_SetError(int code);
extern void Wh_Reset(void);
extern BOOL WH_StateInEndParentMP(void);

void func_0201dbdc(WmEventHeader *event) {
    if (event->error != 0) {
        Wh_SetError(event->error);
        Wh_Reset();
        return;
    }
    if (WH_StateInEndParentMP()) {
        return;
    }
    if (gWhLog) {
        gWhLog(data_02068c3c);
    }
    Wh_Reset();
}
