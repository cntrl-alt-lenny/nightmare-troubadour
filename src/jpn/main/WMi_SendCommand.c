#include "../game/thread_ops.h"
#include "../game/message_queues.h"
#include <nitro/os_sync.h>
#include <nitro/mi.h>
#include "../game/wireless_library.h"

extern void DC_InvalidateRange(void *p, unsigned int size);
extern void DC_StoreRange(const void *start, unsigned int size);
extern int PXI_SendWordByFifo(int tag, int data, int flag);

/* The command occupies the first halfword. Word arguments start at byte 4. */
int WMi_SendCommand(int command, unsigned short count, ...) {
    WmCommandBuffer *buffer;
    int *argument;
    int i;
    int result;

    if (!OS_ReceiveMessage(&data_021b3670, &buffer, 0)) {
        return 8;
    }
    DC_InvalidateRange(buffer, 2);
    if (!(buffer->command & 0x8000)) {
        OS_JamMessage(&data_021b3670, buffer, 1);
        return 8;
    }
    if (count == 0) {
        DC_StoreRange(gWmSystemWork->unk00c, 0x100);
        DC_InvalidateRange(buffer, 0x100);
        MI_DmaCopy32(gWmSystemWork->dma, gWmSystemWork->unk00c, buffer, 0x100);
    }
    buffer->command = (unsigned short)command;
    argument = (int *)((int)&count & ~3) + 1;
    for (i = 0; i < count; i++) {
        argument++;
        buffer->arguments[i] = argument[-1];
    }
    DC_StoreRange(buffer, 0x100);
    result = PXI_SendWordByFifo(0xa, (int)buffer, 0);
    OS_SendMessage(&data_021b3670, buffer, 1);
    return (result < 0) ? 8 : 2;
}
