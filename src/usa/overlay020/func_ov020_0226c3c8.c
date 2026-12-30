#include "../game/ov020_status.h"
#include "../game/background_load.h"

typedef struct {
    const char *path;
    int offset;
} StatusPicture;

extern const StatusPicture data_ov020_0227b76c[12];
extern void *func_02006cbc(const char *path, int mode);
extern void func_02006c94(void *arg0);

void func_ov020_0226c3c8(Ov020DuelStatus *unused) {
    GraphicsLoadRequest load;
    int i;
    void *file;

    for (i = 0; i < sizeof(data_ov020_0227b76c) / sizeof(data_ov020_0227b76c[0]); i++) {
        file = func_02006cbc(data_ov020_0227b76c[i].path, 4);
        func_0201b948(&load);
        load.layer = 4;
        load.tileOffset = data_ov020_0227b76c[i].offset;
        load.file = file;
        load.paletteOffset = -(i > 0);
        GraphicsLoad_Run(&load);
        func_02006c94(file);
    }
}
