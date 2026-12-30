#include "../game/script_objects.h"
typedef unsigned char u8;
typedef unsigned short u16;

extern int Script_FreeMotionSlot(int slot);

int func_02022b64(ScriptModel *model) {
    int i;
    u8 *motionFlags = &model->motions[0].flags;

    for (i = 0; i < 6; i++, motionFlags += sizeof(ScriptMotion)) {
        if (model->motions[i].slot >= 0) {
            Script_FreeMotionSlot(model->motions[i].slot);
            model->motions[i].slot = -1;
            *motionFlags &= ~1;
        }
    }
    model->active = 0;
    return 1;
}
