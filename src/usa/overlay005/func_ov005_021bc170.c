#include "../game/background_load.h"
#include "../game/ov005_shared.h"

extern int OS_SPrintf(char *dst, const char *format, ...);
extern void *func_02006cbc(const char *path, int mode);
extern void func_02006c94(void *arg0);
extern char data_ov005_021be5c0[];

int func_ov005_021bc170(void *unused) {
    char path[32];
    GraphicsLoadRequest load;
    void *file;

    OS_SPrintf(path, data_ov005_021be5c0);
    file = func_02006cbc(path, 4);
    func_0201b948(&load);
    load.file = file;
    load.layer = 8;
    load.map = -1;
    load.tileOffset = 0x3dc0;
    load.paletteOffset = 0x1a0;
    GraphicsLoad_Run(&load);
    func_02006c94(file);
    return 1;
}
