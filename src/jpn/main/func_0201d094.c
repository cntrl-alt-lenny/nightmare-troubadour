#include "game/wm_records.h"
typedef unsigned short u16;

extern void Wh_SetError(int code);

void func_0201d094(WmEventHeader *event) {
    if (event->error != 0) {
        Wh_SetError(event->error);
    }
}
