#include "game/script_objects.h"

int func_020253c8(ScriptSprite *sprite) {
    u8 *flags = &sprite->motion.flags;

    if (sprite->motion.slot >= 0) {
        Script_FreeMotionSlot(sprite->motion.slot);
        sprite->motion.slot = -1;
        *flags &= ~1;
    }
    sprite->active = 0;
    return 1;
}
