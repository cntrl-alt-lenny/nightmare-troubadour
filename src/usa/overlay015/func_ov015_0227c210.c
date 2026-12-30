#include "../game/background_load.h"
#include <nitro/mi.h>

typedef unsigned char u8;
extern void *func_02006cbc(const char *name, int align);

typedef struct {
    void *unk0;
    u8 pad4[0x38];
} Unk0226b988;

extern Unk0226b988 data_ov015_022827f8;
extern const char data_ov015_02280fa0[];
extern void func_02006c94(void *arg0);

void func_ov015_0227c210(void *arg0) {
    GraphicsLoadRequest load;

    MI_CpuClear32(&data_ov015_022827f8, sizeof(data_ov015_022827f8));
    data_ov015_022827f8.unk0 = arg0;
    func_0201b948(&load);
    load.file = func_02006cbc(data_ov015_02280fa0, 4);
    load.layer = 6;
    load.x = 0;
    load.y = 0;
    load.map = -1;
    load.tileOffset = -1;
    load.paletteOffset = 0x400;
    load.extendedSlot = 3;
    load.useExtendedPalette = 1;
    GraphicsLoad_Run(&load);
    func_02006c94(load.file);
}
