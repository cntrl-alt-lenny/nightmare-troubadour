#include "game/background_load.h"

typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
} Ov020CardInfo;

extern const char *data_ov020_0227da6c[];
extern const char data_ov020_0227f224[];
extern int OS_SPrintf(char *dst, const char *format, ...);
extern void *func_02006d98(const char *path, int mode);
extern void func_02006d70(void *arg0);

void func_ov020_0226bb08(Ov020CardInfo *info, int icon) {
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
    OS_SPrintf(path, data_ov020_0227f224, data_ov020_0227da6c[icon - 1]);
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
