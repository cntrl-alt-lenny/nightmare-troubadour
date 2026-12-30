typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    int result;
    char pad4[8];
    const void *source;
    char *dest;
    u32 size;
    char pad18[0x28];
} CardRequest;

typedef struct {
    CardRequest *request;
    int requestNumber;
    int holderId;
    int lockDepth;
    u16 unk10;
    int unk14;
    const char *source;
    char *dest;
    u32 remaining;
    u32 dma;
    void (*callback)(void *argument);
    void *callbackArg;
    char pad30[4];
    u32 flags;
    u32 taskPriority;
    char taskThread[0x94];
    void *requestThread;
    void *busyQueue[2];
    char paddc[4];
    char buffer[0x100];
} CardService;

extern void MI_CpuCopyBytes(const void *src, void *dst, unsigned int size);
extern void DC_InvalidateRange(void *p, unsigned int size);
extern int func_02052aa8(CardService *service, int command, int count);
extern void func_02052370(CardService *service);

void func_020522b4(CardService *service) {
    u32 size;

    do {
        char *buffer = service->buffer;
        size = service->remaining;
        if (size > sizeof(service->buffer)) {
            size = sizeof(service->buffer);
        }
        DC_InvalidateRange(buffer, sizeof(service->buffer));
        service->request->source = service->source;
        service->request->dest = service->buffer;
        service->request->size = size;
        if (!func_02052aa8(service, 6, 1)) {
            break;
        }
        MI_CpuCopyBytes(service->buffer, service->dest, size);
        service->source += size;
        service->dest += size;
        service->remaining -= size;
    } while (service->remaining != 0);
    func_02052370(service);
}
