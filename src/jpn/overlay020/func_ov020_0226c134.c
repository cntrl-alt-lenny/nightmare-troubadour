#include "../game/ov020_status.h"
#include "../game/background_load.h"

typedef struct {
    const char *path;
    int offset;
} StatusPicture;

extern const StatusPicture data_ov020_0227b4d8[12];
extern void *func_02006c8c(const char *path, int mode);
extern void func_02006c64(void *arg0);

void func_ov020_0226c134(Ov020DuelStatus *unused) {
    GraphicsLoadRequest load;
    int i;
    void *file;

    for (i = 0; i < sizeof(data_ov020_0227b4d8) / sizeof(data_ov020_0227b4d8[0]); i++) {
        file = func_02006c8c(data_ov020_0227b4d8[i].path, 4);
        func_0201b900(&load);
        load.layer = 4;
        load.tileOffset = data_ov020_0227b4d8[i].offset;
        load.file = file;
        load.paletteOffset = -(i > 0);
        GraphicsLoad_Run(&load);
        func_02006c64(file);
    }
}
