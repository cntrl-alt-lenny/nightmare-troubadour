#include "../game/ov020_effect.h"

extern int Ov020_TargetsOneMonsterSlot(Ov020Effect *effect);
extern u32 Card_GetType(int id);
extern int func_ov020_021be1c0(int player, int slot);
extern int Ov020_IsAlternateEffectTarget(Ov020Effect *effect, int player, int slot);

int Ov020_CanActivateFairysHandMirror(Ov020Effect *effect, Ov020Effect *previous) {
    int player, slot;

    if (previous == 0) {
        return 0;
    }
    if (previous->category != 0) {
        return 0;
    }
    if (Ov020_TargetsOneMonsterSlot(previous) != 0 &&
            1 - effect->player == (previous->player ^ previous->swapPlayer)) {
        if (Card_GetType(previous->id) == 0x16) {
            for (player = 0; player < 2; player++) {
                for (slot = 0; slot < 5; slot++) {
                    if (func_ov020_021be1c0(player, slot) != 0 &&
                            Ov020_IsAlternateEffectTarget(previous, player, slot) != 0) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
