#include "../game/ov020_duel.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_effect_steps.h"

extern void func_ov020_021d239c(int player, int area);

void Ov020_AddTarget(Ov020Effect *effect, int player, int slot) {
    /* The fields occupy bits 0 to 14. The game leaves bit 15 untouched. */
    Ov020PackedTarget target;
    int cardId;

    target.player = player;
    target.slot = slot;
    target.copy = Ov020_GetSlot(player, slot)->card.player +
                  Ov020_GetSlot(player, slot)->card.index * 2;
    target.state = data_ov020_0227f974[target.copy].count;
    func_ov020_021d239c(player, slot);
    Ov020_AppendEffectChoice(effect, target.raw);
    effect->targetCount++;
    if (Ov020_GetSlot(player, slot)->faceUp == 0) {
        return;
    }
    if (slot > 4) {
        return;
    }
    cardId = Ov020_GetSlot(player, slot)->card.id;
    if (cardId != 0x1596 && cardId != 0x1598) {
        return;
    }
    Ov020_QueueAddSlotEffect(player, slot, 0x1596, 2, effect->copy);
}
