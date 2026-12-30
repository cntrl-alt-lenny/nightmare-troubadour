#include "game/wm_records.h"
typedef int BOOL;
typedef unsigned short u16;

typedef void (*TraceFunc)(const char *format, ...);

extern TraceFunc gWhLog;
extern u16 data_021884d4;
extern const char data_02069800[];

extern void Wh_SetState(int state);
extern void Wh_SetError(int code);
extern BOOL func_0201d730(void);

void WH_StateOutEndScan(WmEvent *event) {
    if (event->head.error != 0) {
        Wh_SetError(event->head.error);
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
