#include "game/ov020_card_tables.h"
#include "game/ov020_effect.h"

extern const CardEffect *Ov020_FindEffectRecord(Ov020Effect *effect);

int func_ov020_0222b630(Ov020Effect *effect, Ov020Effect *previous) {
    const CardEffect *record = Ov020_FindEffectRecord(effect);

    if (record != 0 && record->resolve != 0) {
        return record->resolve(effect, previous);
    }
    return 0;
}
