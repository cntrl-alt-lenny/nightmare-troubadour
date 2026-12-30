#include "../game/ov020_chain.h"

extern int func_ov020_02229618(Ov020Effect *effect, Ov020SlotTest test);

int Ov020_GetFittingSlotsInCurrentMode(Ov020Effect *effect) {
    const CardEffect *record = Ov020_FindEffectRecord(effect);

    if (record != 0 && record->fitsSlot != 0) {
        return func_ov020_02229618(effect, record->fitsSlot);
    }
    return -1;
}
