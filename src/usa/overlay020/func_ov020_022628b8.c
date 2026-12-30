#include "../game/scene2d.h"
#include "../game/ov020_banner.h"
#include "nitro/g2.h"
#include "../game/background_load.h"
#include <nitro/mi.h>
#include "../game/save.h"

extern struct SoundEntry *func_0202d568(int sound, int slot, int value, int flags);

#ifndef REG_DB_BG3PA
#define REG_DB_BG3PA ((void *)0x04001030)
#endif

extern void *func_02006cbc(const char *name, int align);
extern void func_02006c94(void *arg0);

extern void GXS_SetGraphicsMode(unsigned int v);
extern int OS_SPrintf(char *dst, const char *format, ...);

struct Mtx22 {
    int m[4];
};

extern const char *const data_ov020_0227c990[];
extern const char data_ov020_0227ca40[];
extern void func_02041460(int *matrix, int x, int y);
extern void G2x_SetBGyAffine_(volatile unsigned int *reg, const struct Mtx22 *mtx, s32 centerX, s32 centerY,
                              s32 scrollX, s32 scrollY);
extern void G2x_SetBlendAlpha_(volatile unsigned short *reg, int planes1, int planes2, int weight1, int weight2);

void func_ov020_022628b8(Ov020Banner *banner) {
    char path[32];
    GraphicsLoadRequest load;
    struct Mtx22 matrix;
    int x;
    u32 planes;

    GXS_SetGraphicsMode(5);
    REG_DB_BG3CNT &= ~3;
    REG_DB_BG3CNT = (REG_DB_BG3CNT & 0x43) | 0x4310;
    MI_CpuClearFast(G2S_GetBG3ScrPtr(), 0x800);
    OS_SPrintf(path, data_ov020_0227ca40, data_ov020_0227c990[banner->index]);
    func_0201b948(&load);
    load.file = func_02006cbc(path, 4);
    load.layer = 8;
    load.map = 0;
    load.tileOffset = 0;
    load.useExtendedPalette = 1;
    load.extendedSlot = 7;
    load.paletteOffset = 0x200;
    GraphicsLoad_Run(&load);
    func_02006c94(load.file);
    if (banner->index == 3) {
        func_0202d568(0x31, -1, 0, 1);
    }
    x = gSave.unk4_3 ? -24 : 24;
    func_02041460(matrix.m, 0xc00, 0xc00);
    G2x_SetBGyAffine_(REG_DB_BG3PA, &matrix, 128, 16, -x, -72);
    G2x_SetBlendAlpha_(&REG_DB_BLDCNT, 8, 0x3f, 0, 16);
    planes = (REG_DB_DISPCNT & 0x1f00) >> 8;
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | ((planes | 8) << 8);
}
