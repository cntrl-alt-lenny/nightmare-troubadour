typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct GraphicsFile GraphicsFile;

typedef struct {
    void *unk0;
    GraphicsFile *unk4;
    u16 *unk8;
    int unkc;
    int unk10;
    u8 pad14[8];
    u32 unk1c_0 : 21;
    u32 unk1c_21 : 1;
    u32 unk1c_22 : 10;
} Background;

extern Background data_ov000_0225cf3c;
extern const short gSinCosTable[];

extern void *GraphicsFile_FindBlock(GraphicsFile *file, u32 tag);
extern void func_ov000_021c2130(int red, int green, int blue, int *hue, int *saturation, int *value);
extern void func_ov000_021c1f2c(int *red, int *green, int *blue, int arg3, int arg4, int arg5);

static inline void SplitColour(u16 colour, int *r, int *g, int *b) {
    *r = colour & 31;
    *g = (colour >> 5) & 31;
    *b = (colour >> 10) & 31;
}

static inline int ExpandColour(int value) {
    return (value << 12) * 255 / 31;
}

#define COMPONENT(n) (((n) * 31 / 255 >> 12) & 31)
#define JOIN_COLOUR(r, g, b) \
    (COMPONENT(r) | ((u16)(COMPONENT(b) << 10) | (COMPONENT(g) << 5)))

void func_ov000_021bf924(int from, int to) {
    Background *background = &data_ov000_0225cf3c;
    u16 *src, *dest;
    int r, g, b, h, s, v;
    int i, phase, offset, middle, half, angle, sine;

    if (!background->unk4) {
        return;
    }
    src = background->unk8;
    dest = (u16 *)((char *)GraphicsFile_FindBlock(background->unk4, 0x50414c54) + 12);
    half = (to - from) >> 1;
    middle = (from + half) << 12;
    if (half < 0) {
        half = -half;
    }
    phase = background->unk10;
    angle = (phase >> 12) * 65535 / 255;
    sine = gSinCosTable[(angle >> 4) * 2];
    offset = middle + sine * half;
    for (i = 0; i < 256; i++) {
        SplitColour(*src, &r, &g, &b);
        func_ov000_021c2130(ExpandColour(r), ExpandColour(g), ExpandColour(b), &h, &s, &v);
        h += offset;
        if (h > 0x168000) {
            h -= 0x168000;
        }
        func_ov000_021c1f2c(&r, &g, &b, h, s, v);
        *dest = JOIN_COLOUR(r, g, b);
        src++;
        dest++;
    }
    background->unk1c_21 = 1;
    phase += 0x2000;
    if (phase > 0xff000) {
        phase -= 0xff000;
    }
    background->unk10 = phase;
}
