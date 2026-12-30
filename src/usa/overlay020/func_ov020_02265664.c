#include "../game/background_load.h"
#include "../game/ov020_shared.h"

extern const char data_ov020_0227cb28[];
extern const char data_ov020_0227cb40[];
extern int func_ov020_022688e4(unsigned short *active);
extern void *func_02006cbc(const char *path, int mode);
extern void func_02006c94(void *arg0);

void func_ov020_02265664(void) {
    GraphicsLoadRequest load;
    void *file;

    func_0201b948(&load);
    if (func_ov020_022688e4(&data_ov020_022810c8.active) != 0) {
        file = func_02006cbc(data_ov020_0227cb28, 4);
        load.paletteOffset = -1;
    } else {
        file = func_02006cbc(data_ov020_0227cb40, 4);
        load.paletteOffset = 0x60;
    }
    load.file = file;
    load.layer = 9;
    load.tileOffset = 0x8f00;
    GraphicsLoad_Run(&load);
    func_02006c94(file);
}
