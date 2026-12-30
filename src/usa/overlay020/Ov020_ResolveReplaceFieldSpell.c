#include "../game/ov020_effect.h"
#include "../game/ov020_effect_steps.h"
#include "../game/ov020_player.h"

extern int Ov020_DestroySlotBySourceId(int player, int slot, int opposing, int sourceCardId);
extern void func_ov020_021d1994(int cardId);

int Ov020_ResolveReplaceFieldSpell(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    u32 opposingFieldId = Ov020_GetSlot(1 - effect->player, 10)->card.id;
    int side;
    int slot;

    if (effect->copy != Ov020_GetSlot(effect->player, effect->slot)->card.player +
                              Ov020_GetSlot(effect->player, effect->slot)->card.index * 2) {
        return 0;
    }
    if (opposingFieldId != 0 && Ov020_GetSlot(1 - effect->player, 10)->faceUp != 0) {
        Ov020_DestroySlotBySourceId(1 - effect->player, 10, 1, 0);
    }
    for (side = 0; side < 2; side++) {
        for (slot = 0; slot <= 4; slot++) {
            if (Ov020_GetSlot(side, slot)->card.id != 0 &&
                    Ov020_GetSlot(side, slot)->faceUp != 0) {
                Ov020_QueueAddSlotEffect(side, slot, (u8)effect->player | ((u8)effect->slot << 8), 9, 0);
            }
        }
    }
    if (effect->id != opposingFieldId) {
        func_ov020_021d1994(effect->id);
    }
    return 0;
}
