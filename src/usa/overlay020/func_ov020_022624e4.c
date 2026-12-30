#include "../game/scene2d.h"
#include "../game/sprite_cell.h"
#include "../game/ov020_view.h"
#include "../game/ov020_banner.h"
#include "nnsys/g2d.h"
#include "../game/background_load.h"
#include "../game/ov020_oam.h"
#include "../game/save.h"

struct Mtx22 {
    int m[4];
};

extern u32 data_ov020_0228077c[];
extern const char data_ov020_0227ca24[];

extern void G2x_SetBlendAlpha_(volatile unsigned short *reg, int planes1, int planes2, int weight1, int weight2);
extern void func_02041460(int *matrix, int x, int y);
extern void G2x_SetBGyAffine_(volatile unsigned int *reg, const struct Mtx22 *mtx, int centerX, int centerY,
                       s32 scrollX, s32 scrollY);
extern int OS_SPrintf(char *dst, const char *format, ...);
extern void *func_02006cbc(const char *path, int mode);
extern void func_02006c94(void *arg0);
extern void func_ov020_02263420(void *arg0, int index);

static inline void setPosition(Sprite *sprite, int x, int y) {
    sprite->attr01 = (sprite->attr01 & 0xfe00ff00) | (y & 0xff) | ((x & 0x1ff) << 16);
}

void func_ov020_022624e4(Ov020Banner *banner) {
    int x;
    int y;
    struct Mtx22 m;

    x = gSave.unk4_3 ? -24 : 24;
    y = 72;
    if (banner->step < 8) {
        int scale;
        int weight;
        u32 planes;

        banner->step++;
        scale = 0x1000 - ((8 - banner->step) << 10) / 8;
        weight = banner->step * 2;
        G2x_SetBlendAlpha_(&REG_DB_BLDCNT, 8, 63, weight, 16 - weight);
        planes = (REG_DB_DISPCNT & 0x1f00) >> 8;
        REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | ((planes | 8) << 8);
        banner->unk0c = 0;
        func_02041460(m.m, scale, scale);
        G2x_SetBGyAffine_(data_ov020_0228077c, &m, 128, 16, -x, -y);
    } else if (banner->step == 8) {
        int frame;
        int i;
        Sprite sprite;

        if (banner->unk0c == 0) {
            func_02041460(m.m, 0x1000, 0x1000);
            G2x_SetBGyAffine_(data_ov020_0228077c, &m, 128, 16, -x, -y);
        }
        banner->unk0c++;
        banner->step += banner->unk0c >= (banner->index == 3 ? 36 : 16);
        REG_DB_BLDCNT = 0;
        frame = banner->unk0c / 6 + 1;
        if (banner->index != 3 || frame > 5) {
            REG_DB_BG3CNT &= ~3;
            return;
        }
        REG_DB_BG3CNT = (REG_DB_BG3CNT & ~3) | 3;
        if (banner->unk0c % 6 == 1) {
            char path[0x20];
            GraphicsLoadRequest load;
            void *file;

            OS_SPrintf(path, data_ov020_0227ca24, frame);
            file = func_02006cbc(path, 4);
            func_0201b948(&load);
            load.file = file;
            load.layer = 9;
            load.tileOffset = 0x8f00;
            load.paletteOffset = 0x100;
            GraphicsLoad_Run(&load);
            func_02006c94(file);
        }
        sprite.attr01 = 0x80000000;
        sprite.attr2 = 0x8000;
        for (i = 0; i < 5; i++) {
            setPosition(&sprite, x + 110 + (i - 2) * 32, y);
            sprite.attr2 = (sprite.attr2 & ~0x3ff) | ((0x8f00 + i * 0x200) / 128);
            NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &sprite, 1);
        }
    } else if (banner->step < 16) {
        int scale;

        banner->step++;
        scale = 0x1000 + ((banner->step - 8) << 12) / 8;
        REG_DB_BLDCNT = 0;
        REG_DB_BG3CNT &= ~3;
        func_02041460(m.m, scale, scale);
        G2x_SetBGyAffine_(data_ov020_0228077c, &m, 128, 16, -x, -y);
    } else {
        u32 planes = (REG_DB_DISPCNT & 0x1f00) >> 8;

        REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | ((planes & ~8) << 8);
        REG_DB_BLDCNT = 0;
        func_ov020_02263420(&data_ov020_02280ae0, banner->index);
        banner->mode = 0;
    }
}
