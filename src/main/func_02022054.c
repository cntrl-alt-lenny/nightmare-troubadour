typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Vec3 {
    int x, y, z;
} Vec3;

typedef struct Matrix43 {
    int m[12];
} Matrix43;

typedef struct Object3d {
    char pad0[0x30];
    int x, y, z;
    u16 rotationX, rotationY, rotationZ;
    int scaleX, scaleY, scaleZ;
    char pad50[0x18];
    u32 unk68_0 : 5;
    u32 scaleAlpha : 1;
    u32 unk68_6 : 5;
    u32 ownDiffuse : 1;
    u32 unk68_12 : 3;
    u32 lightMask : 4;
    u32 unk68_19 : 13;
    u16 ownColours[4];
    char pad74[0xc];
    u32 alpha : 5;
    u32 unk80_5 : 16;
    u32 view : 4;
    u32 unk80_25 : 7;
} Object3d;

typedef struct ModelResources {
    char pad0[0x20];
    Object3d *object;
    char pad24[4];
} ModelResources;

typedef struct ScriptModel {
    char pad0[0x90];
    ModelResources resources;
    Vec3 pos;
    Vec3 rot;
    Vec3 scale;
    int alpha;
    char padE0[8];
    Vec3 shake;
    int brightness;
    char padF8[0x68];
    int drawnFrame;
    short paletteBrightness;
    u16 unk166_0 : 1;
    u16 visible : 1;
    u16 unk166_2 : 1;
    u16 billboard : 1;
    u16 unscaled : 1;
    u16 whiteDiffuse : 1;
    u16 unk166_6 : 2;
    u16 lightMask : 4;
    u16 unk166_12 : 4;
} ScriptModel;

extern int func_0201f340(Matrix43 *dst);
extern u16 FX_Atan2Idx(int x, int y);
extern int func_02020314(void);
extern int func_0200d2e0(Object3d *object, int index, int amount);

int func_02022054(ScriptModel *model) {
    ModelResources *resources = &model->resources;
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

            func_0201f340(&matrix);
            rx -= FX_Atan2Idx(matrix.m[7], matrix.m[8]);
        }
        object = resources->object;
        object->rotationX = rx;
        object->rotationY = ry;
        object->rotationZ = rz;
    }
    resources->object->scaleX = model->scale.x;
    resources->object->scaleY = model->scale.y;
    alpha = model->alpha >> 4;
    if (!model->visible) {
        alpha = 0;
    }
    if (alpha != 31) {
        resources->object->alpha = alpha;
        resources->object->scaleAlpha = 1;
    } else {
        resources->object->scaleAlpha = 0;
    }
    frame = func_02020314();
    brightness = model->brightness >> 4;
    if (brightness != model->paletteBrightness) {
        func_0200d2e0(resources->object, 0, brightness);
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
