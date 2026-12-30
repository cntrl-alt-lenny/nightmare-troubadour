#include "game/ov020_shared.h"

extern int func_ov020_022544b4(Ov020_022544b4 *effect, Ov020_022544b4 *context);

int func_ov020_02254480(Ov020_022544b4 *effect, Ov020_022544b4 *context) {
    if (effect->category != 0) {
        return 1;
    }
    return func_ov020_022544b4(effect, context);
}
