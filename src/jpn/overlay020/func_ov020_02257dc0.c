#include "../game/background_load.h"

extern const char data_ov020_0227c148[];
extern void *func_02006c8c(const char *path, int mode);
extern void func_02006c64(void *arg0);

void func_ov020_02257dc0(void) {
    GraphicsLoadRequest load;
    void *file = func_02006c8c(data_ov020_0227c148, 4);

    func_0201b900(&load);
    load.layer = 9;
    load.file = file;
    load.tileOffset = 0x400;
    load.useExtendedPalette = 1;
    load.paletteOffset = 0x200;
    GraphicsLoad_Run(&load);
    func_02006c64(file);
}
