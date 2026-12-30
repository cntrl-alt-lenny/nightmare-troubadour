#include <nnsys/fnd_heap.h>
#include "game/background_load.h"
#include "game/save.h"
#include <nitro/gx_load.h>
#include "game/graphics_file.h"
#include "game/scene2d.h"
#include "game/animation_bank.h"
#include "game/main_shared.h"
#include "game/ov017_shared.h"

typedef struct CellAnimation CellAnimation;

extern AnimationBank *data_ov017_022607e0;
extern AnimationBank *data_ov017_022607e4;
extern CellBank *data_ov017_022607e8;
extern CellBank *data_ov017_022607ec;
extern CellAnimation *data_ov017_022607f0[];
extern CellAnimation *data_ov017_02260804[];
extern const SpriteFiles data_ov017_02260564;
extern GraphicsLoadRequest data_ov017_02260704;
extern GraphicsLoadRequest data_ov017_02260728;
extern GraphicsLoadRequest data_ov017_0226074c;
extern const char data_ov017_022605f8[];
extern const char data_ov017_02260610[];
extern const char data_ov017_02260628[];
extern const char data_ov017_02260640[];
extern const char data_ov017_02260658[];
extern const char data_ov017_02260670[];

extern void Layer_SetSpriteMapping(int layer, int mapping);
extern void func_0201c2f8(void);
extern void func_ov017_02260368(AnimationBank **bank, CellBank **cellBank, CellAnimation **animations, int imageOffset, int paletteOffset, int engine);
extern void func_0201bb2c(AnimationBank **animations, CellBank **cells, CellAnimation **sprites,
    int pictureOffset, int paletteOffset, int engine, const char *const *paths, int extended,
    int paletteSize, void **loaded);
extern CellAnimation *func_0201bfd4(int arg0);
extern void *NNS_G2dGetAnimSequenceByIdx(AnimationBank *bank, unsigned int index);
extern void NNS_G2dInitCellAnimation(CellAnimation *animation, const void *sequence, CellBank *cellBank);
extern void *func_02006d98(const char *path, int mode);
extern void func_02006d70(void *arg0);
extern int func_0201b798(GraphicsFile *file);
extern void func_02007564(void *arg0, int arg1);
extern void Palette_MakeGradient(u16 *palette, u16 to, u16 from);
extern void DC_StoreRange(const void *start, u32 size);
extern void GXS_LoadBGPltt(const void *src, unsigned int offset, unsigned int size);
extern void func_02007320(void *p);
extern void func_ov017_0225fcec(void);
extern void func_ov017_0225f71c(int force);
extern void Ov000_FadeIn(int white, int frames);
extern void GX_DispOn(void);

int func_ov017_0225f194(void) {
    Ov017_02260770 *work = &data_ov017_02260770;

    REG_DB_DISPCNT = (REG_DB_DISPCNT & 0xffcfffef) | 0x10;
    Layer_SetSpriteMapping(4, 2);
    Layer_SetSpriteMapping(9, 2);
    func_0201c2f8();
    func_ov017_02260368(&data_ov017_022607e0, &data_ov017_022607e8, data_ov017_022607f0, 0x80, 0, 1);
    func_ov017_02260368(&data_ov017_022607e4, &data_ov017_022607ec, data_ov017_02260804, 0x80, 0, 2);
    if (gSave.language != 0) {
        SpriteFiles files = data_ov017_02260564;

        func_0201bb2c(&work->unka8[0], &work->unkb0[0], work->unkb8, 0x5800, 0x200, 1, files.paths, 1, 0x200, work->unk108);
        func_0201bb2c(&work->unka8[1], &work->unkb0[1], work->unke0, 0x5800, 0x200, 2, files.paths, 1, 0x200, work->unk110);
    }
    {
        u32 i;
        AnimationBank *bank = work->unk70[0];
        CellBank *cellBank = work->unk78[0];

        for (i = 0; i < 6; i++) {
            work->unk17c[i] = func_0201bfd4(1);
            NNS_G2dInitCellAnimation(work->unk17c[i], NNS_G2dGetAnimSequenceByIdx(bank, 1), cellBank);
        }
    }

    REG_BG0CNT = (REG_BG0CNT & 0x43) | 0x84;
    REG_BG1CNT = (REG_BG1CNT & 0x43) | 0x114;
    REG_BG2CNT = (REG_BG2CNT & 0x43) | 0x21c;
    REG_BG0CNT = (REG_BG0CNT & ~3) | 2;
    REG_BG1CNT &= ~3;
    REG_BG2CNT &= ~3;

    func_0201bafc(&data_ov017_02260704);
    if (gSave.language == 0) {
        data_ov017_02260704.file = func_02006d98(data_ov017_022605f8, 4);
    } else {
        data_ov017_02260704.file = func_02006d98(data_ov017_02260610, 4);
    }
    data_ov017_02260704.x = 0;
    data_ov017_02260704.y = 0;
    data_ov017_02260704.map = 0;
    data_ov017_02260704.tileOffset = 0x80;
    data_ov017_02260704.useExtendedPalette = 1;
    data_ov017_02260704.extendedSlot = 0;
    GraphicsLoad_Run(&data_ov017_02260704);
    func_02006d70(data_ov017_02260704.file);

    func_0201bafc(&data_ov017_02260728);
    data_ov017_02260728.file = func_02006d98(data_ov017_02260628, 4);
    data_ov017_02260728.layer = 2;
    data_ov017_02260728.x = 0;
    data_ov017_02260728.y = 0;
    data_ov017_02260728.map = 0;
    data_ov017_02260728.tileOffset = 0x20;
    data_ov017_02260728.useExtendedPalette = 0;
    data_ov017_02260728.extendedSlot = 0;
    data_ov017_02260728.paletteOffset = 0x20;
    GraphicsLoad_Run(&data_ov017_02260728);
    func_02006d70(data_ov017_02260728.file);

    REG_DB_BG0CNT = (REG_DB_BG0CNT & 0x43) | 0x84;
    REG_DB_BG1CNT = (REG_DB_BG1CNT & 0x43) | 0x114;
    REG_DB_BG0CNT = (REG_DB_BG0CNT & ~3) | 1;
    REG_DB_BG1CNT &= ~3;

    func_0201bafc(&data_ov017_0226074c);
    if (gSave.language == 0) {
        data_ov017_0226074c.file = func_02006d98(data_ov017_02260640, 4);
    } else {
        data_ov017_0226074c.file = func_02006d98(data_ov017_02260658, 4);
    }
    data_ov017_0226074c.layer = 5;
    data_ov017_0226074c.x = 0;
    data_ov017_0226074c.y = 0;
    data_ov017_0226074c.map = 0;
    data_ov017_0226074c.tileOffset = 0x80;
    data_ov017_0226074c.paletteOffset = 0x200;
    data_ov017_0226074c.useExtendedPalette = 1;
    data_ov017_0226074c.extendedSlot = 0;
    GraphicsLoad_Run(&data_ov017_0226074c);
    func_0201b798(data_ov017_0226074c.file);
    func_02006d70(data_ov017_0226074c.file);

    {
        u16 *palette = NNS_FndAllocFromExpHeapEx(data_02096f64.unk2c, 0x20, 4);

        if (palette != 0) {
            func_02007564(palette, 0);
        }
        Palette_MakeGradient(palette, 0x24e5, 0x6f7b);
        DC_StoreRange(palette, 0x20);
        GX_LoadBGPltt(palette, 0x1e0, 0x20);
        GXS_LoadBGPltt(palette, 0x1e0, 0x20);
        func_02007320(palette);
        NNS_FndFreeToExpHeap(data_02096f64.unk2c, palette);
    }
    {
        GraphicsLoadRequest load;

        func_0201bafc(&load);
        load.file = func_02006d98(data_ov017_02260670, 4);
        load.layer = 5;
        load.map = load.tileOffset = -1;
        load.paletteOffset = 0x1c0;
        load.useExtendedPalette = 0;
        load.extendedSlot = 0;
        load.y = 0x19;
        GraphicsLoad_Run(&load);
        load.layer = 0;
        GraphicsLoad_Run(&load);
        func_02006d70(load.file);
    }

    func_ov017_0225fcec();
    func_ov017_0225f71c(1);
    Ov000_FadeIn(0, 0x10);
    REG_DB_DISPCNT |= 0x10000;
    GX_DispOn();
    return 1;
}
