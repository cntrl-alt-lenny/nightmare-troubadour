#include "../game/sound_entry.h"
typedef unsigned short u16;
typedef unsigned int u32;

extern short data_021a9e58;

int func_0202d4e4(void) {
    int active = 0;
    int index;

    if (data_021a9e9c[0] != 0) {
        if (data_021a9e9c[0]->unk4e < 0) {
            data_021a9e9c[0] = 0;
        } else if ((data_021a9e9c[0]->unk4c & 0x11) == 0) {
            active = 1;
        }
    }
    if (data_021a9e9c[1] != 0) {
        if (data_021a9e9c[1]->unk4e < 0) {
            data_021a9e9c[1] = 0;
        } else if ((data_021a9e9c[1]->unk4c & 0x11) == 0) {
            active |= 2;
        }
    }
    index = active - 1;
    if (index >= 2) {
        index = data_021a9e58;
    } else {
        data_021a9e58 = index;
    }
    return index;
}
