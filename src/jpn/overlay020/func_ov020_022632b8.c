#include "../game/scene2d.h"
#include "../game/background_load.h"
#include "../game/save.h"

extern const char data_ov020_0227c840[];
extern const char data_ov020_0227c858[];
extern void *func_02006c8c(const char *path, int mode);
extern void func_02006c64(void *arg0);

void func_ov020_022632b8(void *arg0) {
    GraphicsLoadRequest load;
    u32 planes;

    REG_DB_BG1OFS = 0;
    REG_DB_BG1CNT = (REG_DB_BG1CNT & ~3) | 3;
    REG_DB_BG1CNT = (REG_DB_BG1CNT & 0x43) | 0x184;
    func_0201b900(&load);
    load.file = func_02006c8c(gSave.unk4_3 ? data_ov020_0227c840 : data_ov020_0227c858, 4);
    load.layer = 6;
    load.map = 0;
    load.tileOffset = 0x1400;
    load.useExtendedPalette = 1;
    load.extendedSlot = 1;
    load.paletteOffset = 0;
    GraphicsLoad_Run(&load);
    func_02006c64(load.file);
    planes = (REG_DB_DISPCNT & 0x1f00) >> 8;
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | ((planes | 2) << 8);
}
