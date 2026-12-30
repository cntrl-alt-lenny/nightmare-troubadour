#include "game/wm_records.h"
extern void Wh_SetError(int code);
extern int func_020540d4(void (*callback)(WmEventHeader *));
extern void func_0201dbdc(WmEventHeader *event);

int func_0201dc48(void) {
    int result = func_020540d4(func_0201dbdc);

    if (result != 2) {
        Wh_SetError(result);
        return 0;
    }
    return 1;
}
