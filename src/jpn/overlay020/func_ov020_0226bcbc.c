#include "../game/background_load.h"
#include "../game/shared_scene.h"

extern const char data_ov020_0227cc40[];
extern const char data_ov020_0227cdf4[];
extern const char data_ov020_0227cdf8[];
extern const char data_ov020_0227ce00[];
extern const char data_ov020_0227ce18[];
extern int OS_SPrintf(char *dst, const char *format, ...);
extern void *func_02006c8c(const char *path, int mode);
extern void func_02006c64(void *arg0);

void func_ov020_0226bcbc(void *unused, int kind, int number) {
    char path[32];
    GraphicsLoadRequest load;
    const char *name = 0;
    void *file;

    if (gSharedState.duelType == 3) {
        switch (kind) {
        case 1:
            name = data_ov020_0227cdf4;
            break;
        case 2:
        case 3:
            name = data_ov020_0227cdf8;
            break;
        }
        OS_SPrintf(path, data_ov020_0227ce00, name, number);
    } else {
        switch (kind) {
        case 1:
            name = data_ov020_0227cdf4;
            break;
        case 2:
            name = data_ov020_0227cdf8;
            break;
        case 3:
            name = data_ov020_0227cc40;
            break;
        }
        OS_SPrintf(path, data_ov020_0227ce18, name, number);
    }
    file = func_02006c8c(path, 4);
    func_0201b900(&load);
    load.file = file;
    load.layer = 4;
    load.tileOffset = 0x5080;
    load.paletteOffset = 0;
    GraphicsLoad_Run(&load);
    func_02006c64(file);
}
