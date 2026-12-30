#include "../game/ov020_shared.h"

extern int func_ov020_0223e8dc(int player, int area, int index);

int func_ov020_0223b670(int player, int id) {
    int side;
    int slot;

    data_ov020_0227d1c0.player = player;
    data_ov020_0227d1c0.card = id;
    for (side = 0; side < 2; side++) {
        for (slot = 0; slot <= 4; slot++) {
            if (func_ov020_0223e8dc(side, slot, 0) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
