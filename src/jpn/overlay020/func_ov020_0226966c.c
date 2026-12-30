#include "../game/scene2d.h"
#include "../game/ov020_status.h"
#include "../game/background_load.h"
#include <nitro/mi.h>

extern void *func_02006c8c(const char *name, int align);
extern void func_02006c64(void *arg0);

extern const char data_ov020_0227cbec[];
extern const char data_ov020_0227cc04[];
extern const char data_ov020_0227cc1c[];
extern u16 data_0205fc08[];
extern unsigned short *G2S_GetBG0ScrPtr(void);
extern void GXS_LoadBGPltt(const void *src, unsigned int offset, unsigned int size);

void func_ov020_0226966c(Ov020CardInfo *info) {
    GraphicsLoadRequest first, second, third;
    void *file;
    u32 planes;
    u32 window;

    REG_DB_BG0OFS = 0;
    REG_DB_BG0CNT = (REG_DB_BG0CNT & ~3) | 3;
    REG_DB_BG0CNT = (REG_DB_BG0CNT & 0x43) | 4;
    MI_CpuClearFast(G2S_GetBG0ScrPtr(), 0x800);

    window = (REG_DB_WININ & ~0x3f) | 0xb;
    REG_DB_WININ = window | 0x20;
    window = (REG_DB_WINOUT & ~0x3f) | 0x1f;
    REG_DB_WINOUT = window | 0x20;
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0xe000) | 0x2000;
    REG_DB_WIN0H = 0xff;
    REG_DB_WIN0V = 0xb0c0;
    planes = (REG_DB_DISPCNT & 0x1f00) >> 8;
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | ((planes | 1) << 8);

    file = func_02006c8c(data_ov020_0227cbec, 4);
    func_0201b900(&first);
    first.layer = 5;
    first.map = -1;
    first.tileOffset = 0x40;
    first.paletteOffset = 0xa0;
    first.file = file;
    GraphicsLoad_Run(&first);
    func_02006c64(file);

    file = func_02006c8c(data_ov020_0227cc04, 4);
    func_0201b900(&second);
    second.layer = 5;
    second.map = -1;
    second.tileOffset = -1;
    second.paletteOffset = 0xc0;
    second.file = file;
    GraphicsLoad_Run(&second);
    func_02006c64(file);

    file = func_02006c8c(data_ov020_0227cc1c, 4);
    func_0201b900(&third);
    third.layer = 5;
    third.map = -1;
    third.tileOffset = 0x1e0;
    third.paletteOffset = 0x120;
    third.file = file;
    GraphicsLoad_Run(&third);
    func_02006c64(file);

    GXS_LoadBGPltt(data_0205fc08, 0, 0x20);
}
