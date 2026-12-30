#include "game/ov020_effect.h"
#include "game/ov020_player.h"

extern int Ov020_TryChangePosition(Ov020Effect *effect, int player, int slot, int toggleFace, int minFlipKind);
extern void Ov020_QueueSetSlotFlag(int player, int slot, int bit, int enabled);
extern void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);

int Ov020_ResolveCurseOfFiend(Ov020Effect *effect) {
    int player, side, slot;

    if (effect->effectNegated) {
        return 0;
    }
    for (side = 0; side < 2; side++) {
        player = side ? 1 - effect->player : effect->player;
        for (slot = 0; slot < 5; slot++) {
            if (Ov020_GetSlot(player, slot)->card.id != 0) {
                if (Ov020_TryChangePosition(effect, player, slot,
                        Ov020_GetSlot(player, slot)->battlePosition != 0 &&
                        Ov020_GetSlot(player, slot)->faceUp == 0 ? 1 : 0, 1) != 0) {
                    Ov020_QueueSetSlotFlag(player, slot, 0x14, 1);
                }
            }
        }
    }
    Ov020_QueueAddPlayerEffect(effect->player, effect->id, 1, 0);
    return 0;
}
