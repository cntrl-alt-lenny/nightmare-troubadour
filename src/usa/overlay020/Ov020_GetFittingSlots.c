#include "../game/ov020_chain.h"

extern int func_ov020_022298a0(Ov020Effect *effect, Ov020SlotTest test);

int Ov020_GetFittingSlots(Ov020Effect *effect) {
    const CardEffect *record = Ov020_FindEffectRecord(effect);
    int result;

    if (record != 0 && record->fitsSlot != 0) {
        gOv020_Chain.recheckingSlot = 1;
        result = func_ov020_022298a0(effect, record->fitsSlot);
        gOv020_Chain.recheckingSlot = 0;
        return result;
    }
    return -1;
}
