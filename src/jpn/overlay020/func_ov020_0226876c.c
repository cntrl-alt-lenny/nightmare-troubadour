#include "../game/background_load.h"

extern const char *data_ov020_0227b404[];
extern const char data_ov020_0227ca6c[];
extern int OS_SPrintf(char *dst, const char *format, ...);
extern void *func_02006c8c(const char *path, int mode);
extern void func_02006c64(void *arg0);

void func_ov020_0226876c(void *unused, int slot, int action) {
    char path[0x20];
    GraphicsLoadRequest load;
    void *file;

    OS_SPrintf(path, data_ov020_0227ca6c, data_ov020_0227b404[action]);
    file = func_02006c8c(path, 4);
    func_0201b900(&load);
    load.file = file;
    load.layer = 9;
    load.tileOffset = (slot << 12) + 0x1800;
    load.paletteOffset = -1;
    GraphicsLoad_Run(&load);
    func_02006c64(file);
}
