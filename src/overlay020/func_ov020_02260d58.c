#include "game/memory_clear.h"

typedef unsigned int u32;
typedef unsigned short u16;

typedef struct {
    void *file;
    int unk4;
    int map;
    int tileOffset;
    short paletteOffset;
    u16 spriteCount;
    u16 layer : 4;
    u16 unk14_4 : 12;
    u16 unk16;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
} GraphicsLoadRequest;

typedef struct {
    char pad0[8];
    u32 unk8;
    char padC[0x1c];
    int unk28;
} Ov020Dialog;

extern int func_0201bafc(void *dest);
extern void *func_02006d98(const char *name, int align);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern void func_02006d70(void *arg0);
extern int G2S_GetBG2ScrPtr(void);
extern const char data_ov020_0227eb80[];
extern const char data_ov020_0227eb9c[];

void func_ov020_02260d58(Ov020Dialog *self) {
    GraphicsLoadRequest load;
    int row = self->unk28;
    int tile = row * 26 + 1;
    u16 *map;
    int i;

    MI_CpuClearFast(map = (u16 *)((char *)G2S_GetBG2ScrPtr() + (row << 6)), (18 - row) << 6);
    func_0201bafc(&load);
    load.file = func_02006d98(data_ov020_0227eb80, 4);
    load.map = -1;
    load.paletteOffset = -1;
    load.layer = 7;
    load.tileOffset = tile << 6;
    GraphicsLoad_Run(&load);
    func_02006d70(load.file);
    func_0201bafc(&load);
    load.file = func_02006d98(data_ov020_0227eb9c, 4);
    load.layer = 7;
    load.map = -1;
    load.paletteOffset = -1;
    load.tileOffset = (tile + 84) << 6;
    GraphicsLoad_Run(&load);
    func_02006d70(load.file);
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
