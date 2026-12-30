#include "../game/ov020_battle.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_CanTribute(int player, int a, int b);

int func_ov020_022350b8(int player, int area, int index) {
    int slot = area + index;

    if (slot <= 4 && Ov020_CanTribute(gOv020_Battle.player, player, slot) != 0) {
        if (player != data_ov020_0227fc6c.turnPlayer || data_ov020_0227fc6c.scanIndex != slot) {
            return 0x800;
        }
    }
    return 0;
}
