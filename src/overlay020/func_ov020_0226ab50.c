#include "game/ov020_shared.h"

typedef struct {
    char pad0[0x2c];
    int actions[5];
    int unk40[5];
    int unk54[5];
} Ov020ActionMenu;

extern Ov020_02282ac8 data_ov020_02282ac8;
extern Ov020DuelView data_ov020_0228204c;

void func_ov020_0226ab50(Ov020ActionMenu *menu, int mask) {
    int button;
    int action;

    button = 1;
    menu->unk40[0] = data_ov020_02282ac8.unkA4 + 0xd;
    action = 0;
    while (action < 11 && button < 4) {
        if (mask & (1 << action)) {
            menu->unk40[button] = action;
            button++;
        }
        action++;
    }
    while (button < 4) {
        int index = button;
        button++;
        menu->unk40[index] = -1;
    }
    menu->unk40[4] = -1;
    if (data_ov020_0228204c.unkA14 == 0) {
        return;
    }
    switch (data_ov020_0228204c.unkA10) {
    case 2:
    case 3:
        menu->unk40[4] = 0xf;
        return;
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        menu->unk40[4] = 0x10;
        return;
    case 0:
    case 1:
    case 9:
    case 10:
        return;
    }
}
