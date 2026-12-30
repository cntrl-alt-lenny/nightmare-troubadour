#include "game/ov020_battle.h"
#include "game/ov020_shared.h"

extern Ov020DuelView data_ov020_0228204c;

extern int Ov020_CanTribute(int player, int a, int b);

int func_ov020_02237218(int player, int area, int index) {
    int slot = area + index;

    if (slot <= 4 && Ov020_CanTribute(gOv020_Battle.player, player, slot) != 0) {
        if (player != data_ov020_0228204c.turnPlayer || data_ov020_0228204c.unk9E8 != slot) {
            return 0x800;
        }
    }
    return 0;
}
