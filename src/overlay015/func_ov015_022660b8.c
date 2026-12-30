#include "game/background_load.h"

typedef struct {
    const char *path[3];
} PathTable;

extern const PathTable data_ov015_02269f70;
extern void *func_02006d98(const char *path, int mode);
extern void func_02006d70(void *arg0);

void func_ov015_022660b8(int index) {
    GraphicsLoadRequest load;
    PathTable paths = data_ov015_02269f70;

    func_0201bafc(&load);
    if (index >= 2) {
        index = 2;
    }
    load.file = func_02006d98(paths.path[index], 4);
    load.layer = 6;
    load.map = -1;
    load.tileOffset = -1;
    load.paletteOffset = 0x80;
    load.useExtendedPalette = 0;
    GraphicsLoad_Run(&load);
    func_02006d70(load.file);
}
