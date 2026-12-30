#include "game/background_load.h"
#include "game/save.h"
#include "game/shared_scene.h"

extern int data_02094cf8[];
extern const char data_ov021_022621c0[];
extern const char data_ov021_022621dc[];
extern const char data_ov021_022621f8[];
extern const char data_ov021_02262210[];

extern int OS_SPrintf(char *dst, const char *format, ...);
extern int func_020070d0(const char *path);
extern void *func_02006d98(const char *path, int mode);
extern void func_02006d70(void *arg0);

void func_ov021_022619a4(int side) {
    char path[0x20];
    GraphicsLoadRequest load;
    void *file;
    int id = data_02094cf8[gSharedState.player ^ side];

    if (id == 0) {
        if (side != 0) {
            OS_SPrintf(path, data_ov021_022621c0, 0x63, gSharedState.unkb90[1] + 1);
        } else {
            OS_SPrintf(path, data_ov021_022621dc, 0, gSave.nameLanguage + 1);
        }
    } else {
        OS_SPrintf(path, data_ov021_022621f8, id);
        if (!func_020070d0(path)) {
            OS_SPrintf(path, data_ov021_02262210);
        }
    }
    file = func_02006d98(path, 4);
    func_0201bafc(&load);
    load.file = file;
    load.layer = 4;
    load.tileOffset = side * 0x1000 + 0x12c00;
    load.useExtendedPalette = 1;
    load.paletteOffset = 0x800;
    GraphicsLoad_Run(&load);
    load.layer = 9;
    GraphicsLoad_Run(&load);
    func_02006d70(file);
}
