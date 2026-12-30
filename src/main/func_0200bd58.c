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

extern int func_0200f0d4(Object3d *object);
extern int TextureVram_CancelObjectUploads(void *key);

void func_0200bd58(Object3d *object) {
    object->removalFrames++;
    if (object->removalFrames <= 2) {
        return;
    }
    func_0200f0d4(object);
    TextureVram_CancelObjectUploads(object);
    if (object->free) {
        object->free(object->freeArgument);
    }
    MI_CpuClear32(object, sizeof(*object));
}
