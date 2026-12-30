#include "game/model_resources.h"
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct TextureResource TextureResource;
typedef struct MaterialResult MaterialResult;

typedef struct {
    int frame;
    char pad4[4];
    G3dPatternResource *resource;
    char padc[8];
    TextureResource *texture;
} AnmObject;

extern G3dPatternKey *func_0203b13c(G3dPatternResource *res, u32 index, u32 frame);
extern G3dResName *func_0203b1cc(G3dPatternResource *res, int index);
extern G3dResName *func_0203b1bc(G3dPatternResource *res, u32 index);
extern void func_0203d278(TextureResource *texture, const G3dResName *name, MaterialResult *result);
extern void func_0203d220(TextureResource *texture, const G3dResName *name, MaterialResult *result);

void func_0203d198(MaterialResult *result, AnmObject *object, u32 index) {
    G3dPatternResource *resource = object->resource;
    G3dPatternKey *key = func_0203b13c(resource, (u16)index, (u16)(object->frame >> 12));

    func_0203d278(object->texture, func_0203b1cc(resource, key->textureIndex), result);
    if (key->paletteIndex != 0xff) {
        func_0203d220(object->texture, func_0203b1bc(resource, key->paletteIndex), result);
    }
}
