#include "game/memory_clear.h"

typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    const void *commands;
    int timer;
    char pad8[0x60];
} ScriptObjectState;

typedef struct {
    char pad0[0xc];
    short slot;
    char padE;
    u8 flags;
} ScriptMotion;

typedef struct ScriptCamera {
    ScriptObjectState state;
    char pad68[0x30];
    ScriptMotion motions[3];
    char padC8[6];
    u16 active : 1;
    u16 visible : 1;
} ScriptCamera;

extern int Script_UpdateCameraPlanes(ScriptCamera *camera);
extern int Script_SetCameraLayerPriority(ScriptCamera *camera);
extern int Script_SetClearColour(ScriptCamera *camera);

int func_02020b2c(ScriptCamera *camera) {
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
