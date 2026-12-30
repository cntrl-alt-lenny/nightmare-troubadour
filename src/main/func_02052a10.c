typedef struct {
    char pad0[0x18];
    unsigned int source;
    char *dest;
    unsigned int remaining;
} CardService;

typedef struct CardRomReader {
    void (*read)(struct CardRomReader *request);
    unsigned int ctrl;
    unsigned int cachedAddress;
    char padc[0x14];
    char cache[0x200];
} CardRomReader;

extern CardService data_021b4fe0;
extern void MI_CpuCopyBytes(const void *src, void *dst, unsigned int size);

int func_02052a10(CardRomReader *request) {
    CardService *service = &data_021b4fe0;
    unsigned int address = service->source & ~0x1ff;

    if (address == request->cachedAddress) {
        unsigned int offset = service->source - address;
        unsigned int size = 0x200 - offset;

        if (size > service->remaining) {
            size = service->remaining;
        }
        MI_CpuCopyBytes(request->cache + offset, service->dest, size);
        service->source += size;
        service->dest += size;
        service->remaining -= size;
    }
    return service->remaining != 0;
}
