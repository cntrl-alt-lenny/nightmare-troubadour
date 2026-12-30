#include "../game/ov020_status.h"
#include "../game/background_load.h"

extern const char *data_ov020_0227b448[];
extern const char data_ov020_0227cbd4[];
extern int OS_SPrintf(char *dst, const char *format, ...);
extern void *func_02006c8c(const char *path, int mode);
extern void func_02006c64(void *arg0);

void func_ov020_02269508(Ov020CardInfo *info, int icon) {
    char path[0x20];
    GraphicsLoadRequest load;
    void *file;

    if (icon == 0) {
        return;
    }
    if (info->unk8 == icon + 21) {
        return;
    }
    info->unk8 = icon + 21;
    OS_SPrintf(path, data_ov020_0227cbd4, data_ov020_0227b448[icon - 1]);
    file = func_02006c8c(path, 4);
    func_0201b900(&load);
    load.file = file;
    load.layer = 5;
    load.map = -1;
    load.tileOffset = 0x280;
    load.paletteOffset = 0xe0;
    GraphicsLoad_Run(&load);
    func_02006c64(file);
}
