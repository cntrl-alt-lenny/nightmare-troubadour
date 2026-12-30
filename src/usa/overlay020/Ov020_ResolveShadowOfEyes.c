#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int Ov020_TryChangePosition(Ov020Effect *effect, int player, int slot, int toggleFace,
        int minFlipKind);

int Ov020_ResolveShadowOfEyes(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    if (effect->effectNegated) {
        return 0;
    }
    if (Ov020_IsTargetStillThere(effect, 0, 0) != 0) {
        int target = Ov020_GetTargetSlot(effect, 0);
        int player = target & 0xff;
        int slot = ((u16)target >> 8) & 0xff;

        if (Ov020_GetSlot(player, slot)->battlePosition == 0) {
            return 0;
        }
        if (Ov020_GetSlot(player, slot)->faceUp != 0) {
            return 0;
        }
        Ov020_TryChangePosition(effect, player, slot, 1, 2);
    }
    return 0;
}
