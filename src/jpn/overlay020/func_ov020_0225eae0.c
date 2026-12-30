#include "../game/background_load.h"
#include "../game/ov020_dialog.h"
#include <nitro/g2.h>

extern void *func_02006c8c(const char *path, int mode);
extern void func_02006c64(void *arg0);
extern void MIi_CpuCopyFast(const void *src, void *dst, unsigned int size);
extern const char data_ov020_0227c3f8[];
extern const char data_ov020_0227c58c[];
extern const char data_ov020_0227c3dc[];
extern const char data_ov020_0227c3c0[];
extern const char data_ov020_0227c2d4[];

void func_ov020_0225eae0(Ov020Dialog *dialog, int rows) {
    GraphicsLoadRequest load;
    int direct = 0;
    int paletteSlot;
    const char *path;
    int i;
    u16 *dest;

    func_0201b900(&load);
    switch (dialog->mode) {
    case 2:
        path = data_ov020_0227c3f8;
        paletteSlot = 4;
        break;
    case 0x20:
        dialog->height = 2;
        path = data_ov020_0227c58c;
        paletteSlot = 4;
        break;
    case 0xb:
        dialog->height = 0x16;
        path = data_ov020_0227c3dc;
        paletteSlot = 7;
        direct = 1;
        break;
    default:
        if (dialog->mode < 0) {
            dialog->height = 0x15;
            path = data_ov020_0227c2d4;
            paletteSlot = 6;
            direct = 1;
        } else {
            path = data_ov020_0227c3c0;
            paletteSlot = 3;
        }
        break;
    }
    load.file = func_02006c8c(path, 4);
    load.layer = 8;
    load.mapBuffer = direct ? G2S_GetBG3ScrPtr() : dialog->frameRows[0];
    load.tileOffset = 0xdc40;
    load.extendedSlot = -1;
    load.paletteOffset = paletteSlot << 9;
    load.useExtendedPalette = 1;
    GraphicsLoad_Run(&load);
    func_02006c64(load.file);
    if (direct) {
        return;
    }
    if (dialog->mode == 0x20) {
        MIi_CpuCopyFast(dialog->frameRows[0], G2S_GetBG3ScrPtr(), 0x80);
        return;
    }
    dialog->height = rows;
    MIi_CpuCopyFast(dialog->frameRows[0], G2S_GetBG3ScrPtr(), 0x40);
    rows -= 2;
    for (i = 0; i < rows; i++) {
        dest = G2S_GetBG3ScrPtr() + (i + 1) * 32;
        MIi_CpuCopyFast(dialog->frameRows[1], dest, 0x40);
    }
    dest = G2S_GetBG3ScrPtr() + (i + 1) * 32;
    MIi_CpuCopyFast(dialog->frameRows[2], dest, 0x40);
}
