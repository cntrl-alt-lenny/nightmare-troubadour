#include "../game/ov000_object.h"

extern Ov000Object *data_ov000_022718a8;
extern unsigned int Touch_IsHeld(void);

void func_ov000_021b9694(void) {
    if (Touch_IsHeld() == 0) {
        data_ov000_022718a8 = 0;
    }
}
