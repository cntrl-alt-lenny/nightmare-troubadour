#include "game/wm_records.h"
typedef int BOOL;

extern int gWhState;

extern void Wh_SetState(int state);
extern void Wh_SetError(int code);
extern int func_02054da0(void (*callback)(WmEventHeader *));
extern void func_0201ddcc(WmEventHeader *event);

BOOL Wh_EndChildKeyShare(void) {
    int result;

    if (gWhState != 6) {
        return 0;
    }
    Wh_SetState(3);
    result = func_02054da0(func_0201ddcc);
    if (result == 2) {
        return 1;
    }
    Wh_SetError(result);
    return 0;
}
