#include "../game/graphics_file.h"
#include "../game/background_load.h"
#include <nitro/os_cache.h>
#include <nnsys/fnd_heap.h>
#include "../game/main_shared.h"

extern void func_020484c8(const void *start, unsigned int size);

typedef short s16;

extern void func_02007458(void *block, int group);
extern void GraphicsLoad_CopyMap(const void *src, int layer, void *target, u32 size);
extern void func_02007214(void *block);

static inline void *AllocBlock(int size, int align, int group) {
    void *block = NNS_FndAllocFromExpHeapEx(data_02095644.unk2c, size, align);

    if (block != 0) {
        func_02007458(block, group);
    }
    return block;
}

static inline void FreeBlock(void *block) {
    func_02007214(block);
    NNS_FndFreeToExpHeap(data_02095644.unk2c, block);
}

void func_0201af58(GraphicsLoadRequest *load, BackgroundBlock *block) {
    u16 *src = block->map;
    u16 *scratch = AllocBlock(0x2000, 4, 0);
    int paletteShift;
    int firstTile;
    int i;

    if (block->mapSize != 0) {
        paletteShift = load->largePalette ? 9 : 5;
        func_020484c8(src, block->mapSize);
        firstTile = load->tileOffset / (u32)((load->largePalette + 1) << 5);
        if (block->entrySize == 4) {
            u32 *wide = (u32 *)src;

            for (i = 0; i < load->mapWidth * load->mapHeight; i++) {
                scratch[i] = (((firstTile + wide[i]) & 0x3ff) | (u16)(wide[i] >> 16)) +
                    ((u32)(load->paletteOffset >> paletteShift) << 12);
            }
            src = scratch;
        } else if (firstTile | load->paletteOffset) {
            for (i = 0; i < load->mapWidth * load->mapHeight; i++) {
                scratch[i] = firstTile + src[i] + ((u32)(load->paletteOffset >> paletteShift) << 12);
            }
            src = scratch;
        }
        if (!load->useArea) {
            load->right = load->mapWidth;
            load->bottom = load->mapHeight;
        }
        if (load->mapWidth == 32 && !load->useArea) {
            GraphicsLoad_CopyMap(src, load->layer, load->tileMap, load->mapHeight * (load->mapWidth * 2));
        } else {
            for (i = 0; i < load->bottom - load->top; i++) {
                GraphicsLoad_CopyMap(&src[block->width * (i + load->top) + load->left], load->layer,
                    &load->tileMap[load->x + (i + load->y) * 32], (load->right - load->left) * 2);
            }
        }
    }
    FreeBlock(scratch);
}
