#include <nitro/io.h>
#include "../game/scene2d.h"
#include <nitro/os_irq.h>
#include <nitro/mi.h>
#include "../game/gx_dma.h"
#include "../game/shared_scene.h"
#include "../game/thread_state.h"

typedef void (*IrqCallback)(void);

extern void *data_02092538;
extern int data_0209253c[];

extern void func_0204852c(void);
extern void func_020427cc(void);
extern void func_02042950(void);
extern void PXI_Init(void);
extern void RTC_Init(void);
extern void func_020066f4(void);
extern unsigned int OS_EnableIrqMask(unsigned int mask);
extern int GX_VBlankIntr(int enable);
extern int OS_EnableInterrupts(void);
extern void FS_Init(u32 dmaChannel);
extern unsigned int OS_GetArenaLo(unsigned int idx);
extern unsigned int OS_GetArenaHi(unsigned int idx);
extern void func_02009028(void);
extern void func_02007138(void);
extern void Scene_SetFunction(SceneStep scene);
extern void func_020083c0(void);
extern void GX_SetBankForLCDC(int banks);
extern u32 func_02042b78(void);
extern void G3d_InstallCommandBuffer(int *p);
extern void VBlankIntrWait(void);
extern void func_02006928(void);
extern int func_02009084(void);

void func_020069bc(void) {
    MI_CpuClear16(&gSharedState, sizeof(gSharedState));
    func_0204852c();
    func_020427cc();
    gGxDmaChannel = 1;
    func_02042950();
    PXI_Init();
    RTC_Init();
    REG_POWCNT1 &= ~0x8000;
    func_020066f4();
    data_02092538 = gOsThreadInfo.current;
    OS_SetIrqFunction(1, func_02006928);
    OS_EnableIrqMask(0x40000);
    OS_EnableIrqMask(1);
    GX_VBlankIntr(1);
    (void)REG_IME;
    REG_IME = 1;
    OS_EnableInterrupts();
    FS_Init(2);
    OS_GetArenaLo(4);
    OS_GetArenaHi(4);
    func_02009028();
    func_02007138();
    Scene_SetFunction(func_02009084);
    func_020083c0();
    REG_POWCNT1 = (REG_POWCNT1 & ~0x20e) | 0x20e;
    GX_SetBankForLCDC(0x1ff);
    MI_CpuClearFast((void *)0x6800000, 0xa4000);
    func_02042b78();
    G3d_InstallCommandBuffer(data_0209253c);
    GX_VBlankIntr(1);
    VBlankIntrWait();
}
