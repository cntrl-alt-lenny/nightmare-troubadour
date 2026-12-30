#include "../game/ov020_chain_state.h"

typedef int (*Ov020SlotTest)(Ov020Effect *effect, int player, int slot);

int Ov020_CountSlotsWhere(Ov020Effect *effect, Ov020SlotTest test) {
    int count = 0;
    int player;
    int slot;

    gOv020_Chain.recheckingSlot = 0;
    for (player = 0; player < 2; player++) {
        for (slot = 0; slot <= 10; slot++) {
            if (test(effect, player, slot) != 0) {
                count++;
            }
        }
    }
    return count;
}
