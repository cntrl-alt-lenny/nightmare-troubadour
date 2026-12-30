#include "../game/ov021_shared.h"

extern int (*data_ov021_02279108[])(void);

int func_ov021_022752e0(void) {
    if (data_ov021_02279108[data_ov021_022792e0.step] != 0) {
        if (data_ov021_02279108[data_ov021_022792e0.step]() != 0) {
            data_ov021_022792e0.step++;
            data_ov021_022792e0.unk4 = 0;
            data_ov021_022792e0.unk8 = 0;
        }
        return 0;
    }
    return 1;
}
