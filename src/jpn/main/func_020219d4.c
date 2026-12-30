#include "../game/script_objects.h"
extern Script *Script_GetCurrent(void);
extern void *Script_FindObject(Script *script, int type, int index);
extern int func_0200e900(void *block);
extern int func_0200e6d0(MatrixTracks *block);
extern void func_02006c64(void *arg0);

int func_020219d4(ScriptModel *model, int slot, u32 flags) {
    ScriptModelResources *resources = &model->resources;
    void *file;

    slot = (signed char)slot;
    if (resources->borrowed) {
        ScriptModel *source = Script_FindObject(Script_GetCurrent(), 3, resources->source);

        file = source->resources.animationFiles[slot];
    } else if (slot >= 0) {
        file = resources->animationFiles[slot];
    } else {
        file = resources->file;
    }
    if (file == 0) {
        return 1;
    }
    if ((flags & 1) && resources->object->nodeAnimation != 0) {
        func_0200e900(resources->object->nodeAnimation);
        resources->object->nodeAnimation = 0;
    }
    if ((flags & 4) && resources->object->matrixTracks != 0) {
        func_0200e6d0(resources->object->matrixTracks);
        resources->object->matrixTracks = 0;
    }
    if (!resources->borrowed && slot >= 0 && resources->animationFiles[slot] != 0) {
        func_02006c64(resources->animationFiles[slot]);
        resources->animationFiles[slot] = 0;
    }
    return 1;
}
