#include "game/memory_clear.h"

typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    char pad0[4];
    u32 language : 3;
    u32 unk4_3 : 1;
    u32 unk4_4 : 28;
} Struct_02096fa8;

typedef struct CardData CardData;
typedef struct {
    char pad0[0xc];
} Struct_02026c5c;

typedef struct Struct_ov010_021bfc3c Struct_ov010_021bfc3c;
typedef struct Unk021bf7c0 Unk021bf7c0;

extern u32 data_02093e54;
extern u32 data_02067c84;
extern Struct_02096fa8 data_02096fa8;
extern CardData data_ov010_021bfbe8;
extern Struct_02026c5c data_ov010_021bfc24;
extern char data_ov010_021bfc3c[];
extern char data_ov010_021c0844[];
extern char data_ov010_021c0870[];

extern void Screen_Reset(void);
extern void GX_SetBankForLCDC(int banks);
extern u32 func_02043820(void);
extern void GX_SetBankForBG(int banks);
extern void GX_SetBankForTex(int banks);
extern void GX_SetBankForTexPltt(int banks);
extern void GX_SetBankForSubBG(int banks);
extern void GX_SetBankForSubOBJ(int banks);
extern void GX_SetBankForSubBGExtPltt(int banks);
extern void GX_SetBankForSubOBJExtPltt(int banks);
extern void GX_SetGraphicsMode(u32 displayMode, u32 bgMode, u32 bg0Is3d);
extern void GXS_SetGraphicsMode(unsigned int v);
extern void GX_DispOn(void);
extern void func_02005c1c(int mask);
extern void Text_SetWidthModeForLanguage(int language);
extern void func_02027eb8(CardData *files);
extern void func_02027d90(int language);
extern void func_02026fd4(int unusedLanguage);
extern void func_02026c5c(void *arg0);
extern void func_02026b9c(int index);
extern int func_0201f308(void);
extern int ScriptPlayer_SetOption(int option, int value);
extern void func_0200ecf8(void);
extern int func_02010240(int textureBanks, int paletteBanks, u32 compressedEnd, u32 compressedStart, u32 paletteStart);
extern int func_ov010_021be654(Struct_ov010_021bfc3c *self);
extern int func_ov010_021bec10(void *self);
extern void func_ov010_021bf81c(Unk021bf7c0 *self);

int func_ov010_021bb4e4(void) {
    MI_CpuFillFast((void *)0x07000000, 0xc0, 0x400);
    MI_CpuFillFast((void *)0x07000400, 0xc0, 0x400);
    MI_CpuClearFast((void *)0x05000000, 0x400);
    MI_CpuClearFast((void *)0x05000400, 0x400);
    Screen_Reset();
    GX_SetBankForLCDC(0x1ff);
    MI_CpuClearFast((void *)0x06800000, 0xa4000);
    func_02043820();
    GX_SetBankForBG(0x60);
    GX_SetBankForTex(3);
    GX_SetBankForTexPltt(0x10);
    GX_SetBankForSubBG(4);
    GX_SetBankForSubOBJ(8);
    GX_SetBankForSubBGExtPltt(0x80);
    GX_SetBankForSubOBJExtPltt(0x100);
    *(volatile u16 *)0x04000304 |= 0x8000;
    GX_SetGraphicsMode(1, 0, 1);
    GXS_SetGraphicsMode(0);
    *(volatile u32 *)0x04000000 &= ~0x1f00;
    GX_DispOn();
    *(volatile u32 *)0x04001000 &= ~0x1f00;
    *(volatile u32 *)0x04001000 |= 0x10000;
    data_02093e54 = 1;
    data_02067c84 = 0;
    func_02005c1c(4);
    Text_SetWidthModeForLanguage(data_02096fa8.language);
    func_02027eb8(&data_ov010_021bfbe8);
    func_02027d90(data_02096fa8.language);
    func_02026fd4(data_02096fa8.language);
    func_02026c5c(&data_ov010_021bfc24);
    func_02026b9c(data_02096fa8.language);
    func_0201f308();
    ScriptPlayer_SetOption(0, 1);
    func_0200ecf8();
    func_02010240(3, 0x10, 0x18000, 0, 0x3000);
    func_ov010_021be654((Struct_ov010_021bfc3c *)data_ov010_021bfc3c);
    func_ov010_021bec10(data_ov010_021c0844);
    func_ov010_021bf81c((Unk021bf7c0 *)data_ov010_021c0870);
    return 1;
}
