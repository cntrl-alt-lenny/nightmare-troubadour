#include "game/memory_clear.h"

typedef unsigned short u16;
typedef unsigned int u32;

typedef struct GraphicsLoadRequest {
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
    u32 unk18_0 : 14;
    u32 unk18_14 : 3;
    u32 unk18_17 : 15;
    int unk1c;
    int unk20;
} GraphicsLoadRequest;

extern void *func_02006d98(const char *name, int align);
extern int func_0201bafc(void *dest);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern void func_02006d70(void *arg0);

typedef int s32;
typedef struct {
    char pad0[0xb6c];
    u32 unkb6c;
} Struct_02094160;

extern Struct_02094160 gSharedState;
extern const char data_ov020_0227edfc[];
extern const char data_ov020_0227ee1c[];
extern const char data_ov020_0227ee3c[];
extern const char data_ov020_0227ee58[];
extern void G2x_SetPlaneBrightness(volatile u16 *reg, s32 planes, s32 brightness);
extern int Vram_ResetBgBanks(void);
extern int Vram_ResetObjBanks(void);
extern void GX_SetBankForBG(int banks);
extern u16 *G2_GetBG2ScrPtr(void);
extern u16 *G2_GetBG3ScrPtr(void);
extern u16 *G2S_GetBG2ScrPtr(void);
extern u16 *G2S_GetBG3ScrPtr(void);
extern void GXS_SetGraphicsMode(unsigned int v);

void func_ov020_02265370(void) {
    GraphicsLoadRequest mainLoad, subLoad;
    void *firstFile, *secondFile;

    if (gSharedState.unkb6c >= 10 && gSharedState.unkb6c <= 13) {
        firstFile = func_02006d98(data_ov020_0227edfc, 4);
        secondFile = func_02006d98(data_ov020_0227ee1c, 4);
    } else {
        firstFile = func_02006d98(data_ov020_0227ee3c, 4);
        secondFile = func_02006d98(data_ov020_0227ee58, 4);
    }

    G2x_SetPlaneBrightness((volatile u16 *)0x04000050, 0x33, -16);
    G2x_SetPlaneBrightness((volatile u16 *)0x04001050, 0x33, -16);
    Vram_ResetBgBanks();
    Vram_ResetObjBanks();
    GX_SetBankForBG(0x60);
    *(volatile u32 *)0x04000018 = 0;
    *(volatile u16 *)0x0400000c &= ~3;
    *(volatile u16 *)0x0400000c = (*(volatile u16 *)0x0400000c & 0x43) | 0x780;
    MI_CpuClearFast(G2_GetBG2ScrPtr(), 0x800);
    *(volatile u32 *)0x0400001c = 0;
    *(volatile u16 *)0x0400000e &= ~3;
    *(volatile u16 *)0x0400000e = (*(volatile u16 *)0x0400000e & 0x43) | 0xf84;
    MI_CpuClearFast(G2_GetBG3ScrPtr(), 0x800);

    func_0201bafc(&mainLoad);
    mainLoad.layer = 2;
    mainLoad.map = 0;
    mainLoad.tileOffset = 0;
    mainLoad.paletteOffset = 0;
    mainLoad.file = firstFile;
    GraphicsLoad_Run(&mainLoad);

    func_0201bafc(&mainLoad);
    mainLoad.layer = 3;
    mainLoad.map = 0;
    mainLoad.tileOffset = 0;
    mainLoad.paletteOffset = -1;
    mainLoad.file = secondFile;
    GraphicsLoad_Run(&mainLoad);

    GXS_SetGraphicsMode(5);
    *(volatile u16 *)0x0400100c &= ~3;
    *(volatile u16 *)0x0400100c = (*(volatile u16 *)0x0400100c & 0x43) | 0x4210;
    MI_CpuClearFast(G2S_GetBG2ScrPtr(), 0x800);
    *(volatile u16 *)0x0400100e &= ~3;
    *(volatile u16 *)0x0400100e = (*(volatile u16 *)0x0400100e & 0x43) | 0x4318;
    MI_CpuClearFast(G2S_GetBG3ScrPtr(), 0x800);

    func_0201bafc(&subLoad);
    subLoad.layer = 7;
    subLoad.map = 0;
    subLoad.tileOffset = 0;
    subLoad.unk14_4 = 1;
    subLoad.unk18_14 = 7;
    subLoad.paletteOffset = 0x200;
    subLoad.file = firstFile;
    GraphicsLoad_Run(&subLoad);

    func_0201bafc(&subLoad);
    subLoad.layer = 8;
    subLoad.map = 0;
    subLoad.tileOffset = 0;
    subLoad.unk14_4 = 1;
    subLoad.unk18_14 = 7;
    subLoad.paletteOffset = 0x200;
    subLoad.file = secondFile;
    GraphicsLoad_Run(&subLoad);

    func_02006d70(firstFile);
    func_02006d70(secondFile);
}
