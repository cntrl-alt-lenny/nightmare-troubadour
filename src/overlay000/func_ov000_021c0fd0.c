#include "game/background_load.h"
#include <nitro/mi.h>
#include "game/ov000_shared.h"

typedef struct {
    GraphicsMapArea areas[2];
} MenuAreas;

extern const MenuAreas data_ov000_02257f6c;
extern u16 *Layer_GetMap(int layer);

void func_ov000_021c0fd0(int size) {
    GraphicsLoadRequest load;
    MenuAreas areas = data_ov000_02257f6c;

    MI_CpuClearFast(Layer_GetMap(2), 0x800);
    func_0201bafc(&load);
    load.file = data_ov000_0225cf5c.unk110;
    load.layer = 2;
    load.x = 0;
    load.y = 0;
    load.area = areas.areas[size];
    load.useArea = 1;
    load.map = 0;
    load.tileOffset = data_ov000_0225cf5c.unk128;
    load.paletteOffset = 0x20;
    load.skipTiles = 1;
    load.extendedSlot = -1;
    GraphicsLoad_Run(&load);
    data_ov000_0225cf5c.unk12c_0 = size;
}
