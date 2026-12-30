#include "../game/ov020_slot_stats.h"

typedef unsigned int u32;

extern int func_ov020_021c4284(int a, int b, int *c);

int func_ov020_021c41d4(int a, int b, int c) {
    int unk;

    if (c == func_ov020_021c4284(a, b, &unk)) {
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
