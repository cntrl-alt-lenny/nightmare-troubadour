#include "../game/ov020_shared.h"

extern int func_ov020_0223d540(void);

int func_ov020_0223d148(void) {
    if (data_ov020_0227d1c0.phase == 0) {
        data_ov020_0227d1c0.phase = 30;
    }
    return func_ov020_0223d540();
}
