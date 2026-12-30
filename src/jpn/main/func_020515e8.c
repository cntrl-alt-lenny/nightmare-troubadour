#include "../game/card_service.h"

extern void MI_CpuCopyBytes(const void *src, void *dst, unsigned int size);
extern void DC_InvalidateRange(void *p, unsigned int size);
extern int func_02051ddc(CardService *service, int command, int count);
extern void func_020516a4(CardService *service);

void func_020515e8(CardService *service) {
    unsigned int size;

    do {
        unsigned char *buffer = service->buffer;
        size = service->remaining;
        if (size > sizeof(service->buffer)) {
            size = sizeof(service->buffer);
        }
        DC_InvalidateRange(buffer, sizeof(service->buffer));
        service->request->source = service->source;
        service->request->dest = (unsigned int)service->buffer;
        service->request->size = size;
        if (!func_02051ddc(service, 6, 1)) {
            break;
        }
        MI_CpuCopyBytes(service->buffer, (void *)service->dest, size);
        service->source += size;
        service->dest += size;
        service->remaining -= size;
    } while (service->remaining != 0);
    func_020516a4(service);
}
