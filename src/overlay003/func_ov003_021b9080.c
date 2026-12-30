#include "game/memory_clear.h"

typedef unsigned short u16;
typedef unsigned int u32;

typedef struct TextState TextState;

typedef struct {
    char pad0[4];
    u32 language : 3;
    u32 unk4_3 : 1;
    u32 unk4_4 : 28;
} Struct_02096fa8;

typedef struct ScriptHolder ScriptHolder;
typedef ScriptHolder Struct_ov003_021b97a0;

extern void Screen_Reset(void);
extern void GX_SetBankForLCDC(int banks);
extern u32 func_02043820(void);
extern void GX_SetBankForBG(int banks);
extern void GX_SetBankForOBJ(int banks);
extern void GX_SetBankForSubBG(int banks);
extern void GX_SetBankForSubOBJ(int banks);
extern void GX_SetBankForBGExtPltt(int banks);
extern void GX_SetBankForOBJExtPltt(int banks);
extern void GX_SetBankForSubBGExtPltt(int banks);
extern void GX_SetBankForSubOBJExtPltt(int banks);
extern void GX_SetGraphicsMode(u32 displayMode, u32 bgMode, u32 bg0Is3d);
extern void GXS_SetGraphicsMode(unsigned int v);
extern void GX_DispOn(void);
extern int func_0201f308(void);
extern int ScriptPlayer_SetOption(int option, int value);
extern void Text_InitArea(TextState *text, int width, int height);
extern void func_02005c1c(int mask);
extern void Text_SetWidthModeForLanguage(int language);
extern int func_ov003_021b97a0(Struct_ov003_021b97a0 *self);
extern u32 data_02093e54;
extern u32 data_02067c84;
extern TextState data_02093df0;
extern Struct_02096fa8 data_02096fa8;
extern ScriptHolder data_ov003_021bb3a8;

int func_ov003_021b9080(void) {
    MI_CpuFillFast((void *)0x07000000, 0xc0, 0x400);
    MI_CpuFillFast((void *)0x07000400, 0xc0, 0x400);
    MI_CpuClearFast((void *)0x05000000, 0x400);
    MI_CpuClearFast((void *)0x05000400, 0x400);
    Screen_Reset();
    GX_SetBankForLCDC(0x1ff);
    MI_CpuClearFast((void *)0x06800000, 0xa4000);
    func_02043820();
    GX_SetBankForBG(1);
    GX_SetBankForOBJ(2);
    GX_SetBankForBGExtPltt(0x40);
    GX_SetBankForOBJExtPltt(0x20);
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
    data_02093e54 = 0;
    data_02067c84 = 1;
    Text_InitArea(&data_02093df0, 0x20, 0x18);
    func_02005c1c(4);
    Text_SetWidthModeForLanguage(data_02096fa8.language);
    func_0201f308();
    ScriptPlayer_SetOption(0, 1);
    func_ov003_021b97a0(&data_ov003_021bb3a8);
    return 1;
}
