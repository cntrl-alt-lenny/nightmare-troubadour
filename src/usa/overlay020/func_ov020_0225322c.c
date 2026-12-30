#include "../game/ov020_shared.h"

extern int (*data_ov020_0227c3b4[])(void);

int func_ov020_0225322c(void) {
    if (data_ov020_0227c3b4[data_ov020_0227d478.step] != 0) {
        if (data_ov020_0227c3b4[data_ov020_0227d478.step]() != 0) {
            data_ov020_0227d478.substep = 0;
            data_ov020_0227d478.unk8 = 0;
            data_ov020_0227d478.step++;
        }
        return 0;
    }
    return 1;
}
