#include "../game/background_load.h"
#include <nitro/mi.h>
#include "../game/ov000_shared.h"

typedef struct {
    GraphicsMapArea areas[2];
} MenuAreas;

extern const MenuAreas data_ov016_0227d3fc;
extern u16 *Layer_GetMap(int layer);

void func_ov016_02277154(int size) {
    GraphicsLoadRequest load;
    MenuAreas areas = data_ov016_0227d3fc;

    MI_CpuClearFast(Layer_GetMap(2), 0x800);
    func_0201b900(&load);
    load.file = data_ov000_02271ddc.unk110;
    load.layer = 2;
    load.x = 0;
    load.y = 0;
    load.area = areas.areas[size];
    load.useArea = 1;
    load.map = 0;
    load.tileOffset = data_ov000_02271ddc.unk128;
    load.paletteOffset = 0x1c0;
    load.skipTiles = 1;
    load.extendedSlot = -1;
    GraphicsLoad_Run(&load);
    data_ov000_02271ddc.unk12c_0 = size;
}
