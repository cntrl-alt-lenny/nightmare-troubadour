#include "game/script_objects.h"
typedef unsigned char u8;
typedef unsigned short u16;

extern int func_02023ef4(ScriptBackground *background);
extern int Script_FreeMotionSlot(int slot);

int func_020240d8(ScriptBackground *background) {
    u8 *motionFlags;

    background->visible = 0;
    func_02023ef4(background);
    motionFlags = &background->motion.flags;
    if (background->motion.slot >= 0) {
        Script_FreeMotionSlot(background->motion.slot);
        background->motion.slot = -1;
        *motionFlags &= ~1;
    }
    background->active = 0;
    return 1;
}
