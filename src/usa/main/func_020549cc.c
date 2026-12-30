#include "../game/pxi_callbacks.h"
extern int data_021b4288;
extern int (*data_021b428c)(void);

extern void Cartridge_InitLock(void);
extern void PXI_Init(void);
extern int PXI_IsCallbackReady(int tag, int processor);
extern void func_02054810(void);
extern void CTRDGi_CallbackForInitModuleInfo(int unused, void *payload, int error);
extern void func_02054774(int tag, void *payload, int error);

void func_020549cc(void) {
    if (data_021b4288) {
        return;
    }
    data_021b4288 = 1;
    Cartridge_InitLock();
    PXI_Init();
    while (PXI_IsCallbackReady(13, 1) == 0) {
    }
    PXI_SetFifoRecvCallback(13, CTRDGi_CallbackForInitModuleInfo);
    func_02054810();
    PXI_SetFifoRecvCallback(13, 0);
    PXI_SetFifoRecvCallback(13, func_02054774);
    data_021b428c = 0;
}
