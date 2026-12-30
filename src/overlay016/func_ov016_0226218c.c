#include "game/background_load.h"
#include "game/memory_clear.h"
#include "game/ov000_shared.h"

extern u16 *Layer_GetMap(int layer);
extern const char data_ov016_0226903c[];
extern const char data_ov016_0226905c[];
extern void *func_02006d98(const char *name, int align);
extern void func_02006d70(void *arg0);
extern void *G2_GetBG3CharPtr(void);
extern void *G2_GetBG3ScrPtr(void);
extern void *G2_GetBG2ScrPtr(void);

int func_ov016_0226218c(void) {
    GraphicsLoadRequest load;
    GraphicsLoadRequest screen;

    func_0201bafc(&load);
    load.file = func_02006d98(data_ov016_0226903c, 4);
    load.layer = 3;
    load.paletteOffset = 0x40;
    GraphicsLoad_Run(&load);
    func_02006d70(load.file);

    REG_BG2CNT = (REG_BG2CNT & 0x43) | 0x600;
    REG_BG3CNT = (REG_BG3CNT & 0x43) | 0x700;

    MI_CpuClearFast(G2_GetBG3CharPtr(), 0x40);
    MI_CpuClearFast(G2_GetBG3ScrPtr(), 0x800);
    MI_CpuClearFast(G2_GetBG2ScrPtr(), 0x800);

    func_0201bafc(&screen);
    screen.file = func_02006d98(data_ov016_0226905c, 4);
    screen.layer = 2;
    screen.x = 0;
    screen.y = 0;
    screen.map = -1;
    screen.tileOffset = data_ov000_0225cf5c.unk128;
    screen.paletteOffset = 0x1c0;
    screen.useExtendedPalette = 0;
    GraphicsLoad_Run(&screen);
    data_ov000_0225cf5c.unk110 = screen.file;

    MI_CpuClearFast(Layer_GetMap(2), 0x800);
    REG_BG2CNT = (REG_BG2CNT & ~3) | 1;
    REG_BG3CNT &= ~3;
    return 1;
}
