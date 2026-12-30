#include "../game/ov020_battle.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_CanTribute(int player, int a, int b);

int func_ov020_02234e30(int player, int area, int index) {
    int slot = area + index;

    if (slot <= 4 && Ov020_CanTribute(gOv020_Battle.player, player, slot) != 0) {
        if (player != data_ov020_0227f9cc.turnPlayer || data_ov020_0227f9cc.scanIndex != slot) {
            return 0x800;
        }
    }
    return 0;
}
