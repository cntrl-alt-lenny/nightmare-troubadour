#include "game/wm_records.h"
typedef int BOOL;
typedef unsigned short u16;

extern int gWhState;
extern char data_02186d20[];

extern void Wh_SetState(int state);
extern void Wh_SetError(int code);
extern int func_02054194(void (*callback)(WmEventHeader *), void *buffer);
extern void func_0201d0dc(WmEventHeader *event);

BOOL WH_StateInStartChildKeyShare(void) {
    int result;

    if (gWhState == 6) {
        return 1;
    }
    if (gWhState != 4) {
        return 0;
    }
    Wh_SetState(6);
    result = func_02054194(func_0201d0dc, data_02186d20);
    if (result == 2) {
        return 1;
    }
    Wh_SetError(result);
    return 0;
}
