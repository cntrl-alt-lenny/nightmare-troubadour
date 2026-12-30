#include "game/animation_bank.h"
#include "../game/background_load.h"
#include <nitro/mi.h>
#include "../game/ov000_shared.h"
#include <nitro/g2.h>
#include "../game/scene2d.h"

extern const SpriteFiles data_ov016_0227f62c;
extern const char data_ov016_02280044[];
extern const char data_ov016_0228005c[];
extern const char data_ov016_0228007c[];

extern void Ov000_HidePlanes(int screen, int planes);
extern void Ov000_UpdateScreens(void);
extern void GXS_SetGraphicsMode(unsigned int v);
extern u16 *Layer_GetMap(int layer);
extern void *Layer_GetTiles(int layer);
extern void DC_StoreAll(void);
extern void *func_02006cbc(const char *name, int align);
extern void func_02006c94(void *arg0);
extern void *G2_GetBG3CharPtr(void);
extern void func_0201bae8(AnimationBank *animations, CellAnimation **sprites, void **loaded);
extern void func_0201c150(void);
extern void func_0201b978(AnimationBank **animations, CellBank **cells, CellAnimation **sprites,
    int pictureOffset, int paletteOffset, int engine, const char *const *paths, int extended,
    int paletteSize, void **loaded);
extern int func_ov016_02277320(void);
extern void func_0201329c(int arg0);
extern int func_020137a8(void);
extern int func_02013674(void);
extern void func_ov000_021bdfc0(void);
extern void func_ov000_021bf038(u32 open);

int func_ov016_02278d0c(void) {
    Ov000_0225cf5c *story = &data_ov000_02273fbc;
    GraphicsLoadRequest a, b, c;
    SpriteFiles files;

    Ov000_HidePlanes(1, 0xc);
    Ov000_UpdateScreens();
    GXS_SetGraphicsMode(0);
    REG_DB_BG2CNT = (REG_DB_BG2CNT & 0x43) | 0x104;
    REG_DB_BG3CNT = (REG_DB_BG3CNT & 0x43) | 0x310;
    MI_CpuClearFast(Layer_GetMap(7), 0x800);
    MI_CpuClearFast(Layer_GetMap(8), 0x800);
    DC_StoreAll();

    func_0201b948(&a);
    a.file = func_02006cbc(data_ov016_02280044, 4);
    a.layer = 7;
    a.x = 0;
    a.y = 0;
    a.map = 0;
    a.tileOffset = 0;
    a.paletteOffset = 0xc0;
    a.useExtendedPalette = 0;
    GraphicsLoad_Run(&a);
    func_02006c94(a.file);

    func_0201b948(&b);
    b.file = func_02006cbc(data_ov016_0228005c, 4);
    b.layer = 8;
    b.paletteOffset = 0;
    GraphicsLoad_Run(&b);
    b.layer = 8;
    b.paletteOffset = 0x20;
    GraphicsLoad_Run(&b);
    b.layer = 3;
    b.paletteOffset = 0x40;
    GraphicsLoad_Run(&b);
    func_02006c94(b.file);

    REG_BG2CNT = (REG_BG2CNT & 0x43) | 0x600;
    REG_BG3CNT = (REG_BG3CNT & 0x43) | 0x700;
    MI_CpuClearFast(G2_GetBG3CharPtr(), 0x40);
    MI_CpuClearFast(G2_GetBG3ScrPtr(), 0x800);
    MI_CpuClearFast(G2_GetBG2ScrPtr(), 0x800);

    func_0201b948(&c);
    c.file = func_02006cbc(data_ov016_0228007c, 4);
    c.layer = 2;
    c.x = 0;
    c.y = 0;
    c.map = -1;
    c.tileOffset = data_ov000_02273fbc.unk128;
    c.paletteOffset = 0x1c0;
    c.useExtendedPalette = 0;
    GraphicsLoad_Run(&c);
    data_ov000_02273fbc.unk110 = c.file;
    MI_CpuClearFast(Layer_GetMap(2), 0x800);
    REG_BG2CNT = (REG_BG2CNT & ~3) | 1;
    REG_BG3CNT &= ~3;
    if (data_ov000_02273fbc.iconAnimations) {
        func_0201bae8(story->iconAnimations, story->icons, story->iconsLoaded);
    }
    files = data_ov016_0227f62c;
    func_0201c150();
    func_0201b978(&story->iconAnimations, &story->iconCells, story->icons, 0x1f800, 0x40, 2, files.paths, 0, 0x20, story->iconsLoaded);
    MI_CpuClearFast(Layer_GetMap(8), 0x800);
    MI_CpuClearFast(Layer_GetTiles(8), 0x20);
    func_0201329c(func_ov016_02277320());
    if (!func_020137a8() && !func_02013674()) {
        func_ov000_021bdfc0();
    } else {
        func_ov000_021bf038(0);
    }
    REG_DB_BG2OFS = 0x1c00000;
    REG_DB_BG3OFS = 0x1c00000;
    REG_DB_BG1CNT = (REG_DB_BG1CNT & ~3) | 2;
    REG_DB_BG2CNT = (REG_DB_BG2CNT & ~3) | 1;
    REG_DB_BG3CNT &= ~3;
    REG_BG0CNT = (REG_BG0CNT & ~3) | 3;
    REG_BG1CNT &= ~3;
    REG_BG2CNT = (REG_BG2CNT & ~3) | 1;
    REG_BG3CNT &= ~3;
    Ov000_HidePlanes(1, 4);
    return 1;
}
