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
    unsigned int cache[0x80];
} CardRomReader;

extern CardService data_021b4fe0;
extern void CARDi_SetRomOp(unsigned int cmd, unsigned int arg);
extern int func_02052a10(CardRomReader *request);

void func_020525d0(CardRomReader *request) {
    CardService *const service = &data_021b4fe0;
    unsigned int *dest;
    unsigned int *buffer = request->cache;

    for (;;) {
        unsigned int address = service->source & ~0x1ff;
        unsigned int i;
        unsigned int status;

        if (address != service->source || ((unsigned int)(dest = (unsigned int *)service->dest) & 3) != 0
            || service->remaining < 0x200) {
            dest = buffer;
            request->cachedAddress = address;
        }
        CARDi_SetRomOp((address >> 8) | 0xb7000000, address << 24);
        i = 0;
        *(volatile unsigned int *)0x040001a4 = request->ctrl;
        do {
            status = *(volatile unsigned int *)0x040001a4;
            if (status & 0x800000) {
                unsigned int word = *(volatile unsigned int *)0x04100010;

                if (i < 0x200) {
                    dest[i] = word;
                    i++;
                }
            }
        } while (status & 0x80000000);
        if (dest == (unsigned int *)service->dest) {
            data_021b4fe0.source += 0x200;
            data_021b4fe0.dest += 0x200;
            data_021b4fe0.remaining -= 0x200;
            if (data_021b4fe0.remaining == 0) {
                return;
            }
        } else if (!func_02052a10(request)) {
            return;
        }
    }
}
