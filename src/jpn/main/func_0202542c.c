#include "../game/script_objects.h"

extern int func_020250e8(ScriptSprite *sprite);
extern int func_02024b9c(ScriptSprite *sprite);

int func_0202542c(ScriptSprite *sprite) {
    if (sprite->active && sprite->visible) {
        if (sprite->isStill) {
            func_020250e8(sprite);
        } else {
            func_02024b9c(sprite);
        }
    }
    return 1;
}
