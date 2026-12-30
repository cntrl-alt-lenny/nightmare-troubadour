#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int func_ov020_021c4b94(int player, int slot);
extern int Ov020_TryChangePosition(Ov020Effect *effect, int player, int slot, int toggleFace, int minFlipKind);

int Ov020_ResolveDragonCaptureJar(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int player, slot;

    if (effect->effectNegated) {
        return 0;
    }
    if (effect->copy != Ov020_GetSlot(effect->player, effect->slot)->card.player +
            Ov020_GetSlot(effect->player, effect->slot)->card.index * 2) {
        return 0;
    }
    for (player = 0; player < 2; player++) {
        for (slot = 0; slot < 5; slot++) {
            if (Ov020_GetSlot(player, slot)->faceUp != 0 &&
                    Ov020_GetSlot(player, slot)->battlePosition == 0 &&
                    Ov020_GetSlot(player, slot)->card.id != 0 &&
                    func_ov020_021c4b94(player, slot) == 1) {
                Ov020_TryChangePosition(effect, player, slot, 0, 0);
            }
        }
    }
    return 0;
}
