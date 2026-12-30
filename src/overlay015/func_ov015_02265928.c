#include <nitro/mi.h>
#include "game/background_load.h"
#include "game/ov000_story.h"
#include "game/ov015_shared.h"
#include "game/angle_tables.h"
#include "game/ov000_core.h"
#include "game/scene2d.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef int s32;
typedef struct GraphicsFile GraphicsFile;

struct Mtx22 {
    int m[4];
};

extern const ScreenRect data_ov015_02269c84;
extern int data_ov015_0226b984;

extern int func_ov015_022658f0(void);
extern int func_ov015_022658d0(void);
extern u16 *Layer_GetMap(int layer);
extern void *GraphicsFile_FindBlock(GraphicsFile *file, u32 tag);
extern void func_0201b154(GraphicsLoadRequest *load, BackgroundBlock *block);
extern void func_ov000_021b7e2c(int screen, int mode);
extern void Ov000_ShowPlanes(int screen, int planes);
extern void Ov000_HidePlanes(int screen, int planes);
extern void func_ov000_021b7e5c(int screen, int window, ScreenRect rect, int inside, int outside);
extern void Ov000_UpdateScreens(void);
extern void SpriteList_MakeMatrix(int scaleX, int scaleY, int angle, int *matrix);
extern void G2x_SetBGyAffine_(volatile unsigned int *reg, const struct Mtx22 *mtx, s32 centerX, s32 centerY,
                              s32 scrollX, s32 scrollY);
extern void func_ov000_021b7df8(int screen, int mask);
extern void func_ov000_021b7c9c(int screen, int first, int second);
extern void func_ov015_02265fd0(int value, int y);

void func_ov015_02265928(int value) {
    Ov015_0226b9c4 *work = &data_ov015_0226b9c4;
    int rows = 0;
    int timer = work->unk68_19;
    GraphicsLoadRequest load;
    struct Mtx22 matrix;

    if (func_ov015_022658f0() || func_ov015_022658d0()) {
        int y = 5 - data_ov015_02269c84.top;
        data_ov015_0226b984++;
        data_ov015_0226b984 &= 0xff;
        REG_DB_BG2OFS = data_ov015_0226b984 | (((u32)y << 16) & 0x1ff0000);
    }
    if (work->unk68_19 == 0) {
        rows = 3;
    }
    switch (work->unk68_11) {
    case 1:
    case 2:
        if (timer < 4) {
            u16 *map = Layer_GetMap(8);
            BackgroundBlock *block;
            int limit = 3;

            func_0201bafc(&load);
            load.file = work->unk5C;
            rows = 3 - (timer > limit ? limit : timer) * limit / 3;
            block = GraphicsFile_FindBlock(load.file, 'BGDT');
            MI_CpuClearFast(map, 0xc0);
            MI_CpuClearFast(map + 0x2a0, 0xc0);
            load.layer = 8;
            load.x = 0;
            load.y = 0;
            load.left = 0;
            load.top = 3 - rows;
            load.right = 32;
            load.bottom = 3;
            load.mapWidth = 32;
            load.mapHeight = 24;
            load.largePalette = 1;
            load.useArea = 1;
            load.map = 0;
            load.tileOffset = work->unk58;
            load.useExtendedPalette = 1;
            load.paletteOffset = 0;
            load.extendedSlot = 2;
            func_0201b154(&load, block);
            load.left = 0;
            load.top = 21;
            load.right = 32;
            load.bottom = rows + 21;
            load.x = 0;
            load.y = 24 - rows;
            func_0201b154(&load, block);
        } else if (timer < 32) {
            func_ov000_021b7e2c(1, 1);
            Ov000_ShowPlanes(1, 4);
            func_ov000_021b7e5c(1, 0, data_ov015_02269c84, 4, 0x1b);
            Ov000_UpdateScreens();
        } else if (timer < 64) {
            int step = (timer - 32) * 64 / 32;
            int base = (step ? 0x40 : 0) + 0x1000;
            SpriteList_MakeMatrix(base + ((gSinCosTable[(step * 0xc000 / 64 >> 4) * 2] << 12) >> 12),
                                  base - ((gSinCosTable[(step * 0x4000 / 64 >> 4) * 2] << 12) >> 12), 0, matrix.m);
            G2x_SetBGyAffine_(REG_DB_BG3PA, &matrix, 128, 96, 0, 0);
            func_ov000_021b7df8(1, 1);
            Ov000_HidePlanes(1, 4);
            func_ov000_021b7c9c(1, 8, 0);
            Ov000_ShowPlanes(1, 8);
            Ov000_UpdateScreens();
        } else {
            Ov000_HidePlanes(1, 8);
        }
        break;
    }
    func_ov015_02265fd0(value, -(3 - rows) * 8 - 1);
    {
        u8 frame = timer;
        u8 count = rows;
        work->unk68_19 = frame;
        work->unk68_9 = count;
    }
}
