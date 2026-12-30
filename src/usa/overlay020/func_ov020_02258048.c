#include "../game/background_load.h"

extern const char data_ov020_0227c3e8[];
extern void *func_02006cbc(const char *path, int mode);
extern void func_02006c94(void *arg0);

void func_ov020_02258048(void) {
    GraphicsLoadRequest load;
    void *file = func_02006cbc(data_ov020_0227c3e8, 4);

    func_0201b948(&load);
    load.layer = 9;
    load.file = file;
    load.tileOffset = 0x400;
    load.useExtendedPalette = 1;
    load.paletteOffset = 0x200;
    GraphicsLoad_Run(&load);
    func_02006c94(file);
}
