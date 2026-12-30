typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef void (*WmCallback)(void *event);

typedef struct {
    u16 unk0;
    u16 unk2;
    void **unk4;
    int unk8;
    int unkc;
    int unk10;
} MessageQueue;

typedef struct {
    u16 command;
    u16 unk2;
    int arguments[63];
} WmCommandBuffer;

typedef struct {
    u8 *unk0;
    u8 *unk4;
    char pad8[4];
    u8 *unkc;
    u8 *unk10;
    u16 unk14;
    char pad16[0x146];
    int unk15c;
} WmSystemWork;

extern u16 gWmInitialized;
extern WmSystemWork *gWmSystemWork;
extern MessageQueue data_021b5810;
extern void *data_021b5824[10];
extern WmCommandBuffer data_021b58a0[10];
extern void PXI_Init(void);
extern int PXI_IsCallbackReady(int tag, int processor);
extern void DC_InvalidateRange(void *p, unsigned int size);
extern void MI_DmaFill32(u32 dmaNo, void *src, u32 value, u32 size);
extern void WmClearFifoRecvFlag(void);
extern int func_020539a0(int port, WmCallback callback, int arg);
extern void func_02048ec4(MessageQueue *queue, void **messages, int capacity);
extern void DC_StoreRange(const void *start, u32 size);
extern int OS_SendMessage(MessageQueue *queue, void *message, int flags);
extern void func_02052d48(int tag, void *data, int error);
extern void PXI_SetFifoRecvCallback(int slot, void (*value)(int, void *, int));

int func_020533f8(u8 *memory, u32 dma, u32 size) {
    int i;
    int j;
    WmCommandBuffer *command;

    if (gWmInitialized) {
        return 3;
    }
    gWmInitialized = 1;
    if (memory == 0) {
        gWmInitialized = 0;
        return 6;
    }
    if (dma > 3) {
        gWmInitialized = 0;
        return 6;
    }
    if ((u32)memory & 0x1f) {
        gWmInitialized = 0;
        return 6;
    }
    PXI_Init();
    if (!PXI_IsCallbackReady(0xa, 1)) {
        gWmInitialized = 0;
        return 4;
    }
    DC_InvalidateRange(memory, size);
    MI_DmaFill32(dma, memory, 0, size);
    gWmSystemWork = (WmSystemWork *)memory;
    gWmSystemWork->unk0 = memory + 0xa00;
    gWmSystemWork->unk4 = gWmSystemWork->unk0 + 0x300;
    gWmSystemWork->unkc = gWmSystemWork->unk4 + 0x800;
    gWmSystemWork->unk10 = gWmSystemWork->unkc + 0x100;
    WmClearFifoRecvFlag();
    gWmSystemWork->unk14 = dma;
    gWmSystemWork->unk15c = 0;
    for (i = 0; i < 16; i++) {
        func_020539a0((u16)i, 0, 0);
    }
    func_02048ec4(&data_021b5810, data_021b5824, 10);
    for (command = data_021b58a0, j = 0; j < 10; j++) {
        command->command = 0x8000;
        DC_StoreRange(command, 2);
        OS_SendMessage(&data_021b5810, command, 1);
        command++;
    }
    PXI_SetFifoRecvCallback(0xa, func_02052d48);
    return 0;
}
