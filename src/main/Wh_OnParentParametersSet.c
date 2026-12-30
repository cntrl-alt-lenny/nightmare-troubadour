typedef int BOOL;
typedef unsigned short u16;

typedef struct {
    u16 unk0;
    u16 error;
} WmEventHeader;

extern void Wh_SetState(int state);
extern void Wh_SetError(int code);
extern BOOL Wh_StartParent(void);

void Wh_OnParentParametersSet(WmEventHeader *event) {
    if (event->error != 0) {
        Wh_SetError(event->error);
        Wh_SetState(9);
        return;
    }
    if (Wh_StartParent()) {
        return;
    }
    Wh_SetState(9);
}
