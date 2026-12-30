#include "../game/ov020_card_word.h"
#include "../game/ov020_effects.h"

extern void Ov020_ClearDuelBytes(void *dst, int size);

void func_ov020_021c2f38(Ov020Slot *slot) {
    Ov020_ClearSlotEffectChain(slot);
    Ov020_ClearDuelBytes(slot, sizeof(Ov020Slot));
}
