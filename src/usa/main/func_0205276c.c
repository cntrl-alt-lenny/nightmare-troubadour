#include "../game/pxi_callbacks.h"
#include "../game/message_queues.h"
#include <nitro/os_sync.h>
#include "../game/wireless_library.h"

extern void *data_021b3784[10];
extern WmCommandBuffer data_021b3800[10];
extern void PXI_Init(void);
extern int PXI_IsCallbackReady(int tag, int processor);
extern void DC_InvalidateRange(void *p, unsigned int size);
extern void MI_DmaFill32(unsigned int dmaNo, void *src, unsigned int value, unsigned int size);
extern void DC_StoreRange(const void *start, unsigned int size);
/* Tag 10 is the address-bearing FIFO channel. See func_020520bc. */
extern void func_020520bc(int tag, void *payload, int error);

int func_0205276c(unsigned char *memory, unsigned int dma, unsigned int size) {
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
    if ((unsigned int)memory & 0x1f) {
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
    gWmSystemWork->status = (WmStatus *)((unsigned char *)gWmSystemWork->sharedWork + 0x300);
    gWmSystemWork->unk00c = (unsigned char *)gWmSystemWork->status + 0x800;
    gWmSystemWork->eventBuffer = (WmEvent *)((unsigned char *)gWmSystemWork->unk00c + 0x100);
    WmClearFifoRecvFlag();
    gWmSystemWork->dma = dma;
    gWmSystemWork->unk15c = 0;
    for (i = 0; i < 16; i++) {
        func_02052d14((unsigned short)i, 0, 0);
    }
    func_0204825c(&data_021b3770, data_021b3784, 10);
    for (command = data_021b3800, j = 0; j < 10; j++) {
        command->command = 0x8000;
        DC_StoreRange(command, 2);
        OS_SendMessage(&data_021b3770, command, 1);
        command++;
    }
    PXI_SetFifoRecvCallback(0xa, func_020520bc);
    return 0;
}
