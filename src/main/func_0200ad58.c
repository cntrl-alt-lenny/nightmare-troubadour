#include "game/memory_clear.h"

typedef unsigned int u32;
typedef struct Object3d Object3d;
typedef Object3d Object;

typedef struct TextureOverride {
    char pad0[0x20];
    int index;
} TextureOverride;

typedef struct PaletteOverride {
    char pad0[0xc];
    int index;
} PaletteOverride;

struct Object3d {
    char pad0[0x14];
    void *textures;
    void *palettes;
    char pad1c[0x28];
    int scaleX;
    int scaleY;
    char pad4c[0x10];
    void (*draw)(Object3d *, int);
    int (*free)(Object *);
    Object *freeArgument;
    u32 used : 1;
    u32 unk68_1 : 1;
    u32 ready : 1;
    u32 unk68_3 : 16;
    u32 removalFrames : 5;
    u32 unk68_24 : 8;
    char pad6c[8];
    int unk74;
    int unk78;
    int unk7c;
    char pad80[0xa14];
    void *textureTracks;
    int textureTracksOn;
    char pada9c[0x110];
    TextureOverride textureOverrides[8];
    PaletteOverride paletteOverrides[8];
    char padd4c[0x18];
    Object3d *parent;
};

extern int func_0200f1b8(Object *object);
extern void func_0200bde8(Object3d *object, int nodeIndex);
extern int func_0200ec58(Object *object);

Object3d *func_0200ad58(Object3d *object) {
    int i;

    if (object->textures && !func_0200f1b8(object)) {
        MI_CpuClear32(object, sizeof(*object));
        return 0;
    }
    object->used = 1;
    object->ready = 1;
    object->scaleX = 0x1000;
    object->scaleY = 0x1000;
    object->draw = func_0200bde8;
    object->free = func_0200ec58;
    object->freeArgument = object;
    for (i = 0; i < 8; i++) {
        object->textureOverrides[i].index = -1;
    }
    for (i = 0; i < 8; i++) {
        object->paletteOverrides[i].index = -1;
    }
    object->unk74 = -1;
    object->unk78 = -1;
    object->unk7c = 0;
    return object;
}
