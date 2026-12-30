#include "../game/ov020_field.h"
#include "../game/ov020_effects.h"

int Ov020_ClearSlotEffectChain(Ov020Slot *slot) {
    u16 index;
    u16 next;

    index = slot->chain;
    while (index != 0) {
        next = DUEL.nodes[index].next;
        Ov020_DeleteEffectNode(index);
        index = next;
    }
    return index;
}
