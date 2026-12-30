#include "../game/card_service.h"

extern void MI_CpuCopyBytes(const void *src, void *dst, unsigned int size);
extern void func_02048508(const void *start, unsigned int size);
extern void DC_WaitWriteBufferEmpty(void);
extern int func_02051e1c(CardService *service, int command, int count);
extern void func_020516e4(CardService *service);

void func_0205156c(CardService *service) {
    unsigned int size;

    do {
        unsigned char *buffer = service->buffer;
        size = service->remaining;
        if (size > sizeof(service->buffer)) {
            size = sizeof(service->buffer);
        }
        MI_CpuCopyBytes((const void *)service->source, buffer, size);
        func_02048508(service->buffer, size);
        DC_WaitWriteBufferEmpty();
        service->request->source = (unsigned int)service->buffer;
        service->request->dest = service->dest;
        service->request->size = size;
        if (!func_02051e1c(service, 8, 10)) {
            break;
        }
        service->source += size;
        service->dest += size;
        service->remaining -= size;
    } while (service->remaining != 0);
    func_020516e4(service);
}
