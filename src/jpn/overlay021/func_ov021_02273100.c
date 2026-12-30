#include "../game/ov021_shared.h"

extern int (*data_ov021_02276f28[])(void);

int func_ov021_02273100(void) {
    if (data_ov021_02276f28[data_ov021_02277100.step] != 0) {
        if (data_ov021_02276f28[data_ov021_02277100.step]() != 0) {
            data_ov021_02277100.step++;
            data_ov021_02277100.unk4 = 0;
            data_ov021_02277100.unk8 = 0;
        }
        return 0;
    }
    return 1;
}
