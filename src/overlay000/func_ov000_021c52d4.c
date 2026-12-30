#include "game/ov000_shared.h"

extern Ov000_0225dcc4 data_ov000_0225dcc4;

int func_ov000_021c52d4(int x, int y) {
    Ov000_0225dcc4 *state = &data_ov000_0225dcc4;
    int left = state->unk5c != 3 ? 0x22 : 0x31;
    int index;

    if (x >= left && x < 0xe1 && y >= 0x28 && y < 0x98) {
        index = (y - 0x28) / 16 * 11 + (x - 0x31) / 16;
        if (state->unk5c != 3) {
            if (index == 0x2c || index == 0x42) {
                index -= 11;
            }
        }
        return index;
    }
    return -1;
}
