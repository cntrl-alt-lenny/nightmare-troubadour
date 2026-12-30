#include "game/ov020_card_tables.h"
#include "game/ov020_effect.h"

typedef int CardFunctionView();

extern const CardEffect *Ov020_FindEffectRecord(Ov020Effect *effect);

int func_ov020_0222b6bc(Ov020Effect *effect, Ov020Effect *previous) {
    const CardEffect *record = Ov020_FindEffectRecord(effect);

    if (record != 0 && record->choose != 0) {
        return record->choose(effect, previous);
    }
    return 1;
}
