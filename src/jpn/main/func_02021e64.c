#include "../game/script_objects.h"
typedef unsigned short u16;
typedef unsigned int u32;

extern int func_0201f150(Matrix43 *dst);
extern u16 FX_Atan2Idx(int x, int y);
extern int func_02020124(void);
extern int func_0200d0ec(Object3d *object, int index, int amount);

int func_02021e64(ScriptModel *model) {
    ScriptModelResources *resources = &model->resources;
    int x = model->pos.x + model->shake.x;
    int z = model->pos.z + model->shake.z;
    int y = model->pos.y + model->shake.y;
    int alpha;
    int frame;
    int brightness;

    {
        Object3d *object = resources->object;

        object->x = x;
        object->y = y;
        object->z = z;
    }
    {
        u16 rx = (model->rot.x & 0xfff) << 4;
        u16 ry = (model->rot.y & 0xfff) << 4;
        u16 rz = (model->rot.z & 0xfff) << 4;
        Object3d *object;

        if (model->billboard) {
            Matrix43 matrix;

            func_0201f150(&matrix);
            rx -= FX_Atan2Idx(matrix.m[7], matrix.m[8]);
        }
        object = resources->object;
        object->rotationX = rx;
        object->rotationY = ry;
        object->rotationZ = rz;
    }
    resources->object->scaleX = model->scale.x;
    resources->object->scaleY = model->scale.y;
    alpha = model->alpha.x >> 4;
    if (!model->visible) {
        alpha = 0;
    }
    if (alpha != 31) {
        resources->object->alpha = alpha;
        resources->object->scaleAlpha = 1;
    } else {
        resources->object->scaleAlpha = 0;
    }
    frame = func_02020124();
    brightness = model->brightness.x >> 4;
    if (brightness != model->paletteBrightness) {
        func_0200d0ec(resources->object, 0, brightness);
        model->paletteBrightness = brightness;
    }
    model->drawnFrame = frame;
    if (model->whiteDiffuse) {
        resources->object->ownColours[0] = 0x7fff;
        resources->object->ownDiffuse = 1;
    } else {
        resources->object->ownDiffuse = 0;
    }
    resources->object->lightMask = model->lightMask;
    resources->object->view = model->unscaled ? 1 : 0;
    return 1;
}
