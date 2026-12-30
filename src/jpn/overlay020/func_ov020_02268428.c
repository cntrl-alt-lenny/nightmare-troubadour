#include "../game/background_load.h"
#include "../game/ov020_shared.h"

/* the second row of the sub screen's object palette */
#define OBJ_PALETTE_B_ROW_1 ((void *)0x05000620)

extern const char data_ov020_0227ca54[];
extern const char *data_ov020_0227b3e4[];
extern void *func_02006c8c(const char *path, int mode);
extern void func_02006c64(void *arg0);
extern void MIi_CpuCopyFast(const void *src, void *dst, u32 size);

void func_ov020_02268428(Ov020_022834ac *self) {
    int i;
    void *file;
    GraphicsLoadRequest cursor;
    GraphicsLoadRequest load;
    u32 j;

    self->current = -1;
    for (i = 0; i < 5; i++) {
        self->keys[i] = self->actions[i] = self->unk40[i] = -1;
    }
    file = func_02006c8c(data_ov020_0227ca54, 4);
    func_0201b900(&cursor);
    cursor.file = file;
    cursor.layer = 9;
    cursor.tileOffset = 0x1400;
    cursor.paletteOffset = 0x20;
    GraphicsLoad_Run(&cursor);
    func_02006c64(file);
    MIi_CpuCopyFast(OBJ_PALETTE_B_ROW_1, self->unk74, 0x20);
    for (j = 0; j < 3; j++) {
        file = func_02006c8c(data_ov020_0227b3e4[j], 4);
        func_0201b900(&load);
        load.layer = 9;
        load.file = file;
        load.tileOffset = -1;
        load.useExtendedPalette = 1;
        load.paletteOffset = (j + 2) << 9;
        GraphicsLoad_Run(&load);
        func_02006c64(file);
    }
}
