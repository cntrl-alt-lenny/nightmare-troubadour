typedef unsigned short u16;
typedef unsigned int u32;

typedef struct OSThread {
    u32 unk0;
    void *unk4;
    char pad8[0x34];
    void (*unk3c)(void);
    char pad40[0x24];
    int unk64;
    struct OSThread *unk68;
    int unk6c;
    u32 unk70;
    int unk74;
    void *unk78;
    void *unk7c;
    void *unk80;
    u32 *unk84;
    u32 *unk88;
    int unk8c;
    u16 unk90;
} OSThread;

typedef struct {
    int result;
    char pad4[0x3c];
} CardRequest;

typedef struct {
    CardRequest *request;
    int requestNumber;
    int holderId;
    int lockDepth;
    u16 unk10;
    int unk14;
    u32 source;
    char *dest;
    u32 remaining;
    u32 dma;
    char pad28[0xc];
    u32 flags;
    u32 taskPriority;
    OSThread taskThread;
    void *requestThread;
    u16 unkd4;
} CardService;

extern int PXI_IsCallbackReady(int tag, int processor);
extern void OS_SpinWait(u32 cycles);
extern void DC_FlushRange(const void *start, u32 size);
extern void DC_WaitWriteBufferEmpty(void);
extern int PXI_SendWordByFifo(int tag, int data, int flag);
extern int OS_DisableIrq(void);
extern void OS_SleepThread(u16 *queue);
extern int OS_RestoreIrq(int state);

int func_02052aa8(CardService *service, int command, int count) {
    int saved;
    int result;

    const CardService *const state = service;
    if (!(state->flags & 2)) {
        service->flags |= 2;
        while (!PXI_IsCallbackReady(11, 1)) {
            OS_SpinWait(100);
        }
        func_02052aa8(service, 0, 1);
    }
    DC_FlushRange(service->request, sizeof(CardRequest));
    DC_WaitWriteBufferEmpty();
    do {
        service->requestNumber = command;
        service->flags |= 0x20;
        while (PXI_SendWordByFifo(11, command, 1) < 0) {
        }
        if (command == 0) {
            CardRequest *request = service->request;
            while (PXI_SendWordByFifo(11, (int)request, 1) < 0) {
            }
        }
        saved = OS_DisableIrq();
        while (service->flags & 0x20) {
            OS_SleepThread(0);
        }
        OS_RestoreIrq(saved);
        result = service->request->result;
    } while (result == 4 && --count > 0);
    return result == 0;
}
