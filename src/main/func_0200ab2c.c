#include "game/memory_clear.h"
#include "game/ov000_object.h"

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

typedef struct HeapInfo {
    char pad0[0x2c];
    void *unk2c;
} HeapInfo;

extern HeapInfo data_02096f64;

extern Object3d *func_0200ae48(void);
extern void Copy32(const void *src, void *dst, u32 size);
extern Object3d *func_0200ad58(Object3d *object);
extern void func_02007320(Ov000TextureNode *p);
extern void NNS_FndFreeToExpHeap(char *o, void *p);

Object3d *func_0200ab2c(void *model, Object3d *parent) {
    Object3d *object = func_0200ae48();

    if (!object) {
        return 0;
    }
    if (!model) {
        return 0;
    }
    MI_CpuClear32(object, sizeof(*object));
    Copy32(model, object, 0x30);
    if (object->textures) {
        void *block = object->textures;
        func_02007320(block);
        NNS_FndFreeToExpHeap(data_02096f64.unk2c, block);
        object->textures = 0;
    }
    if (object->palettes) {
        void *block = object->palettes;
        func_02007320(block);
        NNS_FndFreeToExpHeap(data_02096f64.unk2c, block);
        object->palettes = 0;
    }
    object->parent = parent;
    return func_0200ad58(object);
}
