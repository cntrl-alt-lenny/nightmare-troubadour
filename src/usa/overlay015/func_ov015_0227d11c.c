#include "../game/background_load.h"

typedef struct {
    const char *path[3];
} PathTable;

extern const PathTable data_ov015_02280e10;
extern void *func_02006cbc(const char *path, int mode);
extern void func_02006c94(void *arg0);

void func_ov015_0227d11c(int index) {
    GraphicsLoadRequest load;
    PathTable paths = data_ov015_02280e10;

    func_0201b948(&load);
    if (index >= 2) {
        index = 2;
    }
    load.file = func_02006cbc(paths.path[index], 4);
    load.layer = 6;
    load.map = -1;
    load.tileOffset = -1;
    load.paletteOffset = 0x80;
    load.useExtendedPalette = 0;
    GraphicsLoad_Run(&load);
    func_02006c94(load.file);
}
