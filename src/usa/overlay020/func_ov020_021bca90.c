#include "../game/ov020_effect.h"

extern int Ov020_IsTrapMonster(int player, int slot);

int func_ov020_021bca90(Ov020Effect *effect) {
    u32 target = Ov020_GetTargetSlot(effect, 0);
    u16 place = target;
    int player = target & 0xff;
    int slot = (place >> 8) & 0xff;

    if (effect->targetCount == 1 && (slot >= 5 || Ov020_IsTrapMonster(player, slot) != 0)) {
        return 1;
    }
    return 0;
}
