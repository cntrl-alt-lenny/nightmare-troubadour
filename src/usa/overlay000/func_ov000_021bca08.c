#include "../game/background_load.h"
#include "../game/main_shared.h"
#include <nitro/mi.h>
#include "../game/ov000_shared.h"
#include <nnsys/fnd_heap.h>
#include "../game/scene2d.h"

typedef enum { BACK_TILES = 2, FRONT_TILES = 5 } BackgroundTiles;

extern void Copy32(const void *src, void *dst, unsigned int size);
extern void func_ov000_021bdad8(void);
extern void func_ov000_021bfc44(int picture, int variant, int partOfDay, int effect, char *path);
extern u16 *Layer_GetMap(int layer);
extern void *Layer_GetTiles(int layer);
extern void *func_02006cbc(const char *name, int align);
extern void Ov000_ShowPlanes(int screen, int planes);
extern void Ov000_HidePlanes(int screen, int planes);
extern void func_02007488(void *block, int group);

void func_ov000_021bca08(int picture, int variant, int partOfDay) {
    Ov000_0225cf3c *background = &data_ov000_02273f9c;
    BackgroundTiles frontTiles = FRONT_TILES;
    BackgroundTiles backTiles = BACK_TILES;
    GraphicsLoadRequest load;
    char path[32];
    char *colours;
    void *block;

    if (data_ov000_02273f9c.unk4) {
        func_02006c94(background->unk4);
        func_02006c94(background->unk8);
        background->unk4 = 0;
    }
    if (picture == 2 && variant == 2) {
        func_ov000_021bdad8();
        backTiles = FRONT_TILES;
        frontTiles = BACK_TILES;
    }
    background->unk18_4 = picture;
    background->unk18_12 = variant;
    background->unk18_17 = partOfDay;
    background->unk18_22 = background->unk18_0;

    func_ov000_021bfc44(picture, variant, partOfDay, 0, path);
    REG_DB_BG0CNT = (REG_DB_BG0CNT & 0x43) | 0x680 | (frontTiles << 2) | 0x2000;
    MI_CpuClearFast((char *)Layer_GetMap(5) + 0x800, 0x800);
    MI_CpuClearFast(Layer_GetTiles(5), 0x20);
    func_0201b948(&load);
    load.file = func_02006cbc(path, 4);
    load.layer = 5;
    load.x = 0;
    load.y = 0;
    load.map = 0;
    load.tileOffset = 0;
    load.paletteOffset = 0;
    load.useExtendedPalette = 1;
    load.extendedSlot = -1;
    GraphicsLoad_Run(&load);
    background->unk0 = load.file;
    REG_DB_BG0CNT = (REG_DB_BG0CNT & ~3) | 2;

    if (background->unk18_0) {
        REG_DB_BG1CNT = (REG_DB_BG1CNT & 0x43) | 0x780 | (backTiles << 2) | 0x2000;
        func_ov000_021bfc44(picture, variant, partOfDay, background->unk18_0, path);
        MI_CpuClearFast(Layer_GetMap(6), 0x800);
        func_0201b948(&load);
        load.file = func_02006cbc(path, 4);
        load.layer = 6;
        load.x = 0;
        load.y = 0;
        load.map = 0;
        load.tileOffset = 0;
        load.paletteOffset = 0x200;
        load.useExtendedPalette = 1;
        load.extendedSlot = -1;
        GraphicsLoad_Run(&load);
        background->unk4 = load.file;
        Ov000_ShowPlanes(1, 2);
        background->unk1c_21 = 1;
        REG_DB_BG1CNT = (REG_DB_BG1CNT & ~3) | 3;
        colours = (char *)GraphicsFile_FindBlock(background->unk4, 0x50414c54) + 12;
        block = NNS_FndAllocFromExpHeapEx(data_020956a4.unk2c, 0x200, 4);
        if (block) {
            func_02007488(block, 0);
        }
        background->unk8 = block;
        Copy32(colours, background->unk8, 0x200);
    } else {
        Ov000_HidePlanes(1, 2);
        background->unk18_0 = 0;
        background->unk4 = 0;
        background->unk1c_21 = 0;
    }
}
