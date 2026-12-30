#include <nitro/mi.h>
#include "../game/script_objects.h"
#include "../game/script_state.h"

typedef unsigned char u8;

extern int Script_UpdateCameraPlanes(ScriptCamera *camera);
extern int Script_SetCameraLayerPriority(ScriptCamera *camera);
extern int Script_SetClearColour(ScriptCamera *camera);

int func_0202093c(ScriptCamera *camera) {
    ScriptObjectState saved;
    int i;
    u8 *motionFlags;
    saved = camera->state;

    MI_CpuClear32(camera, sizeof(*camera));
    camera->state = saved;
    camera->active = 1;
    camera->visible = 1;
    Script_UpdateCameraPlanes(camera);
    Script_SetCameraLayerPriority(camera);
    Script_SetClearColour(camera);
    motionFlags = &camera->motions[0].flags;
    for (i = 0; i < 3; i++, motionFlags += sizeof(ScriptMotion)) {
        camera->motions[i].slot = -1;
        *motionFlags &= ~1;
    }
    return 1;
}
