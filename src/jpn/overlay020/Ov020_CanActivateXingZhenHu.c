#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

int Ov020_CanActivateXingZhenHu(Ov020Effect *effect, Ov020Effect *unusedContext) {
    int count = 0;
    int player;
    int slot;

    for (player = 0; player < 2; player++) {
        for (slot = 0; slot <= 10; slot++) {
            if (Ov020_EffectFitsSlot(effect, player, slot) != 0) {
                if (effect->copy != Ov020_GetSlot(player, slot)->card.player +
                        (Ov020_GetSlot(player, slot)->card.index << 1)) {
                    count++;
                }
            }
        }
    }
    return count >= 2;
}
