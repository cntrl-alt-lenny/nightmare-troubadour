#include "game/script_objects.h"

extern int func_020252d8(ScriptSprite *sprite);
extern int func_02024d8c(ScriptSprite *sprite);

int func_0202561c(ScriptSprite *sprite) {
    if (sprite->active && sprite->visible) {
        if (sprite->isStill) {
            func_020252d8(sprite);
        } else {
            func_02024d8c(sprite);
        }
    }
    return 1;
}
