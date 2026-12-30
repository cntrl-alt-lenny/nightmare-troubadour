#include "game/ov020_dialog.h"
#include "game/background_load.h"

typedef struct {
    const char *path;
    int tileOffset;
} SpriteFile;

extern void *func_02006d98(const char *path, int mode);
extern void func_02006d70(void *arg0);
extern SpriteFile data_ov020_0227ea78[];

void func_ov020_02261c9c(Ov020Dialog *unused) {
    GraphicsLoadRequest load;
    unsigned int i;

    for (i = 0; i < 14; i++) {
        func_0201bafc(&load);
        load.file = func_02006d98(data_ov020_0227ea78[i].path, 4);
        load.layer = 9;
        load.tileOffset = data_ov020_0227ea78[i].tileOffset;
        load.paletteOffset = -1;
        GraphicsLoad_Run(&load);
        func_02006d70(load.file);
    }
}
