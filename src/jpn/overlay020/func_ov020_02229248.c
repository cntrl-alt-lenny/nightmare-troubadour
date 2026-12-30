#include "../game/ov020_chain.h"

int func_ov020_02229248(Ov020Effect *effect, Ov020Effect *previous) {
    const CardEffect *record = Ov020_FindEffectRecord(effect);

    if (record != 0 && record->resolve != 0) {
        return record->resolve(effect, previous);
    }
    return 0;
}
