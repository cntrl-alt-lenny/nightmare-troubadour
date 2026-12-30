#include "../game/background_load.h"
#include "../game/ov020_dialog.h"
#include <nitro/g2.h>

extern void *func_02006cbc(const char *path, int mode);
extern void func_02006c94(void *arg0);
extern const char data_ov020_0227c6b4[];
extern const char data_ov020_0227c810[];

void func_ov020_0225ebc8(Ov020Dialog *self) {
    GraphicsLoadRequest load;
    int i, j, k;
    int offset, x;

    func_0201b948(&load);
    load.file = func_02006cbc(data_ov020_0227c6b4, 4);
    load.layer = 8;
    load.map = self->row * 64 + 8;
    load.tileOffset = 0xa040;
    load.extendedSlot = -1;
    load.paletteOffset = 0xa00;
    load.useExtendedPalette = 1;
    GraphicsLoad_Run(&load);
    func_02006c94(load.file);
    func_0201b948(&load);
    load.file = func_02006cbc(data_ov020_0227c810, 4);
    load.layer = 8;
    load.mapBuffer = self->frameRows;
    load.tileOffset = 0xb840;
    load.extendedSlot = -1;
    load.paletteOffset = 0xa00;
    load.useExtendedPalette = 1;
    GraphicsLoad_Run(&load);
    func_02006c94(load.file);
    for (i = 0, offset = 0, x = 4; i < 7; i++, offset += 4, x += 4) {
        if ((self->unk8 >> i) & 1) {
            for (j = 0; j < 4; j++) {
                for (k = 0; k < 4; k++) {
                    ((u16(*)[32])G2S_GetBG3ScrPtr())[self->row + j][k + x] =
                            (k + offset + 0x2e1 + j * 24) | 0x5000;
                }
            }
        }
    }
}
