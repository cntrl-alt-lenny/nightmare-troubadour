#include "game/ov020_shared.h"

extern Ov020_0227f858 data_ov020_0227f858;
extern int (*data_ov020_0227e758[])(void);

int func_ov020_022553a8(void) {
    if (data_ov020_0227e758[data_ov020_0227f858.step] != 0) {
        if (data_ov020_0227e758[data_ov020_0227f858.step]() != 0) {
            data_ov020_0227f858.substep = 0;
            data_ov020_0227f858.unk8 = 0;
            data_ov020_0227f858.step++;
        }
        return 0;
    }
    return 1;
}
