#include "../game/ov020_shared.h"

extern int func_ov020_0223d7c8(void);

int func_ov020_0223d3d0(void) {
    if (data_ov020_0227d460.phase == 0) {
        data_ov020_0227d460.phase = 30;
    }
    return func_ov020_0223d7c8();
}
