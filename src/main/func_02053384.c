typedef struct WmSystemWork WmSystemWork;

extern WmSystemWork *gWmSystemWork;
extern unsigned short gWmInitialized;
extern int WMi_CheckInitialized(void);
extern int WMi_CheckStateEx(int count, ...);
extern void WmClearFifoRecvFlag(void);
extern void PXI_SetFifoRecvCallback(int slot, void (*value)(int, unsigned int, int));

int func_02053384(void) {
    int result;

    if (WMi_CheckInitialized() != 0) {
        return 3;
    }
    result = WMi_CheckStateEx(1, 0);
    if (result != 0) {
        return result;
    }
    WmClearFifoRecvFlag();
    PXI_SetFifoRecvCallback(0xa, 0);
    gWmSystemWork = 0;
    gWmInitialized = 0;
    return 0;
}
