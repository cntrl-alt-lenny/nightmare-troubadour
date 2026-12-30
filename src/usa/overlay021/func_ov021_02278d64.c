#include "../game/background_load.h"
#include "../game/scene2d.h"

typedef unsigned short u16;
typedef unsigned int u32;

extern const char data_ov021_022792a0[];
extern const char data_ov021_022792b8[];
extern void *func_02006cbc(const char *path, int mode);
extern void func_02006c94(void *arg0);

void func_ov021_02278d64(void) {
    REG_BG1OFS = 0;
    REG_BG1CNT = (REG_BG1CNT & ~3) | 3;
    REG_BG1CNT = (REG_BG1CNT & 0x43) | 0x8084;
    {
        GraphicsLoadRequest load;

        func_0201b948(&load);
        load.file = func_02006cbc(data_ov021_022792a0, 4);
        load.layer = 1;
        load.map = 0;
        load.tileOffset = 0;
        load.paletteOffset = 0;
        GraphicsLoad_Run(&load);
        func_02006c94(load.file);
    }
    REG_DB_BG1OFS = 0;
    REG_DB_BG1CNT = (REG_DB_BG1CNT & ~3) | 3;
    REG_DB_BG1CNT = (REG_DB_BG1CNT & 0x43) | 0x8084;
    {
        GraphicsLoadRequest load;

        func_0201b948(&load);
        load.file = func_02006cbc(data_ov021_022792b8, 4);
        load.layer = 6;
        load.map = 0;
        load.tileOffset = 0;
        load.paletteOffset = 0;
        GraphicsLoad_Run(&load);
        func_02006c94(load.file);
    }
    {
        u32 planes = (REG_DISPCNT & 0x1f00) >> 8;
        REG_DISPCNT = (REG_DISPCNT & ~0x1f00) | ((planes | 2) << 8);
    }
    {
        u32 planes = (REG_DB_DISPCNT & 0x1f00) >> 8;
        REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | ((planes | 2) << 8);
    }
}
