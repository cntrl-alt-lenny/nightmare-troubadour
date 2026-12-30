#include <nitro/mi.h>
#include "game/wm_sharing.h"

typedef unsigned short u16;

extern void *WmGetSharedDataAddress(WmDataSharing *grid, int mask, unsigned char *data, int bits);
extern int OS_DisableIrq(void);
extern int OS_RestoreIrq(int state);

void func_02053938(WmDataSharing *sharing, int aid, void *src) {
    u16 mask = 1 << aid;
    u16 index;
    void *dst;
    int irq;

    if (!(sharing->aids & mask)) {
        return;
    }
    index = sharing->fillIndex;
    if (!(mask & sharing->sets[index].aids)) {
        if (sharing->isDouble != 1) {
            return;
        }
        index = (index + 1) & 3;
        if (!(mask & sharing->sets[index].aids)) {
            return;
        }
    }
    dst = WmGetSharedDataAddress(sharing, sharing->aids, sharing->sets[index].data, aid);
    if (src != 0) {
        MIi_CpuCopy16(src, dst, sharing->stride);
    } else {

        MI_CpuClear16(dst, sharing->stride);
    }
    irq = OS_DisableIrq();
    sharing->sets[index].aids &= ~mask;
    sharing->sets[index].receivedAids |= mask;
    OS_RestoreIrq(irq);
}
