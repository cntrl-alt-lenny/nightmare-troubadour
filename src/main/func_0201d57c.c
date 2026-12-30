typedef int BOOL;
typedef unsigned short u16;

typedef struct {
    u16 unk0;
    u16 error;
    u16 unk4;
    u16 unk6;
    u16 state;
    u16 aid;
} WmStartParentEvent;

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

void func_0201d57c(WmStartParentEvent *event) {
    if (event->error != 0) {
        Wh_SetError(event->error);
        if (event->error == 12) {
            Wh_SetState(9);
            return;
        }
        if (event->error == 11) {
            Wh_SetState(9);
            return;
        }
        if (event->error == 1) {
            Wh_SetState(8);
            return;
        }
        Wh_SetState(9);
        return;
    }
    if (event->state == 8) {
        if (gWhLog) {
            gWhLog(data_02069758);
        }
        Wh_SetState(9);
        return;
    }
    if (event->state == 7) {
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
        gWhOwnAid = event->aid;
        return;
    }
    if (event->state == 6) {
        return;
    }
    if (event->state == 9) {
        if (gWhLog) {
            gWhLog(data_020697a0);
        }
        Wh_SetError(20);
        Wh_SetState(9);
        return;
    }
    if (gWhLog) {
        gWhLog(data_020697bc, event->state, func_0201e4b4(event->state));
    }
    Wh_SetState(9);
}
