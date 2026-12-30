#include "../game/ov020_shared.h"

extern int (*data_ov020_0227c134[])(void);

int func_ov020_02253fc4(void) {
    if (data_ov020_0227c134[data_ov020_02280448.step] != 0) {
        if (data_ov020_0227c134[data_ov020_02280448.step]() != 0) {
            data_ov020_02280448.step++;
            data_ov020_02280448.unk4 = 0;
        }
        return 0;
    }
    return 1;
}
