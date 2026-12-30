#include "../game/ov020_effect.h"

int Ov020_HasChosenSlot(Ov020Effect *effect, int player, int slot) {
    int i;

    for (i = 0; i < effect->choiceCount; i++) {
        if ((u16)((u8)player | ((u8)slot << 8)) == Ov020_GetTargetSlot(effect, i)) {
            return 1;
        }
    }
    return 0;
}
