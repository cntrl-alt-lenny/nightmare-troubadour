#include <nitro/io.h>
#include "../game/scene2d.h"
#include <nitro/os_irq.h>
#include <nitro/mi.h>
#include "../game/gx_dma.h"
#include "../game/shared_scene.h"
#include "../game/thread_state.h"

typedef void (*IrqCallback)(void);

extern void *data_02092598;
extern int data_0209259c[];

extern void func_0204856c(void);
extern void func_0204280c(void);
extern void func_02042990(void);
extern void PXI_Init(void);
extern void RTC_Init(void);
extern void func_02006724(void);
extern unsigned int OS_EnableIrqMask(unsigned int mask);
extern int GX_VBlankIntr(int enable);
extern int OS_EnableInterrupts(void);
extern void FS_Init(u32 dmaChannel);
extern unsigned int OS_GetArenaLo(unsigned int idx);
extern unsigned int OS_GetArenaHi(unsigned int idx);
extern void func_0200905c(void);
extern void func_02007168(void);
extern void Scene_SetFunction(SceneStep scene);
extern void func_020083f0(void);
extern void GX_SetBankForLCDC(int banks);
extern u32 func_02042bb8(void);
extern void G3d_InstallCommandBuffer(int *p);
extern void VBlankIntrWait(void);
extern void func_02006958(void);
extern int func_020090b8(void);

void func_020069ec(void) {
    MI_CpuClear16(&gSharedState, sizeof(gSharedState));
    func_0204856c();
    func_0204280c();
    gGxDmaChannel = 1;
    func_02042990();
    PXI_Init();
    RTC_Init();
    REG_POWCNT1 &= ~0x8000;
    func_02006724();
    data_02092598 = gOsThreadInfo.current;
    OS_SetIrqFunction(1, func_02006958);
    OS_EnableIrqMask(0x40000);
    OS_EnableIrqMask(1);
    GX_VBlankIntr(1);
    (void)REG_IME;
    REG_IME = 1;
    OS_EnableInterrupts();
    FS_Init(2);
    OS_GetArenaLo(4);
    OS_GetArenaHi(4);
    func_0200905c();
    func_02007168();
    Scene_SetFunction(func_020090b8);
    func_020083f0();
    REG_POWCNT1 = (REG_POWCNT1 & ~0x20e) | 0x20e;
    GX_SetBankForLCDC(0x1ff);
    MI_CpuClearFast((void *)0x6800000, 0xa4000);
    func_02042bb8();
    G3d_InstallCommandBuffer(data_0209259c);
    GX_VBlankIntr(1);
    VBlankIntrWait();
}
