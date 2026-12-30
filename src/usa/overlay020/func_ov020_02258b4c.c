#include "../game/background_load.h"

extern void *func_02006cbc(const char *path, int mode);
extern void func_02006c94(void *arg0);
extern char data_ov020_0227c3fc[];

void func_ov020_02258b4c(void) {
    GraphicsLoadRequest load;
    void *file;

    file = func_02006cbc(data_ov020_0227c3fc, 4);
    func_0201b948(&load);
    load.file = file;
    load.layer = 9;
    load.tileOffset = 0x800;
    load.paletteOffset = 0x40;
    GraphicsLoad_Run(&load);
    func_02006c94(file);
}
