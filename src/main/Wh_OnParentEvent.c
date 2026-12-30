typedef int BOOL;
typedef unsigned short u16;

typedef struct {
    u16 unk0;
    u16 error;
    u16 pad4[2];
    u16 state;
    u16 pada[3];
    u16 aid;
} WmParentEvent;

typedef void (*TraceFunc)(const char *format, ...);
typedef void (*WmCallback)(void *event);

extern TraceFunc gWhLog;
extern BOOL (*gWhAcceptChild)(WmParentEvent *event);
extern u16 gWhPresentAids;
extern const char data_02069904[];
extern const char data_02069930[];
extern const char gWhUnknownIndicateLog[];

extern void Wh_SetError(int code);
extern void Wh_SetState(int state);
extern int WM_Disconnect(WmCallback callback, unsigned int aid);
extern BOOL func_0201e06c(void);

void Wh_OnParentEvent(WmParentEvent *event) {
    u16 bit = 1 << event->aid;
    int result;

    if (event->error != 0) {
        Wh_SetError(event->error);
        Wh_SetState(9);
        return;
    }
    switch (event->state) {
    case 7:
        if (gWhLog) {
            gWhLog(data_02069904, event->aid);
        }
        if (gWhAcceptChild != 0 && !gWhAcceptChild(event)) {
            result = WM_Disconnect(0, event->aid);
            if (result != 2) {
                Wh_SetError(result);
                Wh_SetState(9);
            }
            return;
        }
        gWhPresentAids |= bit;
        return;
    case 9:
        if (gWhLog) {
            gWhLog(data_02069930, event->aid);
        }
        gWhPresentAids &= ~bit;
        return;
    case 0:
        if (!func_0201e06c()) {
            Wh_SetState(9);
        }
        return;
    case 2:
        return;
    default:
        if (gWhLog) {
            gWhLog(gWhUnknownIndicateLog, event->state);
        }
        return;
    }
}
