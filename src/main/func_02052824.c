typedef struct {
    char pad0[0x18];
    unsigned int source;
    char *dest;
    unsigned int remaining;
    unsigned int dma;
} CardService;

extern CardService data_021b4fe0;
extern void MI_StopDma(int channel);
extern unsigned int OS_DisableIrqMask(unsigned int mask);
extern unsigned int OS_ResetRequestIrqMask(unsigned int value);
extern void func_02052990(void);
extern void func_02052898(void);

void func_02052824(void) {
    MI_StopDma(data_021b4fe0.dma);
    data_021b4fe0.source += 0x200;
    data_021b4fe0.dest += 0x200;
    data_021b4fe0.remaining -= 0x200;
    if (data_021b4fe0.remaining == 0) {
        OS_DisableIrqMask(0x80000);
        OS_ResetRequestIrqMask(0x80000);
        func_02052990();
    } else {
        func_02052898();
    }
}
