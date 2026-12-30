#include "game/sound_entry.h"
typedef unsigned short u16;
typedef unsigned int u32;

extern short data_021ab714;

int func_0202d85c(void) {
    int active = 0;
    int index;

    if (data_021ab760[0] != 0) {
        if (data_021ab760[0]->unk4e < 0) {
            data_021ab760[0] = 0;
        } else if ((data_021ab760[0]->unk4c & 0x11) == 0) {
            active = 1;
        }
    }
    if (data_021ab760[1] != 0) {
        if (data_021ab760[1]->unk4e < 0) {
            data_021ab760[1] = 0;
        } else if ((data_021ab760[1]->unk4c & 0x11) == 0) {
            active |= 2;
        }
    }
    index = active - 1;
    if (index >= 2) {
        index = data_021ab714;
    } else {
        data_021ab714 = index;
    }
    return index;
}
