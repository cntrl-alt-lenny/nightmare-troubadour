#include "../game/background_load.h"
#include "../game/ov000_shared.h"

void func_ov000_021bc790(void) {
    Ov000_0225cf3c *background = &data_ov000_02271dbc;
    GraphicsLoadRequest load;

    if (background->unk0) {
        func_0201b900(&load);
        load.file = background->unk0;
        load.layer = 5;
        load.x = 0;
        load.y = 0;
        load.map = -1;
        load.tileOffset = -1;
        load.paletteOffset = 0;
        load.useExtendedPalette = 1;
        load.extendedSlot = 2;
        GraphicsLoad_Run(&load);
        func_02006c64(load.file);
        background->unk0 = 0;
    }
    if (background->unk1c_21 && background->unk4) {
        func_0201b900(&load);
        load.file = background->unk4;
        load.layer = 6;
        load.x = 0;
        load.y = 0;
        load.map = -1;
        load.tileOffset = -1;
        load.paletteOffset = 0x200;
        load.useExtendedPalette = 1;
        load.extendedSlot = 3;
        GraphicsLoad_Run(&load);
        background->unk1c_21 = 0;
    }
}
