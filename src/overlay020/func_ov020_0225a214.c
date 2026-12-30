#include "game/background_load.h"

extern const char data_ov020_0227e78c[];
extern void *func_02006d98(const char *path, int mode);
extern void func_02006d70(void *arg0);

void func_ov020_0225a214(void) {
    GraphicsLoadRequest load;
    void *file = func_02006d98(data_ov020_0227e78c, 4);

    func_0201bafc(&load);
    load.layer = 9;
    load.file = file;
    load.tileOffset = 0x400;
    load.useExtendedPalette = 1;
    load.paletteOffset = 0x200;
    GraphicsLoad_Run(&load);
    func_02006d70(file);
}
