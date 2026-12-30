#include "game/wm_records.h"
extern void Wh_SetError(int code);
extern int func_02054114(void (*callback)(WmEventHeader *));
extern void func_0201dc24(WmEventHeader *event);

int func_0201dc90(void) {
    int result = func_02054114(func_0201dc24);

    if (result != 2) {
        Wh_SetError(result);
        return 0;
    }
    return 1;
}
