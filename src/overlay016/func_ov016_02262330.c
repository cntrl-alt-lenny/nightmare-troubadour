#include "game/memory_clear.h"

typedef unsigned short u16;
typedef unsigned int u32;
typedef struct GraphicsFile GraphicsFile;

typedef struct {
    u16 unk0;
    u16 unk2;
} MenuArea;

typedef struct {
    MenuArea areas[2];
} MenuAreas;

typedef struct {
    GraphicsFile *file;
    char pad4[4];
    int map;
    int tileOffset;
    short paletteOffset;
    char pad12[2];
    u16 layer : 4;
    u16 unk14_4 : 12;
    u16 unk16_0 : 14;
    u16 useArea : 1;
    u16 keepTiles : 1;
    u32 x : 7;
    u32 y : 7;
    u32 extendedSlot : 3;
    u32 unk18_17 : 15;
    char pad1c[4];
    MenuArea area;
} GraphicsLoadRequest;

typedef struct {
    char pad0[0x110];
    GraphicsFile *unk110;
    char pad114[0x14];
    int unk128;
    u32 unk12c_0 : 2;
    u32 unk12c_2 : 8;
    u32 phase : 8;
    u32 unk12c_18 : 2;
    u32 waitsForKey : 1;
    u32 choice : 4;
    u32 unk12c_25 : 7;
} Story;

extern Story data_ov000_0225cf5c;
extern const MenuAreas data_ov016_022685bc;
extern u16 *Layer_GetMap(int layer);
extern int func_0201bafc(void *dest);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);

void func_ov016_02262330(int size) {
    GraphicsLoadRequest load;
    MenuAreas areas = data_ov016_022685bc;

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
    load.paletteOffset = 0x1c0;
    load.keepTiles = 1;
    load.extendedSlot = 7;
    GraphicsLoad_Run(&load);
    data_ov000_0225cf5c.unk12c_0 = size;
}
