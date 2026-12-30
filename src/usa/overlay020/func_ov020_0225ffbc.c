#include "../game/background_load.h"
#include "../game/ov020_dialog.h"

extern void *func_02006cbc(const char *path, int mode);
extern void func_02006c94(void *arg0);
extern const char *data_ov020_0227c58c[];
extern const char data_ov020_0227c900[];
extern const char data_ov020_0227c91c[];

void func_ov020_0225ffbc(Ov020Dialog *dialog) {
    GraphicsLoadRequest background, sprites, shared;
    unsigned int i;
    int j;
    void *file;

    dialog->active = 0;
    dialog->entries = 0;
    dialog->unk60 = 0;
    dialog->options = 0;
    for (j = 0; j < 3; j++) {
        dialog->buttons[j].active = 0;
        dialog->buttons[j].pressTicks = 0;
    }
    for (i = 0; i < 6; i++) {
        func_0201b948(&background);
        background.file = func_02006cbc(data_ov020_0227c58c[i], 4);
        background.layer = 8;
        background.map = -1;
        background.tileOffset = -1;
        background.extendedSlot = 3;
        background.paletteOffset = (i + 2) * 0x200;
        background.useExtendedPalette = 1;
        GraphicsLoad_Run(&background);
        background.layer = 7;
        background.extendedSlot = 2;
        background.paletteOffset = (i + 2) * 0x200;
        GraphicsLoad_Run(&background);
        func_02006c94(background.file);
    }
    file = func_02006cbc(data_ov020_0227c900, 4);
    func_0201b948(&sprites);
    sprites.file = file;
    sprites.layer = 9;
    sprites.tileOffset = -1;
    sprites.useExtendedPalette = 1;
    sprites.paletteOffset = 0xa00;
    GraphicsLoad_Run(&sprites);
    func_02006c94(file);
    func_0201b948(&shared);
    shared.file = func_02006cbc(data_ov020_0227c91c, 4);
    shared.layer = 7;
    shared.map = -1;
    shared.tileOffset = -1;
    shared.extendedSlot = 2;
    shared.paletteOffset = 0;
    shared.useExtendedPalette = 1;
    GraphicsLoad_Run(&shared);
    shared.layer = 9;
    shared.extendedSlot = 0;
    shared.paletteOffset = 0xc00;
    GraphicsLoad_Run(&shared);
    func_02006c94(shared.file);
}
