typedef struct {
    char pad0[0x18];
    unsigned int source;
    unsigned int dest;
    unsigned int remaining;
    unsigned int dma;
    void (*callback)(void *argument);
    void *callbackArg;
    char pad30[4];
    unsigned int flags;
} CardService;

typedef struct CardRomReader {
    void (*read)(struct CardRomReader *request);
} CardRomReader;

extern CardService data_021b4fe0;
extern unsigned int data_021b55c0;
extern CardRomReader data_021b55e0;
extern void func_02051a10(void);
extern void func_020525d0(CardRomReader *request);
extern void CARD_InitPulledOutCallback(void);

void CARD_Init(void) {
    CardService *const service = &data_021b4fe0;

    if (service->flags != 0) {
        return;
    }
    service->flags = 1;
    service->source = service->dest = service->remaining = 0;
    service->dma = -1;
    service->callback = 0;
    service->callbackArg = 0;
    data_021b55c0 = 0;
    func_02051a10();
    data_021b55e0.read = func_020525d0;
    CARD_InitPulledOutCallback();
}
