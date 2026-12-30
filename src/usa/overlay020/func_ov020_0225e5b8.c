#include "../game/background_load.h"
#include "../game/ov020_dialog.h"
#include <nitro/g2.h>

extern void *func_02006cbc(const char *path, int mode);
extern void func_02006c94(void *arg0);
extern void MIi_CpuCopyFast(const void *src, void *dst, u32 size);
extern const char data_ov020_0227c768[];
extern const char data_ov020_0227c784[];

void func_ov020_0225e5b8(Ov020Dialog *self, int lines) {
    int i;
    int top;
    int offset;
    u8 *line;
    GraphicsLoadRequest load;

    func_0201b948(&load);
    load.file = func_02006cbc(data_ov020_0227c768, 4);
    load.mapBuffer = self->frameRows;
    offset = 0xc440;
    load.tileOffset = offset;
    load.layer = 8;
    load.extendedSlot = -1;
    load.paletteOffset = 0x600;
    load.useExtendedPalette = 1;
    GraphicsLoad_Run(&load);
    func_02006c94(load.file);
    func_0201b948(&load);
    load.file = func_02006cbc(data_ov020_0227c784, 4);
    load.layer = 9;
    load.tileOffset = 0x9f00;
    load.paletteOffset = -1;
    GraphicsLoad_Run(&load);
    func_02006c94(load.file);
    top = self->row + 2;
    MIi_CpuCopyFast(self->frameRows[0], (u8 *)G2S_GetBG3ScrPtr() + top * 0x40, 0x40);
    for (i = 0; i < lines; i++) {
        line = (u8 *)G2S_GetBG3ScrPtr() + (top + 1 + i) * 0x40;
        MIi_CpuCopyFast(self->frameRows[1], line, 0x40);
    }
    line = (u8 *)G2S_GetBG3ScrPtr() + (top + 1 + i) * 0x40;
    MIi_CpuCopyFast(self->frameRows[2], line, 0x40);
}
