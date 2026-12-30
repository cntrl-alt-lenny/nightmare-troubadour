#include "../game/ov020_chain.h"

int Ov020_HasStartEffectHandler(Ov020Effect *effect) {
    const CardEffect *record = Ov020_FindEffectRecord(effect);

    return record != 0 && record->start != 0;
}
