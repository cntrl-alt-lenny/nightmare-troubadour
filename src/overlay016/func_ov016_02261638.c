#include "game/ov016_shared.h"
#include "game/shared_scene.h"
#include "game/memory_clear.h"
#include "game/main_shared.h"

typedef struct {
    char pad0[0x488];
    u32 unk488_0 : 2;
    u32 unk488_2 : 4;
    u32 : 26;
    int unk48c;
    char pad490[4];
    u32 unk494_0 : 7;
    u32 unk494_7 : 1;
    u32 unk494_8 : 14;
    u32 unk494_22 : 1;
    u32 : 9;
} UnkStruct_02019a88;

typedef struct {
    char pad0[0x18];
    int *gameOffsets;
    char *gameText;
    int *unk20;
    char *unk24;
    char *unk28;
    char pad2c[0x10];
} CardData;

typedef struct {
    char pad0[0x14];
    u16 unk14;
} Unk02094e60;

extern Main_02096fa8 gSave;
extern Unk02094e60 data_02094e60;
extern const u16 data_ov016_0226332c;
extern UnkStruct_02019a88 *func_02019a88(void);
extern int func_02007754(void);
extern void func_02027eb8(CardData *files);
extern void func_02027d90(int language);
extern u8 func_020275d8(int id);
extern void func_02027bd4(void);
extern void NNS_G3dInit(void);
extern void NNS_G3dGlbInit(void);
extern void Screen_Reset(void);
extern void GX_SetBankForLCDC(int banks);
extern u32 func_02043820(void);
extern void func_ov000_021b81b4(void);
extern void G3X_InitMtxStack(void);
extern void GX_SetBankForTex(int banks);
extern void GX_SetBankForTexPltt(int banks);
extern void GX_SetBankForBG(int banks);
extern void GX_SetBankForOBJ(int banks);
extern void GX_SetGraphicsMode(u32 displayMode, u32 bgMode, u32 bg0Is3d);
extern void G2x_SetPlaneBrightness(volatile u16 *reg, s32 planes, s32 brightness);
extern void Ov000_ShowPlanes(int screen, int planes);
extern void func_ov016_02261c04(void);
extern void GX_SetBankForSubBG(int banks);
extern void GX_SetBankForSubOBJ(int banks);
extern void GX_SetBankForSubBGExtPltt(int banks);
extern void GX_SetBankForSubOBJExtPltt(int banks);
extern void GXS_SetGraphicsMode(unsigned int v);
extern void func_02006308(int engines);
extern int func_02013010(void);
extern void func_ov016_022607c0(void);
extern int func_02013968(void);
extern int func_02013834(void);
extern void func_ov016_02260578(void);
extern void func_ov000_021c1580(void);
extern void func_ov000_021c00e4(int arg0);
extern void func_ov000_021c0124(int arg0);
extern void func_ov000_021c0114(int arg0);
extern void func_ov000_021c00f4(int arg0);
extern void func_ov000_021c0104(int arg0);
extern int func_ov000_021c111c(void);
extern void func_ov000_021c3658(int arg0);
extern void func_ov000_021c1c90(int value);
extern void func_02005c1c(int mask);
extern void GX_LoadBGPltt(const void *src, unsigned int offset, unsigned int size);
extern void GXS_LoadBGPltt(const void *src, unsigned int offset, unsigned int size);
extern void func_ov016_02261cc0(int a, int b, int c);
extern void func_ov016_02262330(int size);
extern int func_ov016_02261d08(void);
extern int func_ov016_0226218c(void);

static inline void InitGraphics(Ov016Work *work) {
    MI_CpuClear32(work, sizeof(*work));
    NNS_G3dInit();
    NNS_G3dGlbInit();
    Screen_Reset();
    GX_SetBankForLCDC(0x1ff);
    MI_CpuClearFast((void *)0x06800000, 0xa4000);
    func_02043820();
}

static inline void ClearPalettes(void) {
    MI_CpuClearFast((void *)0x05000000, 0x400);
    MI_CpuClearFast((void *)0x05000400, 0x400);
}

int func_ov016_02261638(void) {
    Ov016Work *work = &data_ov016_02269080;
    Ov016Record *record;
    int index;

    func_02019a88()->unk494_22 = 0;
    if (func_02007754()) {
        CardData files;
        int count = 3;

        func_02027eb8(&files);
        func_02027d90(gSave.language);
        count -= func_020275d8(0x18aa);
        func_02027bd4();
        if (count > 0) {
            data_02094e60.unk14 = 0x18aa;
            gSharedState.step = 4;
            gSharedState.result = 99;
            gSharedState.newCards = count;
            return 0;
        }
    }

    InitGraphics(work);
    MI_CpuFillFast((void *)0x07000000, 0xc0, 0x400);
    MI_CpuFillFast((void *)0x07000400, 0xc0, 0x400);
    ClearPalettes();
    func_ov000_021b81b4();
    G3X_InitMtxStack();
    GX_SetBankForTex(3);
    GX_SetBankForTexPltt(0x10);
    GX_SetBankForBG(0x20);
    GX_SetBankForOBJ(0x40);
    GX_SetGraphicsMode(1, 0, 1);
    G2x_SetPlaneBrightness((volatile u16 *)0x04000050, 0x3f, -16);
    G2x_SetPlaneBrightness((volatile u16 *)0x04001050, 0x3f, -16);
    Ov000_ShowPlanes(0, 7);
    *(volatile u32 *)0x04000000 &= ~0x07000000;
    *(volatile u32 *)0x04000000 &= ~0x38000000;
    *(volatile u16 *)0x0400000a = (*(volatile u16 *)0x0400000a & 0x43) | 0x14;
    *(volatile u16 *)0x0400000c = (*(volatile u16 *)0x0400000c & 0x43) | 0x184;
    *(volatile u16 *)0x04000008 = (*(volatile u16 *)0x04000008 & ~3) | 3;
    *(volatile u16 *)0x0400000a &= ~3;
    *(volatile u16 *)0x04000060 &= ~0x3002;
    *(volatile u16 *)0x04000060 = (*(volatile u16 *)0x04000060 & ~0x3000) | 0x10;
    *(volatile u16 *)0x04000060 &= 0xcffb;
    *(volatile u16 *)0x04000060 = (*(volatile u16 *)0x04000060 & ~0x3000) | 8;
    *(volatile u32 *)0x04000540 = 2;
    *(volatile u32 *)0x04000580 = 0xbfff0000;
    func_ov016_02261c04();
    GX_SetBankForSubBG(4);
    GX_SetBankForSubOBJ(8);
    GX_SetBankForSubBGExtPltt(0x80);
    GX_SetBankForSubOBJExtPltt(0x100);
    GXS_SetGraphicsMode(0);
    Ov000_ShowPlanes(1, 0x10);
    func_02006308(1);
    func_02006308(2);

    work->unk898 = gSharedState.choice;
    work->unk897 = func_02013010();
    work->unk898 %= 4;
    record = &data_ov016_02262f4c[work->unk898];
    index = func_02019a88()->unk488_2;
    if (func_02019a88()->unk494_7) {
        work->unk890 = -1;
    } else if (index != 15 && index < record->unk20[0]) {
        work->unk890 = index;
        if (work->unk890 != -1) {
            work->unk891 = -2;
        }
    } else {
        switch (work->unk898) {
        case 0:
        case 1:
            work->unk890 = -1;
            break;
        case 2:
        case 3:
            work->unk890 = 0;
            break;
        }
    }
    gSharedState.result = 0;
    func_ov016_022607c0();
    if (work->unk898 != 0 && !func_02013968() && !func_02013834()) {
        func_ov016_02260578();
    }
    func_ov000_021c1580();
    func_ov000_021c00e4(0x100);
    func_ov000_021c0124((int)func_ov016_02261cc0);
    func_ov000_021c0114((int)func_ov016_02262330);
    func_ov000_021c00f4((int)func_ov016_02261d08);
    func_ov000_021c0104((int)func_ov016_0226218c);
    func_ov000_021c111c();
    func_ov000_021c3658(1);
    func_ov000_021c1c90(0);
    func_02005c1c(4);
    *(volatile u16 *)0x04000304 &= ~0x8000;
    if (work->unk898 == 0) {
        *(u32 *)&work->unk898 |= 0x80000;
    }
    GX_LoadBGPltt(&data_ov016_0226332c, 0, 2);
    GXS_LoadBGPltt(&data_ov016_0226332c, 0, 2);
    return 1;
}
