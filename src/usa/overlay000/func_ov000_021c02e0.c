#include "../game/ov000_shared.h"

extern int func_ov015_0227c960(void);

int func_ov000_021c02e0(void) {
    if (data_ov000_022740f0.unk0) {
        return 1;
    }
    return func_ov015_0227c960() == 0;
}
