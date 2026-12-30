#include "game/memory_clear.h"
#include "game/ov000_object.h"

typedef struct GraphicsFile GraphicsFile;
typedef struct AnimationBank AnimationBank;
typedef struct CellBank CellBank;
typedef struct CellAnimation CellAnimation;

typedef struct {
    GraphicsFile *file;
    char pad4[4];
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
    u32 unk18_14 : 18;
    char pad1c[8];
} GraphicsLoadRequest;

typedef struct {
    const char *cells;
    const char *animations;
    const char *picture;
    const char *palette;
} SpriteFiles;

typedef struct {
    AnimationBank *iconAnimations;
    CellBank *iconCells;
    CellAnimation *icons[8];
    void *iconsLoaded[4];
    char pad38[0xd8];
    GraphicsFile *unk110;
    char pad114[0x18];
    u32 unk12c_0 : 10;
    u32 phase : 8;
    u32 unk12c_18 : 2;
    u32 waitsForKey : 1;
    u32 choice : 4;
    u32 unk12c_25 : 7;
    u32 unk130_0 : 8;
    u32 menuPhase : 8;
    u32 unk130_16 : 1;
    u32 open : 1;
    u32 unk130_18 : 14;
} Story;

typedef struct {
    char pad0[0x2c];
    char *unk2c;
} HeapInfo;

#define REG_BG2CNT (*(volatile u16 *)0x0400000c)
#define REG_BG3CNT (*(volatile u16 *)0x0400000e)
#define REG_DB_BG1CNT (*(volatile u16 *)0x0400100a)
#define REG_DB_BG2CNT (*(volatile u16 *)0x0400100c)
#define REG_DB_BG3CNT (*(volatile u16 *)0x0400100e)
#define REG_DB_BG2OFS (*(volatile u32 *)0x04001018)
#define REG_DB_BG3OFS (*(volatile u32 *)0x0400101c)

extern Story data_ov000_0225cf5c;
extern HeapInfo data_02096f64;
extern const char data_ov000_02258068[];
extern const char data_ov000_02258080[];
extern const char data_ov000_022580a0[];
extern const SpriteFiles data_ov000_02257f74;

extern void Ov000_HidePlanes(int screen, int planes);
extern void Ov000_UpdateScreens(void);
extern void GXS_SetGraphicsMode(unsigned int v);
extern u16 *Layer_GetMap(int layer);
extern void *Layer_GetTiles(int layer);
extern int func_0201bafc(void *dest);
extern void *func_02006d98(const char *name, int align);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern void func_02006d70(void *arg0);
extern void func_02007320(Ov000TextureNode *p);
extern void NNS_FndFreeToExpHeap(char *o, void *p);
extern void func_0201bc9c(AnimationBank *animations, void *sprites, void *loaded);
extern void func_0201c2f8(void);
extern void func_0201bb2c(AnimationBank **animations, CellBank **cells, CellAnimation **sprites,
    int pictureOffset, int paletteOffset, int engine, const SpriteFiles *files,
    int extended, int paletteSize, void **loaded);
extern void func_ov000_021c006c(void);

int func_ov000_021c11a8(void) {
    GraphicsLoadRequest frame;
    GraphicsLoadRequest colours;
    GraphicsLoadRequest menu;
    SpriteFiles files;
    Story *story = &data_ov000_0225cf5c;

    Ov000_HidePlanes(1, 0xc);
    Ov000_UpdateScreens();
    GXS_SetGraphicsMode(0);
    REG_DB_BG2CNT = (REG_DB_BG2CNT & 0x43) | 0x104;
    REG_DB_BG3CNT = (REG_DB_BG3CNT & 0x43) | 0x310;
    MI_CpuClearFast(Layer_GetMap(7), 0x800);
    MI_CpuClearFast(Layer_GetMap(8), 0x800);

    func_0201bafc(&frame);
    frame.file = func_02006d98(data_ov000_02258068, 4);
    frame.layer = 7;
    frame.x = 0;
    frame.y = 0;
    frame.map = 0;
    frame.tileOffset = 0;
    frame.paletteOffset = 0xc0;
    frame.useExtendedPalette = 0;
    GraphicsLoad_Run(&frame);
    func_02006d70(frame.file);

    func_0201bafc(&colours);
    colours.file = func_02006d98(data_ov000_02258080, 4);
    colours.layer = 8;
    colours.paletteOffset = 0;
    GraphicsLoad_Run(&colours);
    colours.layer = 8;
    colours.paletteOffset = 0x20;
    GraphicsLoad_Run(&colours);
    colours.layer = 3;
    colours.paletteOffset = 0x40;
    GraphicsLoad_Run(&colours);
    func_02006d70(colours.file);

    REG_BG2CNT = (REG_BG2CNT & 0x43) | 0x600;
    REG_BG3CNT = (REG_BG3CNT & 0x43) | 0x500;
    func_0201bafc(&menu);
    if (data_ov000_0225cf5c.unk110 != 0) {
        void *file = story->unk110;

        func_02007320(file);
        NNS_FndFreeToExpHeap(data_02096f64.unk2c, file);
        story->unk110 = 0;
    }
    menu.file = func_02006d98(data_ov000_022580a0, 4);
    menu.layer = 2;
    menu.x = 0;
    menu.y = 0;
    menu.map = -1;
    menu.tileOffset = 0x820;
    menu.paletteOffset = 0x20;
    menu.useExtendedPalette = 0;
    GraphicsLoad_Run(&menu);
    story->unk110 = menu.file;
    MI_CpuClearFast(Layer_GetMap(2), 0x800);
    REG_BG2CNT = (REG_BG2CNT & ~3) | 1;
    REG_BG3CNT = REG_BG3CNT & ~3;

    if (story->iconAnimations != 0) {
        func_0201bc9c(story->iconAnimations, story->icons, story->iconsLoaded);
    }
    files = data_ov000_02257f74;
    func_0201c2f8();
    func_0201bb2c(&story->iconAnimations, &story->iconCells, story->icons,
        0x1f800, 0x40, 2, &files, 0, 0x20, story->iconsLoaded);

    MI_CpuClearFast(Layer_GetMap(8), 0x800);
    MI_CpuClearFast(Layer_GetTiles(8), 0x20);
    func_ov000_021c006c();
    REG_DB_BG2OFS = 0x1c00000;
    REG_DB_BG3OFS = 0x1c00000;
    REG_DB_BG1CNT = (REG_DB_BG1CNT & ~3) | 2;
    REG_DB_BG2CNT = (REG_DB_BG2CNT & ~3) | 1;
    REG_DB_BG3CNT = REG_DB_BG3CNT & ~3;
    Ov000_HidePlanes(1, 4);
    return 1;
}
