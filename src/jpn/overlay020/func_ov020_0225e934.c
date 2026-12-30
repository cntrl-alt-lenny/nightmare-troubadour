#include "../game/background_load.h"
#include "../game/ov020_dialog.h"
#include <nitro/g2.h>

extern void *func_02006c8c(const char *path, int mode);
extern void func_02006c64(void *arg0);
extern const char data_ov020_0227c414[];
extern const char data_ov020_0227c570[];

void func_ov020_0225e934(Ov020Dialog *self) {
    GraphicsLoadRequest load;
    int i, j, k;
    int offset, x;

    func_0201b900(&load);
    load.file = func_02006c8c(data_ov020_0227c414, 4);
    load.layer = 8;
    load.map = self->row * 64 + 8;
    load.tileOffset = 0xa040;
    load.extendedSlot = -1;
    load.paletteOffset = 0xa00;
    load.useExtendedPalette = 1;
    GraphicsLoad_Run(&load);
    func_02006c64(load.file);
    func_0201b900(&load);
    load.file = func_02006c8c(data_ov020_0227c570, 4);
    load.layer = 8;
    load.mapBuffer = self->frameRows;
    load.tileOffset = 0xb840;
    load.extendedSlot = -1;
    load.paletteOffset = 0xa00;
    load.useExtendedPalette = 1;
    GraphicsLoad_Run(&load);
    func_02006c64(load.file);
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
