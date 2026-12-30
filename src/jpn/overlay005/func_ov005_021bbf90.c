#include "../game/background_load.h"
#include "../game/ov005_shared.h"

extern int OS_SPrintf(char *dst, const char *format, ...);
extern void *func_02006c8c(const char *path, int mode);
extern void func_02006c64(void *arg0);
extern char data_ov005_021be3e0[];

int func_ov005_021bbf90(void *unused) {
    char path[32];
    GraphicsLoadRequest load;
    void *file;

    OS_SPrintf(path, data_ov005_021be3e0);
    file = func_02006c8c(path, 4);
    func_0201b900(&load);
    load.file = file;
    load.layer = 8;
    load.map = -1;
    load.tileOffset = 0x3dc0;
    load.paletteOffset = 0x1a0;
    GraphicsLoad_Run(&load);
    func_02006c64(file);
    return 1;
}
