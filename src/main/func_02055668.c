extern int data_021b6328;
extern void (*data_021b632c)(void);

extern void Cartridge_InitLock(void);
extern void PXI_Init(void);
extern int PXI_IsCallbackReady(int tag, int processor);
extern void PXI_SetFifoRecvCallback(int slot, void (*value)(int, unsigned int, int));
extern void func_0205549c(void);
extern void CTRDGi_CallbackForInitModuleInfo(int unused, int x);
extern void func_02055400(int tag, unsigned int data);

void func_02055668(void) {
    if (data_021b6328) {
        return;
    }
    data_021b6328 = 1;
    Cartridge_InitLock();
    PXI_Init();
    while (PXI_IsCallbackReady(13, 1) == 0) {
    }
    PXI_SetFifoRecvCallback(13, (void (*)(int, unsigned int, int))CTRDGi_CallbackForInitModuleInfo);
    func_0205549c();
    PXI_SetFifoRecvCallback(13, 0);
    PXI_SetFifoRecvCallback(13, (void (*)(int, unsigned int, int))func_02055400);
    data_021b632c = 0;
}
