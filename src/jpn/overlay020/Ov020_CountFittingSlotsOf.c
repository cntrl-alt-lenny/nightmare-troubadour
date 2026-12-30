#include "../game/ov020_chain.h"

int Ov020_CountFittingSlotsOf(Ov020Effect *effect, int player) {
    int count = 0;
    const CardEffect *record;
    int slot;

    record = Ov020_FindEffectRecord(effect);
    gOv020_Chain.recheckingSlot = 0;
    slot = 0;
    if (record != 0 && record->fitsSlot != 0) {
        for (; slot <= 10; slot++) {
            if (record->fitsSlot(effect, player, slot) != 0) {
                count++;
            }
        }
    }
    return count;
}
