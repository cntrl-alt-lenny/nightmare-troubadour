#include "../game/ov020_chain.h"

int Ov020_EffectStillFitsSlot(Ov020Effect *effect, int player, int slot) {
    const CardEffect *record = Ov020_FindEffectRecord(effect);
    int fits = 1;

    if (record != 0 && record->fitsSlot != 0) {
        gOv020_Chain.recheckingSlot = 1;
        fits = record->fitsSlot(effect, player, slot);
    }
    gOv020_Chain.recheckingSlot = 0;
    return fits;
}
