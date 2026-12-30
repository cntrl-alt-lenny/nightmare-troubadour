typedef struct {
    char pad0[0x18];
    unsigned int source;
    char *dest;
    unsigned int remaining;
    unsigned int dma;
} CardService;

typedef struct CardRomReader {
    void (*read)(struct CardRomReader *request);
    unsigned int ctrl;
} CardRomReader;

extern CardService data_021b4fe0;
extern CardRomReader data_021b55e0;
extern void MIi_CardDmaCopy32(unsigned int dmaNo, unsigned int src, unsigned int dest,
    unsigned int size);
extern void CARDi_SetRomOp(unsigned int cmd, unsigned int arg);

void func_02052898(void) {
    CardService *const service = &data_021b4fe0;

    MIi_CardDmaCopy32(service->dma, 0x04100010, (unsigned int)service->dest, 0x200);
    CARDi_SetRomOp((service->source >> 8) | 0xb7000000, service->source << 24);
    *(volatile unsigned int *)0x040001a4 = data_021b55e0.ctrl;
}
