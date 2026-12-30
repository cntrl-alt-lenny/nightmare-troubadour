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

extern CardService gCartridgeState;
extern unsigned int data_021b55c0;
extern CardRomReader gCardRomReader;
extern void func_02051a10(void);
extern void CARDi_ReadCard(CardRomReader *request);
extern void CARD_InitPulledOutCallback(void);

void CARD_Init(void) {
    CardService *const service = &gCartridgeState;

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
    gCardRomReader.read = CARDi_ReadCard;
    CARD_InitPulledOutCallback();
}
