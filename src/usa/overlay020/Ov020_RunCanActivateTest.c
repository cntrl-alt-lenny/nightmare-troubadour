#include "../game/ov020_chain.h"

int Ov020_RunCanActivateTest(Ov020Effect *effect, Ov020Effect *context) {
    const CardEffect *record = Ov020_FindEffectRecord(effect);

    if (record != 0 && record->canActivate != 0) {
        return record->canActivate(effect, context);
    }
    return 1;
}
