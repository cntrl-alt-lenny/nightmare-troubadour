#include "../game/ov000_core.h"

int func_ov000_021b54d8(Ov000Menu *obj, int x, int y, Ov000MenuRect *cur) {
    int index = (obj->unk18_29 - 1) % 8u;
    int i;
    Ov000MenuRect *entries = obj->unk34;

    for (i = 0; i < 8; i++) {
        if (entries[index].unk0 != entries[index].unk4 && y == entries[index].unk6 + 1 &&
            x >= entries[index].unk0 && x <= entries[index].unk4 - 1) {
            int result = 8;

            if (x == entries[index].unk0) {
                result = 0xf;
            } else if (x == entries[index].unk4 - 1) {
                result = 0x10;
            } else if (x == cur->unk0) {
                result = 0xd;
            } else if (x == cur->unk4 - 1) {
                result = 0xe;
            }
            return result;
        }
        index = (index + 1) % 8;
    }
    return 0;
}
