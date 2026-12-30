#include "game/background_load.h"
#include "game/save.h"
#include "game/scene2d.h"
#include "game/animation_bank.h"
#include "game/ov000_shared.h"
#include "game/ov001_shared.h"

typedef struct CellAnimation CellAnimation;

typedef struct {
    Ov000Object unk0;
    u8 paddc[0xc];
} UnkModel;

typedef struct {
    Ov000Object unk0[5];
    int unk44c;
} UnkRow;

extern GraphicsLoadRequest data_ov001_022631c4;
extern const SpriteFiles data_ov001_02262dec;
extern const SpriteFiles data_ov001_02262d9c;
extern const SpriteFiles data_ov001_02262dbc;
extern const SpriteFiles data_ov001_02262dcc;
extern const SpriteFiles data_ov001_02262dac;
extern void *data_ov001_02263260;
extern AnimationBank *data_ov001_022631f8;
extern AnimationBank *data_ov001_022631fc;
extern AnimationBank *data_ov001_02263200;
extern AnimationBank *data_ov001_02263204;
extern AnimationBank *data_ov001_02263208;
extern CellBank *data_ov001_0226320c;
extern CellBank *data_ov001_02263210;
extern CellBank *data_ov001_02263214;
extern CellBank *data_ov001_02263218;
extern CellBank *data_ov001_0226321c;
extern CellAnimation *data_ov001_02263224[];
extern CellAnimation *data_ov001_02263234[];
extern CellAnimation *data_ov001_02263244[];
extern CellAnimation *data_ov001_02263248[];
extern const char data_ov001_022630e0[];
extern const char data_ov001_022630f8[];
extern const char data_ov001_02263118[];
extern const char data_ov001_0226313c[];
extern const char data_ov001_02263158[];
extern const char data_ov001_02263178[];
extern int data_ov001_02262d2c[];
extern int data_ov001_02262d24[];
extern u16 data_02060934[];

extern void Layer_SetSpriteMapping(int layer, int mapping);
extern void func_0201c2f8(void);
extern void func_0201bb2c(AnimationBank **animations, CellBank **cells, CellAnimation **sprites,
    int pictureOffset, int paletteOffset, int engine, const char *const *paths, int extended,
    int paletteSize, void **loaded);
extern void *func_02006d98(const char *path, int mode);
extern void func_02006d70(void *arg0);
extern void GXS_LoadBGPltt(const void *src, unsigned int offset, unsigned int size);
extern void Palette_MakeGradient(u16 *palette, u16 to, u16 from);
extern void MIi_CpuCopyFast(const void *src, void *dst, u32 size);
extern void func_ov001_02261708(Ov001_022613a4 *texture, const char *path, int size);
extern void NNS_G3dGlbLightVector(unsigned int a, int x, int y, int z);
extern void NNS_G3dGlbLightColor(unsigned int a, unsigned int b);
extern void G3d_SetDefaultPolygonAttributes(int lights, int polygonMode, int cull, int polygonId, int alpha, int miscFlags);
extern void *func_ov000_021bdbbc(void);
extern void func_ov000_021bb318(Ov000Object *obj, Ov000Texture *texture);
extern void func_ov000_021bb6cc(Ov000Object *self, u32 value);
extern void func_ov001_02261ab4(void);
extern void func_ov001_0226179c(int force);
extern void func_ov000_021ba600(void);
extern void GX_DispOn(void);

int func_ov001_02260d10(void) {
    Ov001_022631e8 *work = &data_ov001_022631e8;

    REG_DB_DISPCNT = (REG_DB_DISPCNT & 0xffcfffef) | 0x200010;
    Layer_SetSpriteMapping(9, 2);
    func_0201c2f8();
    {
        SpriteFiles files = data_ov001_02262dec;

        func_0201bb2c(&data_ov001_022631f8, &data_ov001_0226320c, data_ov001_02263220, 0, 0, 2, files.paths, 1, 0x200, &data_ov001_02263260);
    }
    {
        SpriteFiles files = data_ov001_02262d9c;

        func_0201bb2c(&data_ov001_022631fc, &data_ov001_02263210, data_ov001_02263224, 0x4000, 0x200, 2, files.paths, 1, 0x200, &data_ov001_02263260);
    }
    {
        SpriteFiles files = data_ov001_02262dbc;

        func_0201bb2c(&data_ov001_02263200, &data_ov001_02263214, data_ov001_02263234, 0xc000, 0x400, 2, files.paths, 1, 0x200, &data_ov001_02263260);
    }
    {
        SpriteFiles files = data_ov001_02262dcc;

        func_0201c2f8();
        func_0201bb2c(&data_ov001_02263204, &data_ov001_02263218, data_ov001_02263244, 0x14000, 0x600, 2, files.paths, 1, 0x200, &data_ov001_02263260);
    }
    {
        SpriteFiles files = data_ov001_02262dac;

        func_0201c2f8();
        func_0201bb2c(&data_ov001_02263208, &data_ov001_0226321c, data_ov001_02263248, 0x18400, 0xa00, 2, files.paths, 1, 0x200, &data_ov001_02263260);
    }
    {
        GraphicsLoadRequest load;
        void *file = func_02006d98(data_ov001_022630e0, 4);

        func_0201bafc(&load);
        load.file = file;
        load.layer = 9;
        load.tileOffset = 0x18000;
        load.paletteOffset = 0x800;
        load.useExtendedPalette = 1;
        GraphicsLoad_Run(&load);
        func_02006d70(file);
    }

    REG_DB_BG0CNT = (REG_DB_BG0CNT & 0x43) | 0x2084;
    REG_DB_BG1CNT = (REG_DB_BG1CNT & 0x43) | 0x2214;
    REG_DB_BG2CNT = (REG_DB_BG2CNT & 0x43) | 0x418;
    REG_DB_BG3CNT = (REG_DB_BG3CNT & 0x43) | 0x61c;
    REG_DB_BG0CNT = (REG_DB_BG0CNT & ~3) | 2;
    REG_DB_BG1CNT = (REG_DB_BG1CNT & ~3) | 1;
    REG_DB_BG2CNT &= ~3;
    REG_DB_BG3CNT &= ~3;

    func_0201bafc(&data_ov001_022631c4);
    if (work->unk0 == 0) {
        if (gSave.language == 0) {
            data_ov001_022631c4.file = func_02006d98(data_ov001_022630f8, 4);
        } else {
            data_ov001_022631c4.file = func_02006d98(data_ov001_02263118, 4);
        }
        work->unk4 = data_ov001_02262d2c;
        work->unk8 = 3;
    } else {
        data_ov001_022631c4.file = func_02006d98(data_ov001_0226313c, 4);
        work->unk4 = data_ov001_02262d24;
        work->unk8 = 2;
    }
    data_ov001_022631c4.layer = 5;
    data_ov001_022631c4.x = 0;
    data_ov001_022631c4.y = 0;
    data_ov001_022631c4.map = 0;
    data_ov001_022631c4.tileOffset = 0x80;
    data_ov001_022631c4.useExtendedPalette = 1;
    data_ov001_022631c4.extendedSlot = 2;
    GraphicsLoad_Run(&data_ov001_022631c4);
    func_02006d70(data_ov001_022631c4.file);
    GXS_LoadBGPltt(data_02060934, 0, 0x20);
    {
        u16 palette[16];

        Palette_MakeGradient(palette, 0x24e6, 0x6b5b);
        MIi_CpuCopyFast(palette, DB_BG_PALETTE(15), sizeof(palette));
    }

    func_ov001_02261708(&work->unka33c, data_ov001_02263158, 0x100);
    NNS_G3dGlbLightVector(0, 0, 0, -0x1000);
    NNS_G3dGlbLightVector(1, -0x93d, -0x93d, 0x93d);
    NNS_G3dGlbLightVector(2, 0x93d, -0x93d, 0x93d);
    NNS_G3dGlbLightVector(3, 0, -0x1000, 0);
    NNS_G3dGlbLightColor(0, 0x7fff);
    NNS_G3dGlbLightColor(1, 0x7fff);
    NNS_G3dGlbLightColor(2, 0x7fff);
    NNS_G3dGlbLightColor(3, 0x7fff);
    G3d_SetDefaultPolygonAttributes(7, 0, 2, 0, 0x1f, 0x800);
    {
        u32 i;

        for (i = 0; i < 110; i++) {
            func_ov000_021bb318(&work->unk3f50[i].unk0, func_ov000_021bdbbc());
            func_ov000_021bb6b4(&work->unk3f50[i].unk0, 0);
            func_ov000_021bb5d8(&work->unk3f50[i].unk0, 1);
        }
    }

    func_ov001_02261708(&work->unka348, data_ov001_02263178, 0x80);
    {
        u32 i;
        int j;

        for (i = 0; i < 6; i++) {
            for (j = 0; j < 5; j++) {
                func_ov000_021bb318(&work->unka3c8.unk0[i].objects[j], 0);
                func_ov000_021bb6cc(&work->unka3c8.unk0[i].objects[j], 1);
                func_ov000_021bb5d8(&work->unka3c8.unk0[i].objects[j], 0);
            }
        }
    }
    func_ov001_02261ab4();
    func_ov001_0226179c(1);
    REG_DB_BG0OFS = 0;
    func_ov000_021ba600();
    REG_POWCNT1 |= 0x8000;
    REG_DB_DISPCNT |= 0x10000;
    GX_DispOn();
    return 1;
}
