#include "game/ov020_effect.h"

extern int func_ov020_022544b4(Ov020Effect *effect, Ov020Effect *unusedPrevious);

int func_ov020_02254480(Ov020Effect *effect, Ov020Effect *context) {
    if (effect->category != 0) {
        return 1;
    }
    return func_ov020_022544b4(effect, context);
}
