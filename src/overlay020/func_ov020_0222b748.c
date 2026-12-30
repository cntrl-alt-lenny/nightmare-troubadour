#include "game/ov020_card_tables.h"
#include "game/ov020_effect.h"

typedef int CardFunctionView(Ov020Effect *effect, Ov020Effect *previous);

extern const CardEffect *Ov020_FindEffectRecord(Ov020Effect *effect);

int func_ov020_0222b748(Ov020Effect *effect, Ov020Effect *previous) {
    const CardEffect *record = Ov020_FindEffectRecord(effect);

    if (record != 0 && record->start != 0) {
        return record->start(effect, previous);
    }
    return 1;
}
