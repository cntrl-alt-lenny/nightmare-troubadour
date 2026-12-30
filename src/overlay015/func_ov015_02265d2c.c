#include "game/memory_clear.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x58];
    int unk58;
    void *unk5C;
    u32 unk60_0 : 4;
    u32 unk60_4 : 4;
    u32 unk60_8 : 3;
    u32 unk60_11 : 8;
    u32 unk60_19 : 8;
    int unk64;
    u32 unk68_0 : 9;
    u32 unk68_9 : 2;
    u32 unk68_11 : 8;
    u32 unk68_19 : 8;
} UnkStruct;

extern UnkStruct data_ov015_0226b9c4;

typedef int s32;
typedef struct GraphicsFile GraphicsFile;

typedef struct {
    char pad0[0x130];
    u32 unk130_0 : 8;
    u32 menuPhase : 8;
    u32 unk130_16 : 1;
    u32 open : 1;
    u32 unk130_18 : 14;
} Story;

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
    short sine;
    short cosine;
} SinCosPair;

struct Mtx22 {
    int m[4];
};

#define REG_DB_BG1CNT (*(volatile u16 *)0x0400100a)
#define REG_DB_BG2CNT (*(volatile u16 *)0x0400100c)
#define REG_DB_BG3CNT (*(volatile u16 *)0x0400100e)
#define REG_DB_BG3PA 0x04001030

extern Story data_ov000_0225cf5c;
extern const char data_ov015_0226a060[];
extern const char data_ov015_0226a07c[];
extern const SinCosPair gSinCosTable_QuarterTurn[1476];
extern const SinCosPair gSinCosTable_Deg270[1024];

extern void GXS_SetGraphicsMode(unsigned int mode);
extern void SpriteList_MakeMatrix(int scaleX, int scaleY, int angle, int *matrix);
extern void G2x_SetBGyAffine_(void *reg, const struct Mtx22 *mtx, s32 centerX, s32 centerY,
                              s32 scrollX, s32 scrollY);
extern void *Layer_GetTiles(int layer);
extern u16 *Layer_GetMap(int layer);
extern int func_0201bafc(void *dest);
extern void *func_02006d98(const char *path, int mode);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern int func_0201b798(GraphicsFile *file);
extern void func_02006d70(void *arg0);

void func_ov015_02265d2c(void) {
    UnkStruct *work = &data_ov015_0226b9c4;
    GraphicsLoadRequest load;
    GraphicsLoadRequest load2;
    struct Mtx22 matrix;
    struct Mtx22 scaled;

    data_ov000_0225cf5c.unk130_16 = 0;
    GXS_SetGraphicsMode(3);
    REG_DB_BG1CNT = (REG_DB_BG1CNT & 0x43) | 0x6104;
    REG_DB_BG2CNT = (REG_DB_BG2CNT & 0x43) | 0x208;
    REG_DB_BG3CNT = (REG_DB_BG3CNT & 0x43) | 0x430c;
    SpriteList_MakeMatrix(0x1000, 0x1000, 0, matrix.m);
    G2x_SetBGyAffine_((void *)REG_DB_BG3PA, &matrix, 0x80, 0x60, 0, 0);
    MI_CpuClearFast(Layer_GetTiles(8), 0x40);
    MI_CpuClearFast(Layer_GetMap(8), 0x800);
    func_0201bafc(&load);
    load.file = data_ov015_0226b9c4.unk5C != 0 ? work->unk5C : func_02006d98(data_ov015_0226a060, 4);
    load.layer = 8;
    load.x = 0;
    load.y = 8;
    load.unk20 = 0;
    load.unk21 = 8;
    load.unk22 = 0x20;
    load.unk23 = 0xf;
    load.unk16_14 = 1;
    load.map = 0;
    load.tileOffset = 0x80;
    load.unk14_4 = 1;
    load.extendedSlot = 3;
    load.paletteOffset = 0;
    work->unk58 = 0x80;
    GraphicsLoad_Run(&load);
    func_0201b798(load.file);
    work->unk5C = load.file;

    func_0201bafc(&load2);
    load2.file = func_02006d98(data_ov015_0226a07c, 4);
    load2.layer = 7;
    load2.x = 0;
    load2.y = 0;
    load2.map = 0;
    load2.tileOffset = 0;
    load2.paletteOffset = 0xa0;
    load2.unk14_4 = 0;
    GraphicsLoad_Run(&load2);
    func_0201b798(load2.file);
    func_02006d70(load2.file);

    SpriteList_MakeMatrix(((gSinCosTable_Deg270[0].sine << 12) >> 12) + 0x1040,
                          0x1040 - ((gSinCosTable_QuarterTurn[0].sine << 12) >> 12), 0, scaled.m);
    G2x_SetBGyAffine_((void *)REG_DB_BG3PA, &scaled, 0x80, 0x60, 0, 0);
}
