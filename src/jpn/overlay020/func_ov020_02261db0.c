#include "../game/scene2d.h"
#include "../game/ov020_banner.h"
#include "../game/save.h"

struct Mtx22 {
    int m[4];
};

extern u32 data_ov020_022804cc[];
extern u32 data_ov020_022804dc[];

extern void func_02041420(int *matrix, int x, int y);
extern void G2x_SetBlendAlpha_(volatile unsigned short *reg, int planes1, int planes2, int weight1, int weight2);
extern void G2x_SetBGyAffine_(volatile unsigned int *reg, const struct Mtx22 *mtx, int centerX, int centerY,
                       s32 scrollX, s32 scrollY);

void func_ov020_02261db0(Ov020Banner *banner) {
    struct Mtx22 bg2Matrix, bg3Matrix;
    int x, y;
    u32 planes;

    x = gSave.unk4_3 ? -24 : 24;
    y = 72;
    banner->step++;
    planes = ((REG_DB_DISPCNT & 0x1f00) >> 8) & ~12;
    if (banner->step < 8) {
        int scale = 0x1000 + ((8 - banner->step) << 12) / 8;

        func_02041420(bg2Matrix.m, 0x1000, 0x1000);
        func_02041420(bg3Matrix.m, scale, scale);
        G2x_SetBlendAlpha_(&REG_DB_BLDCNT, 8, 63, banner->step * 2, 16 - banner->step * 2);
        REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | ((planes | 8) << 8);
    } else if (banner->step < 16) {
        func_02041420(bg2Matrix.m, 0x1000, 0x1000);
        func_02041420(bg3Matrix.m, 0x1000, 0x1000);
        REG_DB_BLDCNT = 0;
        REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | ((planes | 8) << 8);
    } else if (banner->step < 32) {
        int elapsed;

        func_02041420(bg2Matrix.m, 0x1000, 0x1000);
        func_02041420(bg3Matrix.m, 0x1000, 0x1000);
        elapsed = banner->step - 16;
        G2x_SetBlendAlpha_(&REG_DB_BLDCNT, 4, 63, elapsed, 16 - elapsed);
        REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | ((planes | 12) << 8);
    } else if (banner->step < 40) {
        func_02041420(bg2Matrix.m, 0x1000, 0x1000);
        func_02041420(bg3Matrix.m, 0x1000, 0x1000);
        REG_DB_BLDCNT = 0;
        REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | ((planes | 4) << 8);
    } else if (banner->step < 48) {
        int scale = ((banner->step - 40) << 12) / 8;
        int left;

        func_02041420(bg2Matrix.m, 0x1000 + scale, 0x1000 + scale);
        func_02041420(bg3Matrix.m, 0x1000, 0x1000);
        left = 16 - (banner->step - 40) * 2;
        G2x_SetBlendAlpha_(&REG_DB_BLDCNT, 4, 63, left, 16 - left);
        REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | ((planes | 4) << 8);
    } else {
        func_02041420(bg2Matrix.m, 0x1000, 0x1000);
        func_02041420(bg3Matrix.m, 0x1000, 0x1000);
        REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | (planes << 8);
        banner->mode = 0;
    }
    G2x_SetBGyAffine_(data_ov020_022804cc, &bg2Matrix, 128, 16, -x, -y);
    G2x_SetBGyAffine_(data_ov020_022804dc, &bg3Matrix, 128, 16, -x, -y);
}
