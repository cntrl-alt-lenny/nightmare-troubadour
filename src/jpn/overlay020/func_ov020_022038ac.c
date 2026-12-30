#include "../game/ov020_effect.h"

extern int Ov020_ReturnSlotsToHand(Ov020Effect *effect, int mask);

int func_ov020_022038ac(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int location;
    int i;
    int mask;

    if (effect->effectNegated) {
        return 0;
    }
    mask = 0;
    for (i = 0; i < effect->choiceCount && i < 2; i++) {
        if (Ov020_IsTargetStillThere(effect, i, &location) != 0) {
            int player = location & 0xff;
            int slot = ((u16)location >> 8) & 0xff;
            mask |= 1 << (slot + (player << 4));
        }
    }
    Ov020_ReturnSlotsToHand(effect, mask);
    return 0;
}
