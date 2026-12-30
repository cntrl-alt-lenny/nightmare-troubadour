#include <nitro/mi.h>
#include "game/ov000_shared.h"
#include "game/background_load.h"
#include "game/angle_tables.h"
#include "game/ov015_shared.h"
#include "game/ov000_core.h"

struct Mtx22 {
    int m[4];
};

extern const char data_ov015_0226a060[];
extern const char data_ov015_0226a07c[];

extern void GXS_SetGraphicsMode(unsigned int mode);
extern void SpriteList_MakeMatrix(int scaleX, int scaleY, int angle, int *matrix);
extern void G2x_SetBGyAffine_(volatile unsigned int *reg, const struct Mtx22 *mtx, s32 centerX, s32 centerY,
                              s32 scrollX, s32 scrollY);
extern void *Layer_GetTiles(int layer);
extern u16 *Layer_GetMap(int layer);
extern void *func_02006d98(const char *path, int mode);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern int func_0201b798(GraphicsFile *file);
extern void func_02006d70(void *arg0);

void func_ov015_02265d2c(void) {
    Ov015_0226b9c4 *work = &data_ov015_0226b9c4;
    GraphicsLoadRequest load;
    GraphicsLoadRequest load2;
    struct Mtx22 matrix;
    struct Mtx22 scaled;

    data_ov000_0225cf5c.unk130_16 = 0;
    GXS_SetGraphicsMode(3);
    REG_DB_BG1CNT = (REG_DB_BG1CNT & 0x43) | 0x6104;
    REG_DB_BG2CNT = (REG_DB_BG2CNT & 0x43) | 0x208;
    REG_DB_BG3CNT = (REG_DB_BG3CNT & 0x43) | 0x430c;
    SpriteList_MakeMatrix(0x1000, 0x1000, 0, matrix.m);
    G2x_SetBGyAffine_(REG_DB_BG3PA, &matrix, 0x80, 0x60, 0, 0);
    MI_CpuClearFast(Layer_GetTiles(8), 0x40);
    MI_CpuClearFast(Layer_GetMap(8), 0x800);
    func_0201bafc(&load);
    load.file = data_ov015_0226b9c4.unk5C != 0 ? work->unk5C : func_02006d98(data_ov015_0226a060, 4);
    load.layer = 8;
    load.x = 0;
    load.y = 8;
    load.left = 0;
    load.top = 8;
    load.right = 0x20;
    load.bottom = 0xf;
    load.useArea = 1;
    load.map = 0;
    load.tileOffset = 0x80;
    load.useExtendedPalette = 1;
    load.extendedSlot = 3;
    load.paletteOffset = 0;
    work->unk58 = 0x80;
    GraphicsLoad_Run(&load);
    func_0201b798(load.file);
    work->unk5C = load.file;

    func_0201bafc(&load2);
    load2.file = func_02006d98(data_ov015_0226a07c, 4);
    load2.layer = 7;
    load2.x = 0;
    load2.y = 0;
    load2.map = 0;
    load2.tileOffset = 0;
    load2.paletteOffset = 0xa0;
    load2.useExtendedPalette = 0;
    GraphicsLoad_Run(&load2);
    func_0201b798(load2.file);
    func_02006d70(load2.file);

    SpriteList_MakeMatrix(((gSinCosTable_Deg270[0].sine << 12) >> 12) + 0x1040,
                          0x1040 - ((gSinCosTable_QuarterTurn[0].sine << 12) >> 12), 0, scaled.m);
    G2x_SetBGyAffine_(REG_DB_BG3PA, &scaled, 0x80, 0x60, 0, 0);
}
