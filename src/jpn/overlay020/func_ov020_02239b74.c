#include "../game/ov020_request_values.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_CanAttackMonster(int player, int slot, int other, int otherSlot, int arg4);

int func_ov020_02239b74(int player, int area, int index) {
    int slot;

    if (player == data_ov020_0227f9cc.requestPlayer) {
        slot = area + index;
        if (slot <= 4) {
            if (Ov020_CanAttackMonster(1 - player, data_ov020_022803cc.requestValues[1], player, slot, 1) != 0) {
                return 0x800;
            }
        }
    }
    return 0;
}
