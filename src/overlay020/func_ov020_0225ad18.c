#include "game/background_load.h"

extern void *func_02006d98(const char *path, int mode);
extern void func_02006d70(void *arg0);
extern char data_ov020_0227e7a0[];

void func_ov020_0225ad18(void) {
    GraphicsLoadRequest load;
    void *file;

    file = func_02006d98(data_ov020_0227e7a0, 4);
    func_0201bafc(&load);
    load.file = file;
    load.layer = 9;
    load.tileOffset = 0x800;
    load.paletteOffset = 0x40;
    GraphicsLoad_Run(&load);
    func_02006d70(file);
}
