#include "game/ov020_battle.h"
#include "game/ov020_effect.h"

extern int Ov020_DestroySlot(Ov020Effect *effect, int player, int slot);

int func_ov020_02207dac(Ov020Effect *effect) {
    Ov020_DestroySlot(effect, gOv020_Battle.other, gOv020_Battle.otherSlot);
    return 0;
}
