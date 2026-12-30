#include "../game/pxi_callbacks.h"
extern int data_021b4188;
extern int (*data_021b418c)(void);

extern void Cartridge_InitLock(void);
extern void PXI_Init(void);
extern int PXI_IsCallbackReady(int tag, int processor);
extern void func_020547d0(void);
extern void CTRDGi_CallbackForInitModuleInfo(int unused, void *payload, int error);
extern void func_02054734(int tag, void *payload, int error);

void func_0205498c(void) {
    if (data_021b4188) {
        return;
    }
    data_021b4188 = 1;
    Cartridge_InitLock();
    PXI_Init();
    while (PXI_IsCallbackReady(13, 1) == 0) {
    }
    PXI_SetFifoRecvCallback(13, CTRDGi_CallbackForInitModuleInfo);
    func_020547d0();
    PXI_SetFifoRecvCallback(13, 0);
    PXI_SetFifoRecvCallback(13, func_02054734);
    data_021b418c = 0;
}
