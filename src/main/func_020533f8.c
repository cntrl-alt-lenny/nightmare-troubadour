#include "game/types.h"
#include "game/wireless_library.h"

typedef struct {
    u16 unk0;
    u16 unk2;
    void **unk4;
    int unk8;
    int unkc;
    int unk10;
} MessageQueue;

extern MessageQueue data_021b5810;
extern void *data_021b5824[10];
extern WmCommandBuffer data_021b58a0[10];
extern void PXI_Init(void);
extern int PXI_IsCallbackReady(int tag, int processor);
extern void DC_InvalidateRange(void *p, unsigned int size);
extern void MI_DmaFill32(u32 dmaNo, void *src, u32 value, u32 size);
extern void func_02048ec4(MessageQueue *queue, void **messages, int capacity);
extern void DC_StoreRange(const void *start, u32 size);
extern int OS_SendMessage(MessageQueue *queue, void *message, int flags);
extern void func_02052d48(int tag, WmEvent *event, int error);
extern void PXI_SetFifoRecvCallback(int slot, void (*value)(int, WmEvent *, int));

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
    gWmSystemWork = (WmWork *)memory;
    gWmSystemWork->sharedWork = memory + 0xa00;
    gWmSystemWork->status = (WmStatus *)((u8 *)gWmSystemWork->sharedWork + 0x300);
    gWmSystemWork->unk00c = (u8 *)gWmSystemWork->status + 0x800;
    gWmSystemWork->eventBuffer = (WmEvent *)((u8 *)gWmSystemWork->unk00c + 0x100);
    WmClearFifoRecvFlag();
    gWmSystemWork->dma = dma;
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
