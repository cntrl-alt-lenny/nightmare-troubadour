typedef struct {
    int result;
} CardRequest;

typedef struct {
    CardRequest *request;
    char pad4[0x30];
    unsigned int flags;
    char pad38[0x9c];
    void *busyQueue[2];
} CardService;

extern CardService data_021b4fe0;
extern int OS_DisableIrq(void);
extern int OS_RestoreIrq(int state);
extern void func_02048614(void *queue);

int func_02051968(void) {
    CardService *const service = &data_021b4fe0;
    int saved = OS_DisableIrq();

    while (service->flags & 4) {
        func_02048614(&service->busyQueue);
    }
    OS_RestoreIrq(saved);
    return service->request->result == 0;
}
