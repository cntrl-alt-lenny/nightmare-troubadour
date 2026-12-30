#include "../game/ov000_shared.h"

extern int func_ov015_0227b484(int, int);

int func_ov015_0227c4f8(void) {
    int dist = func_ov015_0227b484(data_ov015_02282348.unk450, data_ov015_02282348.unk454);
    int level = 0;

    if (dist < 0x2000) {
        level = 3;
    } else if (dist < 0x1e000) {
        level = 2;
    } else if (dist < 0x50000) {
        level = 1;
    }
    return level;
}
