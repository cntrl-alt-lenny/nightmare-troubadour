#include "../game/ov020_chain.h"

int func_ov020_02229638(Ov020Effect *effect, Ov020Effect *context) {
    const CardEffect *record;
    Ov020Effect *saved;
    int player, slot;

    record = Ov020_FindEffectRecord(effect);
    if (record != 0) {
        saved = gOv020_Chain.effect;
        if (record->canActivate != 0) {
            int result;

            gOv020_Chain.effect = effect;
            result = record->canActivate(effect, context);
            gOv020_Chain.effect = saved;
            if (result == 0) {
                return 0;
            }
            if (result > 1) {
                return 1;
            }
        }
        gOv020_Chain.recheckingSlot = 0;
        if (record->fitsSlot != 0) {
            gOv020_Chain.effect = effect;
            for (player = 0; player < 2; player++) {
                for (slot = 0; slot <= 10; slot++) {
                    if (record->fitsSlot(effect, player, slot)) {
                        gOv020_Chain.effect = saved;
                        return 1;
                    }
                }
            }
            gOv020_Chain.effect = saved;
            return 0;
        }
    }
    return 1;
}
