#include "../game/background_load.h"
#include "../game/ov020_shared.h"

extern const char data_ov020_0227c888[];
extern const char data_ov020_0227c8a0[];
extern int func_ov020_02268650(unsigned short *active);
extern void *func_02006c8c(const char *path, int mode);
extern void func_02006c64(void *arg0);

void func_ov020_022653d0(void) {
    GraphicsLoadRequest load;
    void *file;

    func_0201b900(&load);
    if (func_ov020_02268650(&data_ov020_02280e28.active) != 0) {
        file = func_02006c8c(data_ov020_0227c888, 4);
        load.paletteOffset = -1;
    } else {
        file = func_02006c8c(data_ov020_0227c8a0, 4);
        load.paletteOffset = 0x60;
    }
    load.file = file;
    load.layer = 9;
    load.tileOffset = 0x8f00;
    GraphicsLoad_Run(&load);
    func_02006c64(file);
}
