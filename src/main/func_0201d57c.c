#include "game/wm_records.h"
typedef int BOOL;
typedef unsigned short u16;

typedef void (*TraceFunc)(const char *format, ...);

extern TraceFunc gWhLog;
extern u16 gWhOwnAid;
extern const char data_02069758[];
extern const char data_0206976c[];
extern const char data_02069780[];
extern const char data_020697a0[];
extern const char data_020697bc[];

extern void Wh_SetError(int code);
extern void Wh_SetState(int state);
extern BOOL func_0201d4e4(void);
extern const char *func_0201e4b4(unsigned int code);

void func_0201d57c(WmEvent *event) {
    if (event->connect.error != 0) {
        Wh_SetError(event->connect.error);
        if (event->connect.error == 12) {
            Wh_SetState(9);
            return;
        }
        if (event->connect.error == 11) {
            Wh_SetState(9);
            return;
        }
        if (event->connect.error == 1) {
            Wh_SetState(8);
            return;
        }
        Wh_SetState(9);
        return;
    }
    if (event->connect.state == 8) {
        if (gWhLog) {
            gWhLog(data_02069758);
        }
        Wh_SetState(9);
        return;
    }
    if (event->connect.state == 7) {
        if (gWhLog) {
            gWhLog(data_0206976c);
        }
        Wh_SetState(4);
        if (!func_0201d4e4()) {
            if (gWhLog) {
                gWhLog(data_02069780);
            }
            Wh_SetState(3);
            return;
        }
        gWhOwnAid = event->connect.aid;
        return;
    }
    if (event->connect.state == 6) {
        return;
    }
    if (event->connect.state == 9) {
        if (gWhLog) {
            gWhLog(data_020697a0);
        }
        Wh_SetError(20);
        Wh_SetState(9);
        return;
    }
    if (gWhLog) {
        gWhLog(data_020697bc, event->connect.state, func_0201e4b4(event->connect.state));
    }
    Wh_SetState(9);
}
