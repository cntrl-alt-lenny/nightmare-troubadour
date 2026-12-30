#include "../game/ov000_shared.h"

typedef unsigned short u16;
typedef unsigned int u32;

typedef struct GraphicsFile GraphicsFile;

#define FX(n) ((n) << 12)
#define COMPONENT(n) (((n) * 31 / 255 >> 12) & 31)
#define JOIN_COLOUR(r, g, b) \
    (COMPONENT(r) | ((u16)(COMPONENT(b) << 10) | (COMPONENT(g) << 5)))

extern void *GraphicsFile_FindBlock(GraphicsFile *file, u32 tag);
extern void func_ov000_021c009c(int r, int g, int b, int *h, int *s, int *v);
extern void func_ov000_021bfe98(int *red, int *green, int *blue, int h, int s, int v);

static inline void SplitColour(u16 colour, int *r, int *g, int *b) {
    *r = colour & 31;
    *g = (colour >> 5) & 31;
    *b = (colour >> 10) & 31;
}

static inline int ExpandColour(int value) {
    return (value << 12) * 255 / 31;
}

void func_ov000_021bd674(void) {
    Ov000_0225cf3c *background = &data_ov000_02273f9c;
    u16 *src, *dest;
    int r, g, b, h, s, v;
    int i, hue;

    if (!data_ov000_02273f9c.unk4) {
        return;
    }
    src = background->unk8;
    dest = (u16 *)((char *)GraphicsFile_FindBlock(background->unk4, 0x50414c54) + 12);
    hue = background->unk10;
    for (i = 0; i < 256; i++) {
        SplitColour(*src, &r, &g, &b);
        func_ov000_021c009c(ExpandColour(r), ExpandColour(g), ExpandColour(b), &h, &s, &v);
        h += hue;
        if (h > FX(360)) {
            h -= FX(360);
        }
        func_ov000_021bfe98(&r, &g, &b, h, s, v);
        *dest = JOIN_COLOUR(r, g, b);
        src++;
        dest++;
    }
    background->unk1c_21 = 1;
    hue += FX(5);
    if (hue > FX(360)) {
        hue -= FX(360);
    }
    background->unk10 = hue;
}
