#include "../game/ov020_battle.h"

extern int func_ov020_021baa28(int player, int sourceId);

int Ov020_CanActivateAstralBarrier(Ov020Effect *effect, Ov020Effect *previous) {
    if (previous != 0) {
        if (previous->id == effect->id) {
            return 0;
        }
    }
    if (effect->event == 0x12 || effect->event == 0x13) {
        if (gOv020_Battle.other == effect->player && gOv020_Battle.direct == 0) {
            if (func_ov020_021baa28(gOv020_Battle.other, 0x1318) == 0) {
                return 2;
            }
        }
    }
    return effect->category == 0;
}
