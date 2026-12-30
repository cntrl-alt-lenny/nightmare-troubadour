#include <nnsys/fnd_heap.h>
#include "../game/main_shared.h"
#include "../game/ov000_object.h"

#include "../game/library_objects.h"
#include "../game/graphics_file.h"

extern void func_02007458(void *block, int group);
extern int func_ov000_021b7970(GraphicsFile *file, G3dTex *texture, ImageBlock **image, PaletteBlock **palette);
extern void func_02007214(void *block);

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

int func_ov000_021b86cc(GraphicsFile *file, u16 *dest)
{
    G3dTex *texture;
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

    texture = NNS_FndAllocFromExpHeapEx(data_02095644.unk2c, 0x88, 4);
    if (texture != 0)
        func_02007458(texture, 0);
    func_ov000_021b7970(file, texture, &image, &palette);

    width = image->pixelWidth;
    blocksX = width >> 2;
    blocksY = image->pixelHeight >> 2;
    if (texture->tex4x4Size != 0) {
        texels = (u32 *)((char *)texture + texture->tex4x4DataOffset);
        indices = (u16 *)((char *)texture + texture->tex4x4IndexOffset);
        colors = (u16 *)((char *)texture + texture->plttDataOffset);
    } else {
        texels = (u32 *)((char *)texture + texture->texDataOffset);
        colors = (u16 *)((char *)texture + texture->plttDataOffset);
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
    func_02007214((Ov000TextureNode *)texture);
    NNS_FndFreeToExpHeap(data_02095644.unk2c, texture);
    return 1;
}
