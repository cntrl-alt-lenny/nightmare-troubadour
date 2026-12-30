#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern void Ov020_QueueSetSlotCounter(int player, int slot, int value);

int Ov020_ResolveCopycat(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int location;

    if (effect->copy != Ov020_GetSlot(effect->player, effect->slot)->card.player
            + Ov020_GetSlot(effect->player, effect->slot)->card.index * 2) {
        return 0;
    }
    if (Ov020_GetSlot(effect->player, effect->slot)->faceUp == 0) {
        return 0;
    }
    if (Ov020_IsTargetStillThere(effect, 0, &location) != 0) {
        int player = location & 0xff;
        int slot = ((u16)location >> 8) & 0xff;

        if (Ov020_GetSlot(player, slot)->card.id != 0
                && Ov020_GetSlot(player, slot)->faceUp != 0) {
            Ov020_QueueSetSlotCounter(effect->player, effect->slot,
                    Ov020_GetSlot(player, slot)->card.id);
        }
    }
    return 0;
}
