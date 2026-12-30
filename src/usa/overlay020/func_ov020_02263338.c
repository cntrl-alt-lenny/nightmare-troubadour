#include "../game/ov020_banner.h"
#include "../game/background_load.h"

extern const char data_ov020_0227cac8[];
extern void *func_02006cbc(const char *path, int mode);
extern void func_02006c94(void *arg0);

void func_ov020_02263338(Ov020Banner *banner) {
    GraphicsLoadRequest load;
    void *file;

    banner->mode = 0;
    banner->index = 0;
    banner->step = 0;
    file = func_02006cbc(data_ov020_0227cac8, 4);
    func_0201b948(&load);
    load.file = file;
    load.map = -1;
    load.tileOffset = -1;
    load.layer = 7;
    load.useExtendedPalette = 1;
    load.extendedSlot = 2;
    load.paletteOffset = 0x200;
    GraphicsLoad_Run(&load);
    func_0201b948(&load);
    load.map = -1;
    load.tileOffset = -1;
    load.layer = 8;
    load.useExtendedPalette = 1;
    load.extendedSlot = 3;
    load.file = file;
    load.paletteOffset = 0x200;
    GraphicsLoad_Run(&load);
    func_02006c94(load.file);
}
