#include "../game/background_load.h"

extern void *func_02006c8c(const char *path, int mode);
extern void func_02006c64(void *arg0);
extern char data_ov020_0227c15c[];

void func_ov020_022588c4(void) {
    GraphicsLoadRequest load;
    void *file;

    file = func_02006c8c(data_ov020_0227c15c, 4);
    func_0201b900(&load);
    load.file = file;
    load.layer = 9;
    load.tileOffset = 0x800;
    load.paletteOffset = 0x40;
    GraphicsLoad_Run(&load);
    func_02006c64(file);
}
