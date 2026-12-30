#include "../game/ov020_slot_stats.h"

typedef unsigned int u32;

extern int func_ov020_021c43c8(int a, int b, int *c);

int func_ov020_021c4318(int a, int b, int c) {
    int unk;

    if (c == func_ov020_021c43c8(a, b, &unk)) {
        return 1;
    }
    if (unk == 0 && Ov020_IsCardActiveAt(a, b, 0x18c7) != 0) {
        switch (c) {
        case 3:
        case 4:
        case 5:
        case 6:
            return 1;
        }
    }
    return 0;
}
