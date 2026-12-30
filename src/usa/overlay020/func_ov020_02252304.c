#include "../game/ov020_effect.h"

extern int func_ov020_02252338(Ov020Effect *effect, Ov020Effect *unusedPrevious);

int func_ov020_02252304(Ov020Effect *effect, Ov020Effect *context) {
    if (effect->category != 0) {
        return 1;
    }
    return func_ov020_02252338(effect, context);
}
