#include "../game/ov020_battle.h"

extern int Ov020_DestroySlot(Ov020Effect *effect, int player, int slot);

int func_ov020_02205ca4(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    Ov020_DestroySlot(effect, gOv020_Battle.other, gOv020_Battle.otherSlot);
    return 0;
}
