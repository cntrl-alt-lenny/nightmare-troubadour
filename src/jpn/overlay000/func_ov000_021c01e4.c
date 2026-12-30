#include "../game/ov000_shared.h"

extern int func_ov015_0227a780(void);

int func_ov000_021c01e4(void) {
    if (data_ov000_02271f10.unk0) {
        return 1;
    }
    return func_ov015_0227a780() == 0;
}
