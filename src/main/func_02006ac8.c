#include "game/memory_clear.h"

typedef unsigned short u16;
typedef unsigned int u32;
typedef int (*SceneStep)(void);
typedef void (*IrqCallback)(void);

typedef struct {
    char pad0[0xd08];
    int unkd08;
    char padd0c[0xf8];
} Struct_02094160;

typedef struct Thread Thread;
typedef struct ThreadInfo {
    u16 unk0, unk2, unk4, unk6;
    Thread *unk8;
    Thread *unkc;
    void (*unk10)(Thread *old, Thread *next);
} ThreadInfo;

#define REG_IME (*(volatile u16 *)0x4000208)
#define REG_POWCNT1 (*(volatile u16 *)0x4000304)

extern Struct_02094160 gSharedState;
extern u32 gGxDmaChannel;
extern ThreadInfo gOsThreadInfo;
extern void *data_02093e58;
extern int data_02093e5c[];

extern void func_020491b0(void);
extern void func_02043474(void);
extern void func_020435f8(void);
extern void PXI_Init(void);
extern void RTC_Init(void);
extern void func_020067fc(void);
extern void OS_SetIrqFunction(unsigned int mask, IrqCallback callback);
extern unsigned int OS_EnableIrqMask(unsigned int mask);
extern int GX_VBlankIntr(int enable);
extern int OS_EnableInterrupts(void);
extern void FS_Init(u32 dmaChannel);
extern unsigned int OS_GetArenaLo(unsigned int idx);
extern unsigned int OS_GetArenaHi(unsigned int idx);
extern void func_020091e4(void);
extern void func_02007244(void);
extern void Scene_SetFunction(SceneStep scene);
extern void func_020084e8(void);
extern void GX_SetBankForLCDC(int banks);
extern u32 func_02043820(void);
extern void G3d_InstallCommandBuffer(int *p);
extern void VBlankIntrWait(void);
extern void func_02006a34(void);
extern int func_02009240(void);

void func_02006ac8(void) {
    MI_CpuClear16(&gSharedState, sizeof(gSharedState));
    func_020491b0();
    func_02043474();
    gGxDmaChannel = 1;
    func_020435f8();
    PXI_Init();
    RTC_Init();
    REG_POWCNT1 &= ~0x8000;
    func_020067fc();
    data_02093e58 = gOsThreadInfo.unk8;
    OS_SetIrqFunction(1, func_02006a34);
    OS_EnableIrqMask(0x40000);
    OS_EnableIrqMask(1);
    GX_VBlankIntr(1);
    (void)REG_IME;
    REG_IME = 1;
    OS_EnableInterrupts();
    FS_Init(2);
    OS_GetArenaLo(4);
    OS_GetArenaHi(4);
    func_020091e4();
    func_02007244();
    Scene_SetFunction(func_02009240);
    func_020084e8();
    REG_POWCNT1 = (REG_POWCNT1 & ~0x20e) | 0x20e;
    GX_SetBankForLCDC(0x1ff);
    MI_CpuClearFast((void *)0x6800000, 0xa4000);
    func_02043820();
    G3d_InstallCommandBuffer(data_02093e5c);
    GX_VBlankIntr(1);
    VBlankIntrWait();
}
