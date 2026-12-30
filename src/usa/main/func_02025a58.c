#include "../game/script_objects.h"

extern int func_02025220(ScriptSprite *sprite);
extern int func_02024da4(ScriptSprite *sprite);

int func_02025a58(ScriptSprite *sprite) {
    if (sprite->state.pc == 0) {
        return 0;
    }
    if (sprite->isStill) {
        func_02025220(sprite);
    } else {
        func_02024da4(sprite);
    }
    sprite->state.pc = 0;
    return 1;
}
