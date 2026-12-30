typedef struct CardService {
    char pad0[0x30];
    void (*task)(struct CardService *service);
    unsigned int flags;
    char pad38[4];
    char taskThread[0x94];
    void *requestThread;
} CardService;

extern CardService data_021b4fe0;
extern int OS_DisableIrq(void);
extern int OS_RestoreIrq(int state);
extern void func_02048614(void *queue);

void func_02051cf4(void) {
    CardService *service = &data_021b4fe0;

    for (;;) {
        int saved = OS_DisableIrq();

        for (;;) {
            if (service->flags & 8) {
                break;
            }
            service->requestThread = &service->taskThread;
            func_02048614(0);
        }
        OS_RestoreIrq(saved);
        service->task(service);
    }
}
