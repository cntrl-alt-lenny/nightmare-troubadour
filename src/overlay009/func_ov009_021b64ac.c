#include "game/memory_clear.h"

typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    char pad0[0x10];
    int unk10;
} Struct_021b6954;
typedef Struct_021b6954 Struct_021b6880;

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
extern int func_ov009_021b6880(Struct_021b6880 *arg0);
extern u32 data_02093e54;
extern u32 data_02067c84;
extern Struct_021b6954 data_ov009_021b6954;

int func_ov009_021b64ac(void) {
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
    GX_SetBankForSubBG(4);
    GX_SetBankForSubOBJ(8);
    GX_SetBankForBGExtPltt(0x20);
    GX_SetBankForOBJExtPltt(0x40);
    GX_SetBankForSubBGExtPltt(0x80);
    GX_SetBankForSubOBJExtPltt(0x100);
    *(volatile u16 *)0x04000304 |= 0x8000;
    GX_SetGraphicsMode(1, 0, 0);
    GXS_SetGraphicsMode(0);
    *(volatile u32 *)0x04000000 &= ~0x1f00;
    GX_DispOn();
    *(volatile u32 *)0x04001000 &= ~0x1f00;
    *(volatile u32 *)0x04001000 |= 0x10000;
    data_02093e54 = 0;
    data_02067c84 = 1;
    func_0201f308();
    ScriptPlayer_SetOption(0, 1);
    ScriptPlayer_SetOption(1, 1);
    func_ov009_021b6880(&data_ov009_021b6954);
    return 1;
}
