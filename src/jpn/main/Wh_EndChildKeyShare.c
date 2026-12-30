#include "game/wm_records.h"
typedef int BOOL;

extern int gWhState;

extern void Wh_SetState(int state);
extern void Wh_SetError(int code);
extern int func_020540d4(void (*callback)(WmEventHeader *));
extern void func_0201dbdc(WmEventHeader *event);

BOOL Wh_EndChildKeyShare(void) {
    int result;

    if (gWhState != 6) {
        return 0;
    }
    Wh_SetState(3);
    result = func_020540d4(func_0201dbdc);
    if (result == 2) {
        return 1;
    }
    Wh_SetError(result);
    return 0;
}
