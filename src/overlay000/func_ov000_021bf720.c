typedef unsigned short u16;
typedef unsigned int u32;

typedef struct GraphicsFile GraphicsFile;

typedef struct {
    void *unk0;
    GraphicsFile *backFile;
    u16 *backColours;
    int unkc;
    int phase;
    char pad14[8];
    u32 wipeTime : 8;
    u32 wipePattern : 4;
    u32 wipeUncovers : 1;
    u32 unk1c_13 : 8;
    u32 backColoursWaiting : 1;
    u32 unk1c_22 : 10;
} Background;

#define FX(n) ((n) << 12)
#define COMPONENT(n) (((n) * 31 / 255 >> 12) & 31)
#define JOIN_COLOUR(r, g, b) \
    (COMPONENT(r) | ((u16)(COMPONENT(b) << 10) | (COMPONENT(g) << 5)))

extern Background data_ov000_0225cf3c;

extern void *GraphicsFile_FindBlock(GraphicsFile *file, u32 tag);
extern void func_ov000_021c2130(int r, int g, int b, int *h, int *s, int *v);
extern void func_ov000_021c1f2c(int *red, int *green, int *blue, int h, int s, int v);

static inline void SplitColour(u16 colour, int *r, int *g, int *b) {
    *r = colour & 31;
    *g = (colour >> 5) & 31;
    *b = (colour >> 10) & 31;
}

static inline int ExpandColour(int value) {
    return (value << 12) * 255 / 31;
}

void func_ov000_021bf720(void) {
    Background *background = &data_ov000_0225cf3c;
    u16 *src, *dest;
    int r, g, b, h, s, v;
    int i, hue;

    if (!data_ov000_0225cf3c.backFile) {
        return;
    }
    src = background->backColours;
    dest = (u16 *)((char *)GraphicsFile_FindBlock(background->backFile, 0x50414c54) + 12);
    hue = background->phase;
    for (i = 0; i < 256; i++) {
        SplitColour(*src, &r, &g, &b);
        func_ov000_021c2130(ExpandColour(r), ExpandColour(g), ExpandColour(b), &h, &s, &v);
        h += hue;
        if (h > FX(360)) {
            h -= FX(360);
        }
        func_ov000_021c1f2c(&r, &g, &b, h, s, v);
        *dest = JOIN_COLOUR(r, g, b);
        src++;
        dest++;
    }
    background->backColoursWaiting = 1;
    hue += FX(5);
    if (hue > FX(360)) {
        hue -= FX(360);
    }
    background->phase = hue;
}
