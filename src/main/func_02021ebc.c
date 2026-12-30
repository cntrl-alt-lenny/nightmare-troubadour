#include "game/script_objects.h"

extern int func_0200a928(Object3d *object, int mode, unsigned int val, int flag);
extern int func_0200a4f0(Object3d *object, unsigned int mode, int val, int flag);
extern int func_0200a750(Object3d *object, u32 mode, u32 val, int flag);
extern int func_0200a2a8(Object3d *object, unsigned int unk1, int unk2, int unk3);

int func_02021ebc(ScriptModel *model, int mode, u32 flag, u32 val) {
    ScriptModelResources *resources = &model->resources;
    Object3d *object = resources->object;
    int masked = flag & 1;

    switch (mode) {
    case 0:
        if (resources->animationFiles[3] != 0) {
            func_0200a928(object, 6, val, masked);
            func_0200a928(object, 1, val, masked);
        }
        if (resources->animationFiles[4] != 0) {
            func_0200a4f0(object, 6, val, masked);
            func_0200a4f0(object, 1, val, masked);
        }
        if (resources->animationFiles[5] != 0) {
            func_0200a750(object, 6, val, masked);
            func_0200a750(object, 1, val, masked);
        }
        if (resources->animationFiles[6] != 0) {
            func_0200a2a8(object, 6, val, masked);
            func_0200a2a8(object, 1, val, masked);
        }
        break;
    case 1:
    case 2:
        if (resources->animationFiles[3] != 0) {
            func_0200a928(object, 5, val, masked);
        }
        if (resources->animationFiles[4] != 0) {
            func_0200a4f0(object, 5, val, masked);
        }
        if (resources->animationFiles[5] != 0) {
            func_0200a750(object, 5, val, masked);
        }
        if (resources->animationFiles[6] != 0) {
            func_0200a2a8(object, 5, val, masked);
        }
        break;
    }
    return 1;
}
