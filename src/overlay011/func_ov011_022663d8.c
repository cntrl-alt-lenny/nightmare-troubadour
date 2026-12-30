#include "game/memory_clear.h"

typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    void *file;
    int unk4;
    int map;
    int tileOffset;
    short paletteOffset;
    u16 spriteCount;
    u16 layer : 4;
    u16 unk14_4 : 1;
    u16 unk14_5 : 11;
    u16 unk16;
    u32 unk18_0 : 7;
    u32 unk18_7 : 7;
    u32 unk18_14 : 3;
    u32 unk18_17 : 15;
    int unk1c;
    int unk20;
} GraphicsLoadRequest;

typedef struct {
    int unk0;
} UnkStruct_0227b6b0;

struct Mtx22 {
    int m[4];
};

extern UnkStruct_0227b6b0 data_ov011_0227b6b0;
extern struct Mtx22 data_ov011_0227b6b4;
extern const char data_ov011_0226bfc8[];
extern void GXS_SetGraphicsMode(unsigned int v);
extern void SpriteList_MakeMatrix(int scaleX, int scaleY, int angle, int *matrix);
extern void G2x_SetBGyAffine_(u32 regAddress, const struct Mtx22 *mtx, s32 centerX, s32 centerY, s32 scrollX, s32 scrollY);
extern int func_0201bafc(void *dest);
extern void *func_02006d98(const char *name, int align);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern void func_02006d70(void *arg0);
extern void Ov000_ShowPlanes(int screen, int planes);
extern void func_0202905c(int arg0, int arg1);
extern void func_02028d60(int arg0);

void func_ov011_022663d8(void)
{
    GraphicsLoadRequest load;
    volatile u16 *bg3 = (volatile u16 *)0x0400100e;
    volatile u16 *bg0 = (volatile u16 *)0x04001008;
    volatile u16 *bg1 = (volatile u16 *)0x0400100a;
    volatile u16 *bg2 = (volatile u16 *)0x0400100c;

    MI_CpuClear32(&data_ov011_0227b6b0, sizeof(data_ov011_0227b6b0));
    GXS_SetGraphicsMode(3);
    *bg3 = (*bg3 & ~3) | 2;
    *bg3 = (*bg3 & 0x43) | 0x684;
    SpriteList_MakeMatrix(0x1000, 0x1000, 0, data_ov011_0227b6b4.m);
    G2x_SetBGyAffine_(0x4001030, &data_ov011_0227b6b4, 64, 64, 12, -32);
    *bg0 = (*bg0 & ~3) | 3;
    *bg0 = (*bg0 & 0x43) | 0x90;
    func_0201bafc(&load);
    load.file = func_02006d98(data_ov011_0226bfc8, 4);
    load.layer = 5;
    load.unk18_0 = 0;
    load.map = 0;
    load.unk18_7 = 0;
    load.unk18_14 = 0;
    load.tileOffset = 0;
    load.paletteOffset = 0;
    load.unk14_4 = 1;
    GraphicsLoad_Run(&load);
    func_02006d70(load.file);
    Ov000_ShowPlanes(1, 1);
    *bg1 &= ~3;
    *bg1 = (*bg1 & 0x43) | 0x208;
    *bg2 &= ~3;
    *bg2 = (*bg2 & 0x43) | 0x408;
    func_0202905c(6, 7);
    func_02028d60(1);
}
