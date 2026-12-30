#include "../game/ov020_dialog.h"
#include "nitro/g2.h"
#include "../game/background_load.h"
#include <nitro/mi.h>

extern void *func_02006cbc(const char *name, int align);
extern void func_02006c94(void *arg0);
extern const char data_ov020_0227c7d8[];
extern const char data_ov020_0227c7f4[];

void func_ov020_0225ea44(Ov020Dialog *self) {
    GraphicsLoadRequest load;
    int row = self->row;
    int tile = row * 26 + 1;
    u16 *map;
    int i;

    MI_CpuClearFast(map = (u16 *)((char *)G2S_GetBG2ScrPtr() + (row << 6)), (18 - row) << 6);
    func_0201b948(&load);
    load.file = func_02006cbc(data_ov020_0227c7d8, 4);
    load.map = -1;
    load.paletteOffset = -1;
    load.layer = 7;
    load.tileOffset = tile << 6;
    GraphicsLoad_Run(&load);
    func_02006c94(load.file);
    func_0201b948(&load);
    load.file = func_02006cbc(data_ov020_0227c7f4, 4);
    load.layer = 7;
    load.map = -1;
    load.paletteOffset = -1;
    load.tileOffset = (tile + 84) << 6;
    GraphicsLoad_Run(&load);
    func_02006c94(load.file);
    map += 6;
    for (i = 0; i < 20; i++) {
        int firstTile = (tile + ((~self->unk8 >> i) & 1) * 84) | 0x2000;
        u16 *cell = map + (i / 10) * 64 + (i % 10) * 2;
        cell[0] = firstTile;
        cell[1] = firstTile + 1;
        cell[32] = firstTile + 2;
        cell[33] = firstTile + 3;
        tile += 4;
    }
}
