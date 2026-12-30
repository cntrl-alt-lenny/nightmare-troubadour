#include "game/wireless_library.h"

typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 unk0;
    u16 unk2;
    void **unk4;
    int unk8;
    int unkc;
    int unk10;
} MessageQueue;

extern MessageQueue data_021b5810;
extern int OS_ReceiveMessage(MessageQueue *queue, void *message, int flags);
extern void DC_InvalidateRange(void *p, unsigned int size);
extern int OS_JamMessage(MessageQueue *queue, void *message, int flags);
extern void DC_StoreRange(const void *start, u32 size);
extern void MI_DmaCopy32(u32 dmaNo, const void *src, void *dest, u32 size);
extern int PXI_SendWordByFifo(int tag, int data, int flag);
extern int OS_SendMessage(MessageQueue *queue, void *message, int flags);

/* The command occupies the first halfword. Word arguments start at byte 4. */
int WMi_SendCommand(int command, u16 count, ...) {
    WmCommandBuffer *buffer;
    int *argument;
    int i;
    int result;

    if (!OS_ReceiveMessage(&data_021b5810, &buffer, 0)) {
        return 8;
    }
    DC_InvalidateRange(buffer, 2);
    if (!(buffer->command & 0x8000)) {
        OS_JamMessage(&data_021b5810, buffer, 1);
        return 8;
    }
    if (count == 0) {
        DC_StoreRange(gWmSystemWork->unk00c, 0x100);
        DC_InvalidateRange(buffer, 0x100);
        MI_DmaCopy32(gWmSystemWork->dma, gWmSystemWork->unk00c, buffer, 0x100);
    }
    buffer->command = (u16)command;
    argument = (int *)((int)&count & ~3) + 1;
    for (i = 0; i < count; i++) {
        argument++;
        buffer->arguments[i] = argument[-1];
    }
    DC_StoreRange(buffer, 0x100);
    result = PXI_SendWordByFifo(0xa, (int)buffer, 0);
    OS_SendMessage(&data_021b5810, buffer, 1);
    return (result < 0) ? 8 : 2;
}
