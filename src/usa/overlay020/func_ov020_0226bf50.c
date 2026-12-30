#include "../game/background_load.h"
#include "../game/shared_scene.h"

extern const char data_ov020_0227cee0[];
extern const char data_ov020_0227d094[];
extern const char data_ov020_0227d098[];
extern const char data_ov020_0227d0a0[];
extern const char data_ov020_0227d0b8[];
extern int OS_SPrintf(char *dst, const char *format, ...);
extern void *func_02006cbc(const char *path, int mode);
extern void func_02006c94(void *arg0);

void func_ov020_0226bf50(void *unused, int kind, int number) {
    char path[32];
    GraphicsLoadRequest load;
    const char *name = 0;
    void *file;

    if (gSharedState.duelType == 3) {
        switch (kind) {
        case 1:
            name = data_ov020_0227d094;
            break;
        case 2:
        case 3:
            name = data_ov020_0227d098;
            break;
        }
        OS_SPrintf(path, data_ov020_0227d0a0, name, number);
    } else {
        switch (kind) {
        case 1:
            name = data_ov020_0227d094;
            break;
        case 2:
            name = data_ov020_0227d098;
            break;
        case 3:
            name = data_ov020_0227cee0;
            break;
        }
        OS_SPrintf(path, data_ov020_0227d0b8, name, number);
    }
    file = func_02006cbc(path, 4);
    func_0201b948(&load);
    load.file = file;
    load.layer = 4;
    load.tileOffset = 0x5080;
    load.paletteOffset = 0;
    GraphicsLoad_Run(&load);
    func_02006c94(file);
}
