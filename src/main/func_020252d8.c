#include "game/script_objects.h"

typedef struct {
    int value;
    int unk4;
} SpriteDimension;

extern const SpriteDimension data_02069a04[];
extern const SpriteDimension data_02069a08[];
extern Sprite *func_020060f0(int engine, int order);
extern void MIi_CpuCopy16(const void *src, void *dst, int size);

static inline void pack(Sprite *s, int x, int y, int priority, u32 size, int mode, u32 tile, u32 palette) {
    s->attr01 = (((size & 12) << 12) | ((size & 3) << 30)) |
        ((y & 255) | (mode << 13)) | ((u32)(x & 511) << 16);
    s->attr2 = tile | (priority << 10) | (palette << 12);
}

int func_020252d8(ScriptSprite *sprite) {
    Sprite s;
    ScriptSpriteData *data = &sprite->still.data;
    u32 size = data->size;
    u32 palette;
    Sprite *dst;

    palette = data->colourMode == 1 ? data->paletteOffset >> 9 : data->paletteOffset >> 5;
    pack(&s, (sprite->pos.x >> 4) - (data_02069a04[size].value >> 1),
        (sprite->pos.y >> 4) - (data_02069a08[size].value >> 1),
        sprite->priority, size, data->colourMode, data->pictureOffset >> 7, palette);
    if (sprite->screen == 0) {
        dst = func_020060f0(1, sprite->order);
    } else {
        dst = func_020060f0(2, sprite->order);
    }
    MIi_CpuCopy16(&s, dst, 6);
    return 1;
}
