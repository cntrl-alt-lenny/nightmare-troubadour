#include "../game/save.h"

extern u8 data_0205fc90[];

extern int func_02007bf4(int index, int bit);
extern unsigned char func_02007628(int id);

int func_02007c28(int id) {
    if (func_02007bf4(1, data_0205fc90[id - 1] - 1) == 0) {
        switch (id) {
        case 1:
            if (gSave.unk4b8 == 10 && (func_02007628(id) & 1)) {
                return 1;
            }
            return 0;
        case 3:
            if (gSave.unk4b8 == 10 && (func_02007628(id) & 2)) {
                return 1;
            }
            return 0;
        case 8:
            if (gSave.unk4b8 == 10 && (func_02007628(id) & 4)) {
                return 1;
            }
            return 0;
        default:
            return 1;
        }
    }
    return 0;
}
