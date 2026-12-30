#include "../game/object3d.h"

extern void func_020484c8(const void *start, u32 size);
extern void GX_BeginLoadTexPltt(void);
extern void GX_LoadTexPltt(const void *source, unsigned int offset, unsigned int size);
extern void GX_EndLoadTexPltt(void);

int func_0200d018(void) {
    Object3d *object = data_0211636c;
    int i;
    ModelPalette *palette;

    for (i = 0; i < 0x80; i++, object++) {
        if (object->parent == 0 && !object->uploading && object->used && object->ready &&
            object->paletteAdjusted) {
            palette = &object->model.palettes[object->adjustedPalette];
            func_020484c8(palette->colours, palette->size);
            GX_BeginLoadTexPltt();
            GX_LoadTexPltt(palette->colours, palette->address, palette->size);
            GX_EndLoadTexPltt();
            object->paletteAdjusted = 0;
            return 1;
        }
    }
    return 0;
}
