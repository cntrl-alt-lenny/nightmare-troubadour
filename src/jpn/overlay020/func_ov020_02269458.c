#include "../game/ov020_status.h"
#include "../game/background_load.h"

extern const char *data_ov020_0227b460[];
extern const char data_ov020_0227cba4[];
extern int OS_SPrintf(char *dst, const char *format, ...);
extern void *func_02006c8c(const char *path, int mode);
extern void func_02006c64(void *arg0);

void func_ov020_02269458(Ov020CardInfo *info, int attribute) {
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
    OS_SPrintf(path, data_ov020_0227cba4, data_ov020_0227b460[attribute - 1]);
    file = func_02006c8c(path, 4);
    func_0201b900(&load);
    load.file = file;
    load.layer = 5;
    load.map = -1;
    load.tileOffset = 0x300;
    load.paletteOffset = 0x100;
    GraphicsLoad_Run(&load);
    func_02006c64(file);
}
