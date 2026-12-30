#include "../game/ov020_effect.h"

int func_ov020_0221ab8c(Ov020Effect *effect, int player, int slot) {
    if (Ov020_EffectFitsSlot(effect, player, slot) == 0) {
        return 0;
    }
    switch (effect->choiceCount) {
    case 2:
        return effect->player != player;
    case 1:
        if ((u16)((u8)player | ((u8)slot << 8)) == Ov020_GetTargetSlot(effect, 0)) {
            return 0;
        }
        /* fallthrough */
    case 0:
        if (effect->player == player) {
            return 1;
        }
        break;
    }
    return 0;
}
