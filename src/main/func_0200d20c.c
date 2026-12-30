#include "game/object3d.h"

extern void DC_FlushRange(const void *start, u32 size);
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
            palette = &object->model.palettes[object->adjustedPalette];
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
