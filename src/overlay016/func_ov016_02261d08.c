#include "game/memory_clear.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct GraphicsFile GraphicsFile;
typedef struct GraphicsLoadRequest {
    GraphicsFile *file;
    int unk4;
    int map;
    int tileOffset;
    short paletteOffset;
    unsigned short spriteCount;
    unsigned short layer : 4;
    unsigned short unk14_4 : 1;
    unsigned short unk14_5 : 11;
    unsigned short unk16_0 : 14;
    unsigned short unk16_14 : 1;
    unsigned short unk16_15 : 1;
    unsigned int x : 7;
    unsigned int y : 7;
    unsigned int extendedSlot : 3;
    unsigned int unk18_17 : 15;
    int unk1c;
    u8 unk20;
    u8 unk21;
    u8 unk22;
    u8 unk23;
} GraphicsLoadRequest;
typedef struct {
    u16 count;
} AnimationBank;

typedef struct CellBank CellBank;


typedef struct {
    char pad0[0x54];
} CellAnimation;


typedef struct {
    const char *cells;
    const char *animations;
    const char *picture;
    const char *palette;
} SpriteFiles;
typedef struct {
    AnimationBank *unk0;
    CellBank *unk4;
    CellAnimation *unk8[8];
    void *unk28[2];
    u8 pad30[0xe0];
    GraphicsFile *unk110;
    u8 pad114[0x14];
    int unk128;
    u8 pad12c[4];
    u32 unk130_0 : 8;
    u32 menuPhase : 8;
    u32 unk130_16 : 1;
    u32 open : 1;
    u32 unk130_18 : 14;
} Story;

extern Story data_ov000_0225cf5c;
extern const SpriteFiles data_ov016_0226860c;
extern const char data_ov016_02269024[];
extern const char data_ov016_0226903c[];
extern const char data_ov016_0226905c[];

extern void Ov000_HidePlanes(int screen, int planes);
extern void Ov000_UpdateScreens(void);
extern void GXS_SetGraphicsMode(unsigned int v);
extern u16 *Layer_GetMap(int layer);
extern void *Layer_GetTiles(int layer);
extern void DC_StoreAll(void);
extern int func_0201bafc(void *dest);
extern void *func_02006d98(const char *name, int align);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern void func_02006d70(void *arg0);
extern void *G2_GetBG3CharPtr(void);
extern void *G2_GetBG3ScrPtr(void);
extern void *G2_GetBG2ScrPtr(void);
extern void func_0201bc9c(AnimationBank *animations, void **sprites, void **loaded);
extern void func_0201c2f8(void);
extern void func_0201bb2c(AnimationBank **animations, CellBank **cells, CellAnimation **sprites,
    int pictureOffset, int paletteOffset, int engine, const SpriteFiles *files, int extended,
    int paletteSize, void **loaded);
extern int func_ov016_02260300(void);
extern void func_0201345c(int arg0);
extern int func_02013968(void);
extern int func_02013834(void);
extern void func_ov000_021c006c(void);
extern void func_ov000_021c10fc(u32 open);

#define REG16(addr) (*(volatile u16 *)(addr))
#define REG32(addr) (*(volatile u32 *)(addr))

int func_ov016_02261d08(void) {
    Story *story = &data_ov000_0225cf5c;
    GraphicsLoadRequest a, b, c;
    SpriteFiles files;

    Ov000_HidePlanes(1, 0xc);
    Ov000_UpdateScreens();
    GXS_SetGraphicsMode(0);
    REG16(0x400100c) = (REG16(0x400100c) & 0x43) | 0x104;
    REG16(0x400100e) = (REG16(0x400100e) & 0x43) | 0x310;
    MI_CpuClearFast(Layer_GetMap(7), 0x800);
    MI_CpuClearFast(Layer_GetMap(8), 0x800);
    DC_StoreAll();

    func_0201bafc(&a);
    a.file = func_02006d98(data_ov016_02269024, 4);
    a.layer = 7;
    a.x = 0;
    a.y = 0;
    a.map = 0;
    a.tileOffset = 0;
    a.paletteOffset = 0xc0;
    a.unk14_4 = 0;
    GraphicsLoad_Run(&a);
    func_02006d70(a.file);

    func_0201bafc(&b);
    b.file = func_02006d98(data_ov016_0226903c, 4);
    b.layer = 8;
    b.paletteOffset = 0;
    GraphicsLoad_Run(&b);
    b.layer = 8;
    b.paletteOffset = 0x20;
    GraphicsLoad_Run(&b);
    b.layer = 3;
    b.paletteOffset = 0x40;
    GraphicsLoad_Run(&b);
    func_02006d70(b.file);

    REG16(0x400000c) = (REG16(0x400000c) & 0x43) | 0x600;
    REG16(0x400000e) = (REG16(0x400000e) & 0x43) | 0x700;
    MI_CpuClearFast(G2_GetBG3CharPtr(), 0x40);
    MI_CpuClearFast(G2_GetBG3ScrPtr(), 0x800);
    MI_CpuClearFast(G2_GetBG2ScrPtr(), 0x800);

    func_0201bafc(&c);
    c.file = func_02006d98(data_ov016_0226905c, 4);
    c.layer = 2;
    c.x = 0;
    c.y = 0;
    c.map = -1;
    c.tileOffset = data_ov000_0225cf5c.unk128;
    c.paletteOffset = 0x1c0;
    c.unk14_4 = 0;
    GraphicsLoad_Run(&c);
    data_ov000_0225cf5c.unk110 = c.file;
    MI_CpuClearFast(Layer_GetMap(2), 0x800);
    REG16(0x400000c) = (REG16(0x400000c) & ~3) | 1;
    REG16(0x400000e) &= ~3;
    if (data_ov000_0225cf5c.unk0) {
        func_0201bc9c(story->unk0, (void **)story->unk8, story->unk28);
    }
    files = data_ov016_0226860c;
    func_0201c2f8();
    func_0201bb2c(&story->unk0, &story->unk4, story->unk8, 0x1f800, 0x40, 2, &files, 0, 0x20, story->unk28);
    MI_CpuClearFast(Layer_GetMap(8), 0x800);
    MI_CpuClearFast(Layer_GetTiles(8), 0x20);
    func_0201345c(func_ov016_02260300());
    if (!func_02013968() && !func_02013834()) {
        func_ov000_021c006c();
    } else {
        func_ov000_021c10fc(0);
    }
    REG32(0x4001018) = 0x1c00000;
    REG32(0x400101c) = 0x1c00000;
    REG16(0x400100a) = (REG16(0x400100a) & ~3) | 2;
    REG16(0x400100c) = (REG16(0x400100c) & ~3) | 1;
    REG16(0x400100e) &= ~3;
    REG16(0x4000008) = (REG16(0x4000008) & ~3) | 3;
    REG16(0x400000a) &= ~3;
    REG16(0x400000c) = (REG16(0x400000c) & ~3) | 1;
    REG16(0x400000e) &= ~3;
    Ov000_HidePlanes(1, 4);
    return 1;
}
