#include <nitro/shared_work.h>
#include "game/card_service.h"

typedef struct AdpcmState AdpcmState;
typedef void (*IrqCallback)(void);

extern void *func_02049694(void);
extern void func_01ff8000(const void *in, short *out, int count, int start, AdpcmState *state);
extern int OS_DisableIrq(void);
extern int OS_RestoreIrq(int state);
extern void DC_StoreRange(const void *start, u32 size);
extern void DC_InvalidateRange(void *p, unsigned int size);
extern void IC_InvalidateRange(void *ptr, int size);
extern void DC_WaitWriteBufferEmpty(void);
extern void OS_SetIrqFunction(unsigned int mask, IrqCallback callback);
extern unsigned int OS_ResetRequestIrqMask(unsigned int value);
extern unsigned int OS_EnableIrqMask(unsigned int mask);
extern void func_02052824(void);

int func_020526d0(CardRomReader *request) {
    CardService *service = &gCartridgeState;
    u32 len;
    int ok = 0;
    int aligned = 0;
    int dmaSafe = 0;
    int dmaValid = 0;
    char *addr = (char *)service->dest;

    if (((u32)addr & 3) == 0 && (u32)service->dma <= 3) {
        dmaValid = 1;
    }
    if (dmaValid) {
        len = service->remaining;
        char *dtcm = func_02049694();
        int overlaps = 1;
        int inItcm = 0;
        char *end = addr + len;

        if (end > (char *)func_01ff8000 && addr < MAIN_RAM_START) {
            inItcm = 1;
        }
        if (!inItcm && (dtcm >= end || dtcm + 0x4000 <= addr)) {
            overlaps = 0;
        }
        if (!overlaps) {
            dmaSafe = 1;
        }
    }
    if (dmaSafe && ((service->source | service->remaining) & 0x1ff) == 0) {
        aligned = 1;
    }
    if (aligned && service->remaining != 0) {
        ok = 1;
    }
    request->ctrl = (ROM_HEADER_CARD_CNT & ~0x7000000) | 0xa1000000;
    if (ok) {
        int saved = OS_DisableIrq();

        DC_StoreRange((void *)service->dest, service->remaining);
        DC_InvalidateRange((void *)service->dest, service->remaining);
        IC_InvalidateRange((void *)service->dest, service->remaining);
        OS_SetIrqFunction(0x80000, func_02052824);
        OS_ResetRequestIrqMask(0x80000);
        OS_EnableIrqMask(0x80000);
        DC_WaitWriteBufferEmpty();
        OS_RestoreIrq(saved);
        CARDi_SetCardDma();
    }
    return ok;
}
