#include "game/wm_records.h"
typedef int BOOL;
typedef unsigned short u16;

extern void Wh_SetState(int state);
extern void Wh_SetError(int code);
extern BOOL Wh_StartParent(void);

void Wh_OnParentParametersSet(WmEvent *event) {
    if (event->head.error != 0) {
        Wh_SetError(event->head.error);
        Wh_SetState(9);
        return;
    }
    if (Wh_StartParent()) {
        return;
    }
    Wh_SetState(9);
}
