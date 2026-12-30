#include "../game/ov020_effect.h"

extern int func_ov020_022520b0(Ov020Effect *effect, Ov020Effect *unusedPrevious);

int func_ov020_0225207c(Ov020Effect *effect, Ov020Effect *context) {
    if (effect->category != 0) {
        return 1;
    }
    return func_ov020_022520b0(effect, context);
}
