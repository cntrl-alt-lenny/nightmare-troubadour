#include "../game/ov020_dialog.h"
#include "../game/background_load.h"

typedef struct {
    const char *path;
    int tileOffset;
} SpriteFile;

extern void *func_02006cbc(const char *path, int mode);
extern void func_02006c94(void *arg0);
extern SpriteFile data_ov020_0227c6d0[];

void func_ov020_0225f988(Ov020Dialog *unused) {
    GraphicsLoadRequest load;
    unsigned int i;

    for (i = 0; i < 14; i++) {
        func_0201b948(&load);
        load.file = func_02006cbc(data_ov020_0227c6d0[i].path, 4);
        load.layer = 9;
        load.tileOffset = data_ov020_0227c6d0[i].tileOffset;
        load.paletteOffset = -1;
        GraphicsLoad_Run(&load);
        func_02006c94(load.file);
    }
}
