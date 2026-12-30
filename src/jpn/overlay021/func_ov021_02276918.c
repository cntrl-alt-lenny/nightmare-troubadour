#include "../game/background_load.h"
#include "../game/scene2d.h"

typedef unsigned int u32;

extern const char data_ov021_0227704c[];
extern const char data_ov021_02277064[];
extern const char data_ov021_02277078[];
extern const char data_ov021_02277090[];
extern const char data_ov021_022770a8[];
extern void *func_02006c8c(const char *path, int mode);
extern void func_02006c64(void *arg0);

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

void func_ov021_02276918(void) {
    GraphicsLoadRequest load;

    func_0201b900(&load);
    load.file = func_02006c8c(data_ov021_0227704c, 4);
    load.layer = 4;
    load.map = 0;
    load.tileOffset = 0x10000;
    load.useExtendedPalette = 1;
    load.paletteOffset = 0x600;
    GraphicsLoad_Run(&load);
    load.layer = 9;
    GraphicsLoad_Run(&load);
    func_02006c64(load.file);

    func_0201b900(&load);
    load.file = func_02006c8c(data_ov021_02277064, 4);
    load.layer = 9;
    load.map = 0;
    load.tileOffset = 0x12000;
    load.useExtendedPalette = 1;
    load.paletteOffset = -1;
    GraphicsLoad_Run(&load);
    func_02006c64(load.file);

    func_0201b900(&load);
    load.file = func_02006c8c(data_ov021_02277078, 4);
    load.layer = 9;
    load.map = 0;
    load.tileOffset = 0;
    load.useExtendedPalette = 1;
    load.paletteOffset = -1;
    GraphicsLoad_Run(&load);
    func_02006c64(load.file);

    func_0201b900(&load);
    load.file = func_02006c8c(data_ov021_02277090, 4);
    load.layer = 9;
    load.map = 0;
    load.tileOffset = 0x4000;
    load.useExtendedPalette = 1;
    load.paletteOffset = -1;
    GraphicsLoad_Run(&load);
    func_02006c64(load.file);

    func_0201b900(&load);
    load.file = func_02006c8c(data_ov021_022770a8, 4);
    load.layer = 4;
    load.map = 0;
    load.tileOffset = 0x14c00;
    load.useExtendedPalette = 1;
    load.paletteOffset = 0xa00;
    GraphicsLoad_Run(&load);
    load.layer = 9;
    GraphicsLoad_Run(&load);
    func_02006c64(load.file);

    SetVisiblePlane(GetVisiblePlane() | 0x10);
    SetVisiblePlaneSub(GetVisiblePlaneSub() | 0x10);
}
