#include "../game/ov020_shared.h"

extern int (*data_ov020_0227c3d4[])(void);

int func_ov020_0225424c(void) {
    if (data_ov020_0227c3d4[data_ov020_022806e8.step] != 0) {
        if (data_ov020_0227c3d4[data_ov020_022806e8.step]() != 0) {
            data_ov020_022806e8.step++;
            data_ov020_022806e8.unk4 = 0;
        }
        return 0;
    }
    return 1;
}
