typedef unsigned short u16;

typedef struct {
    u16 unk0;
    u16 error;
} WmEventHeader;

extern void Wh_SetError(int code);
extern void Wh_SetState(int state);

void func_0201de74(WmEventHeader *event) {
    if (event->error != 0) {
        Wh_SetError(event->error);
        Wh_SetState(9);
    }
}
