typedef unsigned short u16;

typedef struct {
    u16 unk0;
    u16 error;
} WmEventHeader;

extern void Wh_SetError(int code);

void func_0201d284(WmEventHeader *event) {
    if (event->error != 0) {
        Wh_SetError(event->error);
    }
}
