#include "../game/ov020_status.h"
#include "../game/background_load.h"

extern const char *data_ov020_0227b6f4[];
extern const char data_ov020_0227ce44[];
extern int OS_SPrintf(char *dst, const char *format, ...);
extern void *func_02006cbc(const char *path, int mode);
extern void func_02006c94(void *arg0);

void func_ov020_022696ec(Ov020CardInfo *info, int attribute) {
    char path[0x20];
    GraphicsLoadRequest load;
    void *file;

    if (attribute == 0) {
        return;
    }
    if (info->unk4 == attribute) {
        return;
    }
    info->unk4 = attribute;
    OS_SPrintf(path, data_ov020_0227ce44, data_ov020_0227b6f4[attribute - 1]);
    file = func_02006cbc(path, 4);
    func_0201b948(&load);
    load.file = file;
    load.layer = 5;
    load.map = -1;
    load.tileOffset = 0x300;
    load.paletteOffset = 0x100;
    GraphicsLoad_Run(&load);
    func_02006c94(file);
}
