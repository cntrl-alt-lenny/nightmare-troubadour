#include "../game/ov020_status.h"
#include "../game/background_load.h"

extern const char *data_ov020_0227b6f4[];
extern const char *data_ov020_0227b718[];
extern const char data_ov020_0227ce44[];
extern const char data_ov020_0227ce5c[];
extern int OS_SPrintf(char *dst, const char *format, ...);
extern void *func_02006cbc(const char *path, int mode);
extern void func_02006c94(void *arg0);

void func_ov020_02269610(Ov020CardInfo *info, int choice) {
    char path[0x20];
    GraphicsLoadRequest load;
    void *file;

    if (choice == 0) {
        return;
    }
    if (info->unkC == choice) {
        return;
    }
    info->unkC = choice;
    if (choice < 7) {
        OS_SPrintf(path, data_ov020_0227ce44, data_ov020_0227b6f4[choice - 1]);
    } else {
        OS_SPrintf(path, data_ov020_0227ce5c, data_ov020_0227b718[choice - 8]);
    }
    file = func_02006cbc(path, 4);
    func_0201b948(&load);
    load.file = file;
    load.layer = 5;
    load.map = -1;
    load.tileOffset = 0x380;
    load.paletteOffset = 0x140;
    GraphicsLoad_Run(&load);
    func_02006c94(file);
}
