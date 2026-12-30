#include "game/script_objects.h"

extern int func_020253c8(ScriptSprite *sprite);
extern int func_02024f4c(ScriptSprite *sprite);

int func_02025c00(ScriptSprite *sprite) {
    if (sprite->state.pc == 0) {
        return 0;
    }
    if (sprite->isStill) {
        func_020253c8(sprite);
    } else {
        func_02024f4c(sprite);
    }
    sprite->state.pc = 0;
    return 1;
}
