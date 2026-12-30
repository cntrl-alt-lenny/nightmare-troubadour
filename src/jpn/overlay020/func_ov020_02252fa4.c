#include "../game/ov020_shared.h"

extern int (*data_ov020_0227c114[])(void);

int func_ov020_02252fa4(void) {
    if (data_ov020_0227c114[data_ov020_0227d1d8.step] != 0) {
        if (data_ov020_0227c114[data_ov020_0227d1d8.step]() != 0) {
            data_ov020_0227d1d8.substep = 0;
            data_ov020_0227d1d8.unk8 = 0;
            data_ov020_0227d1d8.step++;
        }
        return 0;
    }
    return 1;
}
