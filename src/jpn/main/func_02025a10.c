#include "../game/script_objects.h"

extern int func_020251d8(ScriptSprite *sprite);
extern int func_02024d5c(ScriptSprite *sprite);

int func_02025a10(ScriptSprite *sprite) {
    if (sprite->state.pc == 0) {
        return 0;
    }
    if (sprite->isStill) {
        func_020251d8(sprite);
    } else {
        func_02024d5c(sprite);
    }
    sprite->state.pc = 0;
    return 1;
}
