#include "game/wm_records.h"
typedef unsigned short u16;

extern void Wh_SetError(int code);
extern void Wh_SetState(int state);

void func_0201de74(WmEventHeader *event) {
    if (event->error != 0) {
        Wh_SetError(event->error);
        Wh_SetState(9);
    }
}
