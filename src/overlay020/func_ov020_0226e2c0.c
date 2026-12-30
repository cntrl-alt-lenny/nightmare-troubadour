#include "game/background_load.h"
#include "game/shared_scene.h"

extern const char data_ov020_0227f288[];
extern const char data_ov020_0227f448[];
extern const char data_ov020_0227f44c[];
extern const char data_ov020_0227f454[];
extern const char data_ov020_0227f470[];
extern int OS_SPrintf(char *dst, const char *format, ...);
extern void *func_02006d98(const char *path, int mode);
extern void func_02006d70(void *arg0);

void func_ov020_0226e2c0(void *unused, int kind, int number) {
    char path[32];
    GraphicsLoadRequest load;
    const char *name = 0;
    void *file;

    if (gSharedState.duelType == 3) {
        switch (kind) {
        case 1:
            name = data_ov020_0227f448;
            break;
        case 2:
        case 3:
            name = data_ov020_0227f44c;
            break;
        }
        OS_SPrintf(path, data_ov020_0227f454, name, number);
    } else {
        switch (kind) {
        case 1:
            name = data_ov020_0227f448;
            break;
        case 2:
            name = data_ov020_0227f44c;
            break;
        case 3:
            name = data_ov020_0227f288;
            break;
        }
        OS_SPrintf(path, data_ov020_0227f470, name, number);
    }
    file = func_02006d98(path, 4);
    func_0201bafc(&load);
    load.file = file;
    load.layer = 4;
    load.tileOffset = 0x5080;
    load.paletteOffset = 0;
    GraphicsLoad_Run(&load);
    func_02006d70(file);
}
