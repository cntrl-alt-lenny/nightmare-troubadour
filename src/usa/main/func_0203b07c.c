#include "../game/model_resources.h"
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

extern G3dPatternKey *func_02038ff0(G3dPatternResource *res, u32 index, u32 frame);
extern G3dResName *func_02039080(G3dPatternResource *res, int index);
extern G3dResName *func_02039070(G3dPatternResource *res, u32 index);
extern void func_0203b15c(TextureResource *texture, const G3dResName *name, MaterialResult *result);
extern void func_0203b104(TextureResource *texture, const G3dResName *name, MaterialResult *result);

void func_0203b07c(MaterialResult *result, AnmObject *object, u32 index) {
    G3dPatternResource *resource = object->resource;
    G3dPatternKey *key = func_02038ff0(resource, (u16)index, (u16)(object->frame >> 12));

    func_0203b15c(object->texture, func_02039080(resource, key->textureIndex), result);
    if (key->paletteIndex != 0xff) {
        func_0203b104(object->texture, func_02039070(resource, key->paletteIndex), result);
    }
}
