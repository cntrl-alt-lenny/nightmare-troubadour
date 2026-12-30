typedef struct CardService {
    char pad0[0x30];
    void (*task)(struct CardService *service);
    unsigned int flags;
    char pad38[4];
    char taskThread[0x94];
    void *requestThread;
} CardService;

extern CardService gCartridgeState;
extern int OS_DisableIrq(void);
extern int OS_RestoreIrq(int state);
extern void OS_SleepThread(void *queue);

void func_02051cf4(void) {
    CardService *service = &gCartridgeState;

    for (;;) {
        int saved = OS_DisableIrq();

        for (;;) {
            if (service->flags & 8) {
                break;
            }
            service->requestThread = &service->taskThread;
            OS_SleepThread(0);
        }
        OS_RestoreIrq(saved);
        service->task(service);
    }
}
