#include "game/memory_clear.h"

typedef unsigned short u16;
typedef unsigned int u32;
typedef struct GraphicsFile GraphicsFile;

typedef struct {
    u16 unk0;
    u16 unk2;
} MenuArea;

typedef struct {
    GraphicsFile *file;
    char pad4[4];
    int map;
    int tileOffset;
    short paletteOffset;
    char pad12[2];
    u16 layer : 4;
    u16 unk14_4 : 1;
    u16 unk14_5 : 11;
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
extern u16 *Layer_GetMap(int layer);
extern int func_0201bafc(void *dest);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern const char data_ov016_0226903c[];
extern const char data_ov016_0226905c[];
extern void *func_02006d98(const char *name, int align);
extern void func_02006d70(void *arg0);
extern void *G2_GetBG3CharPtr(void);
extern void *G2_GetBG3ScrPtr(void);
extern void *G2_GetBG2ScrPtr(void);

#define REG_BG2CNT (*(volatile u16 *)0x0400000c)
#define REG_BG3CNT (*(volatile u16 *)0x0400000e)

int func_ov016_0226218c(void) {
    GraphicsLoadRequest load;
    GraphicsLoadRequest screen;

    func_0201bafc(&load);
    load.file = func_02006d98(data_ov016_0226903c, 4);
    load.layer = 3;
    load.paletteOffset = 0x40;
    GraphicsLoad_Run(&load);
    func_02006d70(load.file);

    REG_BG2CNT = (REG_BG2CNT & 0x43) | 0x600;
    REG_BG3CNT = (REG_BG3CNT & 0x43) | 0x700;

    MI_CpuClearFast(G2_GetBG3CharPtr(), 0x40);
    MI_CpuClearFast(G2_GetBG3ScrPtr(), 0x800);
    MI_CpuClearFast(G2_GetBG2ScrPtr(), 0x800);

    func_0201bafc(&screen);
    screen.file = func_02006d98(data_ov016_0226905c, 4);
    screen.layer = 2;
    screen.x = 0;
    screen.y = 0;
    screen.map = -1;
    screen.tileOffset = data_ov000_0225cf5c.unk128;
    screen.paletteOffset = 0x1c0;
    screen.unk14_4 = 0;
    GraphicsLoad_Run(&screen);
    data_ov000_0225cf5c.unk110 = screen.file;

    MI_CpuClearFast(Layer_GetMap(2), 0x800);
    REG_BG2CNT = (REG_BG2CNT & ~3) | 1;
    REG_BG3CNT &= ~3;
    return 1;
}
