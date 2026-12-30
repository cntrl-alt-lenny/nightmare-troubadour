#include "../game/background_load.h"

extern const char *data_ov020_0227b698[];
extern const char data_ov020_0227cd0c[];
extern int OS_SPrintf(char *dst, const char *format, ...);
extern void *func_02006cbc(const char *path, int mode);
extern void func_02006c94(void *arg0);

void func_ov020_02268a00(void *unused, int slot, int action) {
    char path[0x20];
    GraphicsLoadRequest load;
    void *file;

    OS_SPrintf(path, data_ov020_0227cd0c, data_ov020_0227b698[action]);
    file = func_02006cbc(path, 4);
    func_0201b948(&load);
    load.file = file;
    load.layer = 9;
    load.tileOffset = (slot << 12) + 0x1800;
    load.paletteOffset = -1;
    GraphicsLoad_Run(&load);
    func_02006c94(file);
}
