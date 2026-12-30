#include "../game/background_load.h"
#include "../game/ov018_shared.h"
#include "../game/save.h"
#include <nnsys/fnd_heap.h>
#include <nitro/gx_load.h>
#include "../game/graphics_file.h"
#include "../game/scene2d.h"
#include "game/card_files.h"
#include "game/animation_bank.h"

typedef struct CellAnimation CellAnimation;

typedef struct {
    const char *unk0;
    const char *unk4;
    const char *unk8;
    const char *unkc;
} FileNames;

typedef struct {
    FileNames unk0[3];
} FileNameTable;

extern const FileNameTable data_ov018_022771f0;
extern AnimationBank *data_ov018_02277348;
extern AnimationBank *data_ov018_0227734c;
extern AnimationBank *data_ov018_02277350;
extern CellBank *data_ov018_02277354;
extern CellBank *data_ov018_02277358;
extern CellBank *data_ov018_0227735c;
extern CellAnimation *data_ov018_02277364[];
extern CellAnimation *data_ov018_02277370[];
extern const char data_ov018_02277220[];
extern const char data_ov018_02277238[];
extern const char data_ov018_02277250[];
extern const char data_ov018_02277268[];
extern CardFiles data_ov018_02277390;

extern void Layer_SetSpriteMapping(int layer, int mapping);
extern void func_0201c150(void);
extern void func_ov018_02276044(AnimationBank **bank, CellBank **cellBank, CellAnimation **animations, int imageOffset,
    int paletteOffset, int engine, FileNames *names, int format);
extern void *func_02006cbc(const char *path, int mode);
extern int func_0201b5e4(GraphicsFile *file);
extern void func_02006c94(void *arg0);
extern void func_02027d10(CardFiles *arg0);
extern void func_02026e2c(int arg0);
extern void func_02005b44(int arg);
extern void func_02007488(void *arg0, int arg1);
extern void Palette_MakeGradient(u16 *palette, u16 to, u16 from);
extern void DC_StoreRange(const void *start, u32 size);
extern void func_02007244(void *p);
extern void func_ov018_02276f90(void);
extern void func_ov018_02276ea4(u32 id);
extern void GX_DispOn(void);

int func_ov018_02275b64(void)
{
    Ov018_022602c0 *state = &data_ov018_022772a0;

    REG_DISPCNT = (REG_DISPCNT & 0xffcfffef) | 0x200010;
    REG_DB_DISPCNT = (REG_DB_DISPCNT & 0xffcfffef) | 0x200010;
    Layer_SetSpriteMapping(4, 2);
    Layer_SetSpriteMapping(9, 2);
    {
        FileNameTable files = data_ov018_022771f0;

        func_0201c150();
        func_ov018_02276044(&data_ov018_02277348, &data_ov018_02277354, data_ov018_02277360, 0, 0, 1, &files.unk0[0], 1);
        func_ov018_02276044(&data_ov018_0227734c, &data_ov018_02277358, data_ov018_02277364, 0x4000, 0x200, 1, &files.unk0[1], 1);
        func_ov018_02276044(&data_ov018_02277350, &data_ov018_0227735c, data_ov018_02277370, 0x8000, 0x400, 1, &files.unk0[2], 1);
    }

    REG_BG0CNT = (REG_BG0CNT & 0x43) | 0x84;
    REG_BG1CNT = (REG_BG1CNT & 0x43) | 0x214;
    REG_BG0CNT = (REG_BG0CNT & ~3) | 3;
    REG_BG1CNT = (REG_BG1CNT & ~3) | 2;
    REG_BG2CNT &= ~3;
    REG_BG3CNT &= ~3;
    {
        GraphicsLoadRequest load;

        func_0201b948(&load);
        load.file = func_02006cbc(data_ov018_02277220, 4);
        load.x = 0;
        load.y = 0;
        load.extendedSlot = 0;
        load.map = 0;
        load.tileOffset = 0x80;
        load.useExtendedPalette = 1;
        GraphicsLoad_Run(&load);
        func_0201b5e4(load.file);
        func_02006c94(load.file);
    }
    {
        GraphicsLoadRequest load;

        func_0201b948(&load);
        load.file = func_02006cbc(data_ov018_02277238, 4);
        load.layer = 1;
        load.x = 0xb;
        load.y = 1;
        load.extendedSlot = 0;
        load.map = 0;
        load.tileOffset = 0x20;
        load.useExtendedPalette = 0;
        GraphicsLoad_Run(&load);
        func_0201b5e4(load.file);
        func_02006c94(load.file);
    }

    REG_DB_BG0CNT = (REG_DB_BG0CNT & 0x43) | 0xc084;
    REG_DB_BG1CNT = (REG_DB_BG1CNT & 0x43) | 0x294;
    REG_DB_BG0CNT &= ~3;
    REG_DB_BG1CNT &= ~3;
    {
        GraphicsLoadRequest load;

        func_0201b948(&load);
        load.file = func_02006cbc(data_ov018_02277250, 4);
        load.layer = 6;
        load.x = 0;
        load.y = 0;
        load.map = 0;
        load.tileOffset = 0x80;
        load.paletteOffset = 0;
        load.useExtendedPalette = 1;
        load.extendedSlot = 1;
        GraphicsLoad_Run(&load);
        func_02006c94(load.file);
    }
    {
        GraphicsLoadRequest load;

        func_0201b948(&load);
        load.file = func_02006cbc(data_ov018_02277268, 4);
        load.layer = 5;
        load.x = 0;
        load.y = 0;
        load.left = 0;
        load.top = 0;
        load.right = 0x40;
        load.bottom = 0x40;
        load.map = 0;
        load.tileOffset = 0x80;
        load.paletteOffset = 0;
        load.useExtendedPalette = 1;
        GraphicsLoad_Run(&load);
        func_02006c94(load.file);
    }

    REG_BG1OFS = 0xb;
    func_02027d10(&data_ov018_02277390);
    func_02026e2c(gSave.language);
    func_02005b44(4);
    {
        u16 *palette = NNS_FndAllocFromExpHeapEx(data_020956a4.unk2c, 0x20, 4);

        if (palette != 0) {
            func_02007488(palette, 0);
        }
        Palette_MakeGradient(palette, 0x24e5, 0x6f7b);
        DC_StoreRange(palette, 0x20);
        GX_LoadBGPltt(palette, 0x1a0, 0x20);
        func_02007244(palette);
        NNS_FndFreeToExpHeap(data_020956a4.unk2c, palette);
    }
    func_ov018_02276f90();
    state->unk2cc = 6;
    func_ov018_02276ea4(1);
    REG_DB_DISPCNT |= 0x10000;
    GX_DispOn();
    return 1;
}
