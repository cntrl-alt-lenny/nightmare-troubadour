#include "../game/script_objects.h"

int func_02024a7c(ScriptSprite *sprite, int index, int on) {
    ScriptCellSet *set = &sprite->animated.set;

    if (index < 0) {
        set->mask = on ? ~0u : 0;
    } else if (on) {
        set->mask |= 1 << index;
    } else {
        set->mask &= ~(1 << index);
    }
    return 1;
}
