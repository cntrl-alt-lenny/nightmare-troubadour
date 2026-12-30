#include "../game/ov020_chain.h"

int Ov020_HasResolveEffectHandler(Ov020Effect *effect) {
    const CardEffect *record = Ov020_FindEffectRecord(effect);

    return record != 0 && record->resolve != 0;
}
