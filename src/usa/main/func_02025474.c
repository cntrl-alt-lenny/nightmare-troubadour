#include "../game/script_objects.h"

extern int func_02025130(ScriptSprite *sprite);
extern int func_02024be4(ScriptSprite *sprite);

int func_02025474(ScriptSprite *sprite) {
    if (sprite->active && sprite->visible) {
        if (sprite->isStill) {
            func_02025130(sprite);
        } else {
            func_02024be4(sprite);
        }
    }
    return 1;
}
