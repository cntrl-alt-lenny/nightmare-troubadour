#include "game/memory_clear.h"

typedef unsigned short u16;
typedef unsigned int u32;
typedef struct CardData CardData;

typedef struct {
    char pad0[4];
    u32 unk4_0 : 3;
    u32 unk4_3 : 29;
} Struct_02096fa8;

typedef struct Struct_ov004_021bdadc Struct_ov004_021bdadc;
typedef struct Unk021bdcc8 Unk021bdcc8;

#define REG_DISPCNT (*(volatile u32 *)0x04000000)
#define REG_POWCNT1 (*(volatile u16 *)0x04000304)
#define REG_DB_DISPCNT (*(volatile u32 *)0x04001000)

extern u32 data_02093e54;
extern u32 data_02067c84;
extern Struct_02096fa8 data_02096fa8;
extern CardData data_ov004_021bece8;
extern char data_ov004_021bed30[];
extern char data_ov004_021beda4[];
extern char data_ov004_021bedd4[];

extern void Screen_Reset(void);
extern void GX_SetBankForLCDC(int banks);
extern u32 func_02043820(void);
extern void GX_SetBankForBG(int banks);
extern void GX_SetBankForOBJ(int banks);
extern void GX_SetBankForBGExtPltt(int banks);
extern void GX_SetBankForOBJExtPltt(int banks);
extern void GX_SetBankForTex(int banks);
extern void GX_SetBankForTexPltt(int banks);
extern void GX_SetBankForSubBG(int banks);
extern void GX_SetBankForSubOBJ(int banks);
extern void GX_SetGraphicsMode(u32 displayMode, u32 bgMode, u32 bg0Is3d);
extern void GXS_SetGraphicsMode(unsigned int v);
extern void GX_DispOn(void);
extern void func_02005c1c(int mask);
extern void Text_SetWidthModeForLanguage(int language);
extern void func_02027eb8(CardData *files);
extern void func_02027d90(int language);
extern void func_02026fd4(int unusedLanguage);
extern int func_0201f308(void);
extern int ScriptPlayer_SetOption(int option, int value);
extern void func_0200ecf8(void);
extern int func_02010240(int textureBanks, int paletteBanks, u32 compressedEnd, u32 compressedStart, u32 paletteStart);
extern int func_ov004_021bd180(void *self);
extern int func_ov004_021bdadc(Struct_ov004_021bdadc *self);
extern int func_ov004_021bdcc8(Unk021bdcc8 *self);

int func_ov004_021bb550(void) {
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
    GX_SetBankForTex(0xc);
    GX_SetBankForTexPltt(0x10);
    GX_SetBankForSubBG(0x80);
    GX_SetBankForSubOBJ(0x100);
    REG_POWCNT1 |= 0x8000;
    GX_SetGraphicsMode(1, 0, 1);
    GXS_SetGraphicsMode(0);
    REG_DISPCNT &= ~0x1f00;
    GX_DispOn();
    REG_DB_DISPCNT &= ~0x1f00;
    REG_DB_DISPCNT |= 0x10000;
    data_02093e54 = 1;
    data_02067c84 = 0;
    func_02005c1c(8);

    Text_SetWidthModeForLanguage(data_02096fa8.unk4_0);
    func_02027eb8(&data_ov004_021bece8);
    func_02027d90(data_02096fa8.unk4_0);
    func_02026fd4(data_02096fa8.unk4_0);
    func_0201f308();
    ScriptPlayer_SetOption(0, 1);
    func_0200ecf8();
    func_02010240(0xc, 0x10, 0x18000, 0, 0x3000);
    func_ov004_021bd180(data_ov004_021bed30);
    func_ov004_021bdadc((Struct_ov004_021bdadc *)data_ov004_021beda4);
    func_ov004_021bdcc8((Unk021bdcc8 *)data_ov004_021bedd4);
    return 1;
}
