typedef int BOOL;
typedef unsigned short u16;

typedef struct {
    u16 unk0;
    u16 error;
} WmEventHeader;

extern int gWhState;
extern char data_021885e0[];

extern void Wh_SetState(int state);
extern void Wh_SetError(int code);
extern int func_02054e20(void (*callback)(WmEventHeader *event), void *buffer);
extern void func_0201d284(WmEventHeader *event);

BOOL WH_StateInStartChildKeyShare(void) {
    int result;

    if (gWhState == 6) {
        return 1;
    }
    if (gWhState != 4) {
        return 0;
    }
    Wh_SetState(6);
    result = func_02054e20(func_0201d284, data_021885e0);
    if (result == 2) {
        return 1;
    }
    Wh_SetError(result);
    return 0;
}
