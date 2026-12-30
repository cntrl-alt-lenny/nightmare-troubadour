#include "game/wm_records.h"
typedef int BOOL;
typedef unsigned short u16;

typedef void (*TraceFunc)(const char *format, ...);

extern TraceFunc gWhLog;
extern u16 data_02186c14;
extern const char data_02068bc0[];

extern void Wh_SetState(int state);
extern void Wh_SetError(int code);
extern BOOL func_0201d588(void);

void WH_StateOutEndScan(WmEvent *event) {
    if (event->head.error != 0) {
        Wh_SetError(event->head.error);
        return;
    }
    Wh_SetState(1);
    if (!data_02186c14) {
        return;
    }
    if (func_0201d588()) {
        return;
    }
    if (gWhLog) {
        gWhLog(data_02068bc0);
    }
    Wh_SetState(9);
}
