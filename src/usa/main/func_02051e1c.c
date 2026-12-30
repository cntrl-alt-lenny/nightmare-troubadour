#include <nitro/os_sync.h>
#include "../game/card_service.h"
extern int PXI_IsCallbackReady(int tag, int processor);
extern void OS_SpinWait(u32 cycles);
extern void func_02048508(const void *start, u32 size);
extern void DC_WaitWriteBufferEmpty(void);
extern int PXI_SendWordByFifo(int tag, int data, int flag);
extern int OS_DisableIrq(void);
extern int OS_RestoreIrq(int state);

int func_02051e1c(CardService *service, int command, int count) {
    int saved;
    int result;

    const CardService *const state = service;
    if (!(state->flags & 2)) {
        service->flags |= 2;
        while (!PXI_IsCallbackReady(11, 1)) {
            OS_SpinWait(100);
        }
        func_02051e1c(service, 0, 1);
    }
    func_02048508(service->request, 0x40 /* only the command prefix */);
    DC_WaitWriteBufferEmpty();
    do {
        service->unk04 = command;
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
