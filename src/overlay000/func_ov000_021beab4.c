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
    u16 spriteCount;
    u16 layer : 4;
    u16 useExtendedPalette : 1;
    u16 unk14_5 : 11;
    u16 unk16;
    u32 x : 7;
    u32 y : 7;
    u32 extendedSlot : 3;
    u32 unk18_17 : 15;
    int unk1c;
    int unk20;
} GraphicsLoadRequest;

typedef struct {
    GraphicsFile *frontFile;
    GraphicsFile *backFile;
    void *backColours;
    u8 padc[8];
    u32 unk14_0 : 4;
    u32 unk14_4 : 8;
    u32 unk14_12 : 8;
    u32 unk14_20 : 5;
    u32 unk14_25 : 5;
    u32 unk14_30 : 2;
    u32 effect : 4;
    u32 loadedPicture : 8;
    u32 loadedVariant : 5;
    u32 loadedPartOfDay : 5;
    u32 loadedEffect : 4;
    u32 unk18_26 : 6;
    u32 unk1c_0 : 21;
    u32 backColoursWaiting : 1;
    u32 unk1c_22 : 10;
} Background;

typedef struct {
    char pad0[0x2c];
    char *unk2c;
} HeapInfo;

typedef enum { BACK_TILES = 2, FRONT_TILES = 5 } BackgroundTiles;

#define REG_DB_BG0CNT (*(volatile u16 *)0x4001008)
#define REG_DB_BG1CNT (*(volatile u16 *)0x400100a)

extern Background data_ov000_0225cf3c;
extern HeapInfo data_02096f64;
extern void func_02006d70(void *arg0);
extern void func_ov000_021bfb84(void);
extern void func_ov000_021c1cd8(int picture, int variant, int partOfDay, int effect, char *path);
extern u16 *Layer_GetMap(int layer);
extern void *Layer_GetTiles(int layer);
extern int func_0201bafc(void *dest);
extern void *func_02006d98(const char *name, int align);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern void Ov000_ShowPlanes(int screen, int planes);
extern void Ov000_HidePlanes(int screen, int planes);
extern void *GraphicsFile_FindBlock(GraphicsFile *file, u32 tag);
extern void *NNS_FndAllocFromExpHeapEx(void *heap, int requested, int align);
extern void func_02007564(void *block, int group);
extern void Copy32(const void *src, void *dst, unsigned int size);

void func_ov000_021beab4(int picture, int variant, int partOfDay) {
    Background *background = &data_ov000_0225cf3c;
    BackgroundTiles frontTiles = FRONT_TILES;
    BackgroundTiles backTiles = BACK_TILES;
    GraphicsLoadRequest load;
    char path[32];
    char *colours;
    void *block;

    if (data_ov000_0225cf3c.backFile) {
        func_02006d70(background->backFile);
        func_02006d70(background->backColours);
        background->backFile = 0;
    }
    if (picture == 2 && variant == 2) {
        func_ov000_021bfb84();
        backTiles = FRONT_TILES;
        frontTiles = BACK_TILES;
    }
    background->loadedPicture = picture;
    background->loadedVariant = variant;
    background->loadedPartOfDay = partOfDay;
    background->loadedEffect = background->effect;

    func_ov000_021c1cd8(picture, variant, partOfDay, 0, path);
    REG_DB_BG0CNT = (REG_DB_BG0CNT & 0x43) | 0x680 | (frontTiles << 2) | 0x2000;
    MI_CpuClearFast((char *)Layer_GetMap(5) + 0x800, 0x800);
    MI_CpuClearFast(Layer_GetTiles(5), 0x20);
    func_0201bafc(&load);
    load.file = func_02006d98(path, 4);
    load.layer = 5;
    load.x = 0;
    load.y = 0;
    load.map = 0;
    load.tileOffset = 0;
    load.paletteOffset = 0;
    load.useExtendedPalette = 1;
    load.extendedSlot = 7;
    GraphicsLoad_Run(&load);
    background->frontFile = load.file;
    REG_DB_BG0CNT = (REG_DB_BG0CNT & ~3) | 2;

    if (background->effect) {
        REG_DB_BG1CNT = (REG_DB_BG1CNT & 0x43) | 0x780 | (backTiles << 2) | 0x2000;
        func_ov000_021c1cd8(picture, variant, partOfDay, background->effect, path);
        MI_CpuClearFast(Layer_GetMap(6), 0x800);
        func_0201bafc(&load);
        load.file = func_02006d98(path, 4);
        load.layer = 6;
        load.x = 0;
        load.y = 0;
        load.map = 0;
        load.tileOffset = 0;
        load.paletteOffset = 0x200;
        load.useExtendedPalette = 1;
        load.extendedSlot = 7;
        GraphicsLoad_Run(&load);
        background->backFile = load.file;
        Ov000_ShowPlanes(1, 2);
        background->backColoursWaiting = 1;
        REG_DB_BG1CNT = (REG_DB_BG1CNT & ~3) | 3;
        colours = (char *)GraphicsFile_FindBlock(background->backFile, 0x50414c54) + 12;
        block = NNS_FndAllocFromExpHeapEx(data_02096f64.unk2c, 0x200, 4);
        if (block) {
            func_02007564(block, 0);
        }
        background->backColours = block;
        Copy32(colours, background->backColours, 0x200);
    } else {
        Ov000_HidePlanes(1, 2);
        background->effect = 0;
        background->backFile = 0;
        background->backColoursWaiting = 0;
    }
}
