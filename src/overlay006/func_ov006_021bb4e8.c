#include "game/memory_clear.h"
#include "game/ov006_shared.h"
#include "game/save.h"
#include "game/shared_scene.h"

typedef struct CardData CardData;

extern u32 data_02093e54;
extern u32 data_02067c84;
extern CardData data_ov006_021c0328;
extern const char data_ov006_021bf150[];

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
extern void func_02005c1c(int mask);
extern void Text_SetWidthModeForLanguage(int language);
extern void func_02027eb8(CardData *files);
extern void func_02027d90(int language);
extern void func_02026fd4(int unusedLanguage);
extern void func_02026e80(const char *name);
extern int func_0201f308(void);
extern int ScriptPlayer_SetOption(int option, int value);
extern int func_ov006_021be710(Ov006_021bb7dc *self);
extern int func_ov006_021bf034(Ov006_021c03f4 *self);

int func_ov006_021bb4e8(void) {
    MI_CpuFillFast((void *)0x7000000, 0xc0, 0x400);
    MI_CpuFillFast((void *)0x7000400, 0xc0, 0x400);
    MI_CpuClearFast((void *)0x5000000, 0x400);
    MI_CpuClearFast((void *)0x5000400, 0x400);
    Screen_Reset();
    GX_SetBankForLCDC(0x1ff);
    MI_CpuClearFast((void *)0x6800000, 0xa4000);
    func_02043820();
    GX_SetBankForBG(1);
    GX_SetBankForOBJ(2);
    GX_SetBankForSubBG(4);
    GX_SetBankForSubOBJ(8);
    GX_SetBankForBGExtPltt(0x20);
    GX_SetBankForOBJExtPltt(0x40);
    GX_SetBankForSubBGExtPltt(0x80);
    GX_SetBankForSubOBJExtPltt(0x100);
    *(volatile u16 *)0x4000304 |= 0x8000;
    GX_SetGraphicsMode(1, 0, 0);
    GXS_SetGraphicsMode(0);
    *(volatile u32 *)0x4000000 &= ~0x1f00;
    GX_DispOn();
    *(volatile u32 *)0x4001000 &= ~0x1f00;
    *(volatile u32 *)0x4001000 |= 0x10000;
    data_02093e54 = 0;
    data_02067c84 = 1;
    func_02005c1c(4);
    Text_SetWidthModeForLanguage(gSave.language);
    func_02027eb8(&data_ov006_021c0328);
    func_02027d90(gSave.language);
    func_02026fd4(gSave.language);
    func_02026e80(data_ov006_021bf150);
    func_0201f308();
    ScriptPlayer_SetOption(0, 1);
    ScriptPlayer_SetOption(1, 1);
    func_ov006_021be710(&data_ov006_021c0370);
    func_ov006_021bf034(&data_ov006_021c03f4);
    if (gSharedState.result == 0) {
        data_ov006_021c0370.unk10 = 0;
    } else {
        int mode = gSharedState.duelResult;
        data_ov006_021c0370.unk10 = 1;
        data_ov006_021c0370.unk14 = mode == 1 ? 1 : 0;
    }
    return 1;
}
