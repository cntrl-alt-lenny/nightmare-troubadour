#include "../game/background_load.h"
#include "../game/scene2d.h"

typedef unsigned int u32;

extern const char data_ov021_0227922c[];
extern const char data_ov021_02279244[];
extern const char data_ov021_02279258[];
extern const char data_ov021_02279270[];
extern const char data_ov021_02279288[];
extern void *func_02006cbc(const char *path, int mode);
extern void func_02006c94(void *arg0);

static inline int GetVisiblePlane(void) {
    return (REG_DISPCNT & 0x1f00) >> 8;
}

static inline void SetVisiblePlane(int plane) {
    REG_DISPCNT = (REG_DISPCNT & ~0x1f00) | (plane << 8);
}

static inline int GetVisiblePlaneSub(void) {
    return (REG_DB_DISPCNT & 0x1f00) >> 8;
}

static inline void SetVisiblePlaneSub(int plane) {
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | (plane << 8);
}

void func_ov021_02278af8(void) {
    GraphicsLoadRequest load;

    func_0201b948(&load);
    load.file = func_02006cbc(data_ov021_0227922c, 4);
    load.layer = 4;
    load.map = 0;
    load.tileOffset = 0x10000;
    load.useExtendedPalette = 1;
    load.paletteOffset = 0x600;
    GraphicsLoad_Run(&load);
    load.layer = 9;
    GraphicsLoad_Run(&load);
    func_02006c94(load.file);

    func_0201b948(&load);
    load.file = func_02006cbc(data_ov021_02279244, 4);
    load.layer = 9;
    load.map = 0;
    load.tileOffset = 0x12000;
    load.useExtendedPalette = 1;
    load.paletteOffset = -1;
    GraphicsLoad_Run(&load);
    func_02006c94(load.file);

    func_0201b948(&load);
    load.file = func_02006cbc(data_ov021_02279258, 4);
    load.layer = 9;
    load.map = 0;
    load.tileOffset = 0;
    load.useExtendedPalette = 1;
    load.paletteOffset = -1;
    GraphicsLoad_Run(&load);
    func_02006c94(load.file);

    func_0201b948(&load);
    load.file = func_02006cbc(data_ov021_02279270, 4);
    load.layer = 9;
    load.map = 0;
    load.tileOffset = 0x4000;
    load.useExtendedPalette = 1;
    load.paletteOffset = -1;
    GraphicsLoad_Run(&load);
    func_02006c94(load.file);

    func_0201b948(&load);
    load.file = func_02006cbc(data_ov021_02279288, 4);
    load.layer = 4;
    load.map = 0;
    load.tileOffset = 0x14c00;
    load.useExtendedPalette = 1;
    load.paletteOffset = 0xa00;
    GraphicsLoad_Run(&load);
    load.layer = 9;
    GraphicsLoad_Run(&load);
    func_02006c94(load.file);

    SetVisiblePlane(GetVisiblePlane() | 0x10);
    SetVisiblePlaneSub(GetVisiblePlaneSub() | 0x10);
}
