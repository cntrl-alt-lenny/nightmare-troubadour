#include "game/ov020_status.h"
#include "game/background_load.h"

extern const char *data_ov020_0227daa8[];
extern const char data_ov020_0227f20c[];
extern int OS_SPrintf(char *dst, const char *format, ...);
extern void *func_02006d98(const char *path, int mode);
extern void func_02006d70(void *arg0);

void func_ov020_0226bbbc(Ov020CardInfo *info, int kind) {
    char path[0x20];
    GraphicsLoadRequest load;
    void *file;

    if (kind == 0 || info->unk8 == kind) {
        return;
    }
    info->unk8 = kind;
    OS_SPrintf(path, data_ov020_0227f20c, data_ov020_0227daa8[kind - 1]);
    file = func_02006d98(path, 4);
    func_0201bafc(&load);
    load.file = file;
    load.layer = 5;
    load.map = -1;
    load.tileOffset = 0x280;
    load.paletteOffset = 0xe0;
    GraphicsLoad_Run(&load);
    func_02006d70(file);
}
