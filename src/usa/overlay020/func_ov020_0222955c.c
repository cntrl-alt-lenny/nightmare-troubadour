#include "../game/ov020_chain.h"

int func_ov020_0222955c(Ov020Effect *effect, Ov020Effect *previous) {
    const CardEffect *record = Ov020_FindEffectRecord(effect);

    if (record != 0 && record->choose != 0) {
        return record->choose(effect, previous);
    }
    return 1;
}
