#include "game/ov000_shared.h"

typedef struct {
    void *file;
    int unk4;
    int map;
    int tileOffset;
    short paletteOffset;
    unsigned short spriteCount;
    unsigned short layer : 4;
    unsigned short unk14_4 : 1;
    unsigned short unk14_5 : 11;
    unsigned short unk16;
    u32 unk18_0 : 7;
    u32 unk18_7 : 7;
    u32 unk18_14 : 3;
    u32 unk18_17 : 15;
    int unk1c;
    int unk20;
} GraphicsLoadView;

extern Ov000_0225cf3c data_ov000_0225cf3c;

void func_ov000_021be938(void) {
    Ov000_0225cf3c *background = &data_ov000_0225cf3c;
    GraphicsLoadView load;

    if (background->unk0) {
        func_0201bafc((GraphicsLoadRequest *)&load);
        load.file = background->unk0;
        load.layer = 5;
        load.unk18_0 = 0;
        load.unk18_7 = 0;
        load.map = -1;
        load.tileOffset = -1;
        load.paletteOffset = 0;
        load.unk14_4 = 1;
        load.unk18_14 = 2;
        GraphicsLoad_Run((GraphicsLoadRequest *)&load);
        func_02006d70(load.file);
        background->unk0 = 0;
    }
    if (background->unk1c_21 && background->unk4) {
        func_0201bafc((GraphicsLoadRequest *)&load);
        load.file = background->unk4;
        load.layer = 6;
        load.unk18_0 = 0;
        load.unk18_7 = 0;
        load.map = -1;
        load.tileOffset = -1;
        load.paletteOffset = 0x200;
        load.unk14_4 = 1;
        load.unk18_14 = 3;
        GraphicsLoad_Run((GraphicsLoadRequest *)&load);
        background->unk1c_21 = 0;
    }
}
