#include "../game/ov020_shared.h"

extern int func_ov020_0223e984(int player, int area, int index);

int func_ov020_0223b858(int player, int id) {
    int side;
    int slot;

    data_ov020_0227d460.player = player;
    data_ov020_0227d460.card = id;
    for (side = 0; side < 2; side++) {
        for (slot = 0; slot <= 4; slot++) {
            if (func_ov020_0223e984(side, slot, 0) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
