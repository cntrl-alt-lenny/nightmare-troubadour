#include "../game/background_load.h"

extern int OS_SPrintf(char *dst, const char *format, ...);
extern void *func_02006c8c(const char *path, int mode);
extern void func_02006c64(void *arg0);
extern char data_ov020_0227c870[];

void func_ov020_02265104(void *unused) {
    char path[32];
    GraphicsLoadRequest load;
    void *file;

    OS_SPrintf(path, data_ov020_0227c870);
    file = func_02006c8c(path, 4);
    func_0201b900(&load);
    load.file = file;
    load.layer = 9;
    load.tileOffset = 0x9f00;
    load.paletteOffset = -1;
    GraphicsLoad_Run(&load);
    func_02006c64(file);
}
