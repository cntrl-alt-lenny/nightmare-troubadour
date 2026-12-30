typedef unsigned int u32;

typedef struct ModelPalette {
    void *colours;
    u32 size;
    u32 address;
} ModelPalette;

typedef struct Object3d {
    char pad0[0x18];
    ModelPalette *palettes;
    char pad1c[0x4c];
    u32 used : 1;
    u32 uploading : 1;
    u32 ready : 1;
    u32 unk68_3 : 29;
    char pad6c[0x14];
    u32 unk80_0 : 26;
    u32 paletteMovePending : 1;
    u32 paletteAdjusted : 1;
    u32 unk80_28 : 4;
    char pad84[0xcdc];
    int adjustedPalette;
    struct Object3d *parent;
} Object3d;

extern Object3d data_02117d28[0x80];

extern void DC_FlushRange(void *start, u32 size);
extern void GX_BeginLoadTexPltt(void);
extern void GX_LoadTexPltt(const void *source, unsigned int offset, unsigned int size);
extern void GX_EndLoadTexPltt(void);

int func_0200d20c(void) {
    Object3d *object = data_02117d28;
    int i;
    ModelPalette *palette;

    for (i = 0; i < 0x80; i++, object++) {
        if (object->parent == 0 && !object->uploading && object->used && object->ready &&
            object->paletteAdjusted) {
            palette = &object->palettes[object->adjustedPalette];
            DC_FlushRange(palette->colours, palette->size);
            GX_BeginLoadTexPltt();
            GX_LoadTexPltt(palette->colours, palette->address, palette->size);
            GX_EndLoadTexPltt();
            object->paletteAdjusted = 0;
            return 1;
        }
    }
    return 0;
}
