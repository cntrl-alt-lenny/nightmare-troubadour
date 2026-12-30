#include <nnsys/fnd_heap.h>
#include "game/main_shared.h"
#include "game/ov000_object.h"

typedef struct GraphicsFile GraphicsFile;
typedef struct PaletteBlock PaletteBlock;

typedef struct {
    char pad0[0xc];
    u16 unkc, unke;
    int unk10;
    u8 unk14[];
} ImageBlock;

typedef struct {
    char pad0[0xc];
    u16 unkc;
    char pade[6];
    int unk14;
    char pad18[4];
    u16 unk1c;
    char pad1e[6];
    int unk24;
    int unk28;
    char pad2c[4];
    u16 unk30;
    char pad32[6];
    int unk38;
    char pad3c[0x4c];
} Texture;

extern void func_02007564(void *block, int group);
extern int func_ov000_021b9b1c(GraphicsFile *file, Texture *texture, ImageBlock **image, PaletteBlock **palette);
extern void func_02007320(Ov000TextureNode *p);

#define RED(c) ((c) & 0xff)
#define GREEN(c) (((c) >> 8) & 0xff)
#define BLUE(c) (((c) >> 16) & 0xff)

#define EXPAND5(v) (((v) << 3) + ((v) >> 2))

static inline u16 Blend(int c0, int c1, int w0, int w1, int shift)
{
    int r = (RED(c0) * w0 + RED(c1) * w1) >> shift;
    int g = (GREEN(c0) * w0 + GREEN(c1) * w1) >> shift;
    int b = (BLUE(c0) * w0 + BLUE(c1) * w1) >> shift;

    return (u16)((b >> 3) << 10) | ((g >> 3) << 5) | (r >> 3);
}

int func_ov000_021ba878(GraphicsFile *file, u16 *dest)
{
    Texture *texture;
    int blocksX;
    int blocksY;
    int width;
    u32 *texels;
    u16 *indices;
    int blockY;
    int blockX;
    u32 texel;
    int opaque;
    int y;
    u16 *colors;
    int blend;
    int x;
    int i;
    ImageBlock *image;
    PaletteBlock *palette;
    int color[4];

    texture = NNS_FndAllocFromExpHeapEx(data_02096f64.unk2c, sizeof(Texture), 4);
    if (texture != 0)
        func_02007564(texture, 0);
    func_ov000_021b9b1c(file, texture, &image, &palette);

    width = image->unkc;
    blocksX = width >> 2;
    blocksY = image->unke >> 2;
    if (texture->unk1c != 0) {
        texels = (u32 *)((char *)texture + texture->unk24);
        indices = (u16 *)((char *)texture + texture->unk28);
        colors = (u16 *)((char *)texture + texture->unk38);
    } else {
        texels = (u32 *)((char *)texture + texture->unk14);
        colors = (u16 *)((char *)texture + texture->unk38);
    }

    for (blockY = 0; blockY < blocksY; blockY++) {
        for (blockX = 0; blockX < blocksX; blockX++) {
            u16 index;
            int base;

            texel = texels[blockX + blockY * blocksX];
            index = indices[blockX + blockY * blocksX];
            base = index & 0x3fff;
            opaque = index & 0x8000;
            blend = index & 0x4000;

            for (i = 0; i < 4; i++) {
                int c = colors[base * 2 + i];
                color[i] = EXPAND5(c & 31) |
                           (EXPAND5((c >> 5) & 31) << 8) |
                           (EXPAND5((c >> 10) & 31) << 16);
            }

            for (y = 0; y < 4; y++) {
                for (x = 0; x < 4; x++) {
                    int n = (texel >> ((x + y * 4) * 2)) & 3;
                    u16 out = colors[n + base * 2];
                    u16 alpha = 0x8000;

                    if (opaque) {
                        if (blend) {
                            switch (n) {
                            case 2:
                                out = Blend(color[0], color[1], 5, 3, 3);
                                break;
                            case 3:
                                out = Blend(color[0], color[1], 3, 5, 3);
                                break;
                            }
                        }
                    } else {
                        if (blend) {
                            switch (n) {
                            case 3:
                                alpha = out = 0;
                                break;
                            case 2:
                                out = Blend(color[0], color[1], 1, 1, 1);
                                break;
                            }
                        } else {
                            if (n == 3)
                                alpha = out = 0;
                        }
                    }
                    dest[(blockX << 2) + x + ((blockY << 2) + y) * width] = out | alpha;
                }
            }
        }
    }
    func_02007320((Ov000TextureNode *)texture);
    NNS_FndFreeToExpHeap(data_02096f64.unk2c, texture);
    return 1;
}
