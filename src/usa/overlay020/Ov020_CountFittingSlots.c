#include "../game/ov020_chain.h"

int Ov020_CountFittingSlots(Ov020Effect *effect) {
    int count = 0;
    const CardEffect *record = Ov020_FindEffectRecord(effect);
    int player;
    int slot;

    gOv020_Chain.recheckingSlot = 0;
    if (record != 0 && record->fitsSlot != 0) {
        for (player = 0; player < 2; player++) {
            for (slot = 0; slot <= 10; slot++) {
                if (record->fitsSlot(effect, player, slot)) {
                    count++;
                }
            }
        }
    }
    return count;
}
