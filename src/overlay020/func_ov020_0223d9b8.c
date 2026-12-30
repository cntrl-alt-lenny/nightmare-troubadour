#include "game/ov020_shared.h"

extern Ov020Summon data_ov020_0227f840;
extern int func_ov020_02240ae4(int player, int area, int index);

int func_ov020_0223d9b8(int player, int id) {
    int side;
    int slot;

    data_ov020_0227f840.player = player;
    data_ov020_0227f840.card = id;
    for (side = 0; side < 2; side++) {
        for (slot = 0; slot <= 4; slot++) {
            if (func_ov020_02240ae4(side, slot, 0) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
