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

extern Object3d *func_0200ae48(void);
extern void Copy32(const void *src, void *dst, u32 size);
extern Object3d *func_0200ad58(Object3d *object);
extern int func_0200a2a8(Object3d *o, u32 mode, int val, int flag);

Object3d *func_0200ac08(void *model, void *tracks, int mode) {
    Object3d *object = func_0200ae48();

    if (!object) {
        return 0;
    }
    if (!model) {
        return 0;
    }
    MI_CpuClear32(object, sizeof(*object));
    Copy32(model, object, 0x30);
    if (mode == 1) {
        Object3d *active = func_0200ad58(object);

        if (active && tracks) {
            active->textureTracks = tracks;
            active->textureTracksOn = mode;
            func_0200a2a8(active, 0, 0, 0);
            func_0200a2a8(active, 1, 0, 0);
        }
        return active;
    }
    return 0;
}
