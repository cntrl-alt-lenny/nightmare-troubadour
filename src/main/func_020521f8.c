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
extern void DC_FlushRange(const void *start, u32 size);
extern void DC_WaitWriteBufferEmpty(void);
extern int func_02052aa8(CardService *service, int command, int count);
extern void func_02052370(CardService *service);

void func_020521f8(CardService *service) {
    u32 size;

    do {
        char *buffer = service->buffer;
        size = service->remaining;
        if (size > sizeof(service->buffer)) {
            size = sizeof(service->buffer);
        }
        MI_CpuCopyBytes(service->source, buffer, size);
        DC_FlushRange(service->buffer, size);
        DC_WaitWriteBufferEmpty();
        service->request->source = service->buffer;
        service->request->dest = service->dest;
        service->request->size = size;
        if (!func_02052aa8(service, 8, 10)) {
            break;
        }
        service->source += size;
        service->dest += size;
        service->remaining -= size;
    } while (service->remaining != 0);
    func_02052370(service);
}
