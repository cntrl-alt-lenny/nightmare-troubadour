#include "../game/wireless_library.h"
#include "game/wm_sharing.h"
#include <nitro/mi.h>
typedef unsigned short u16;

extern void *WMi_GetSystemWork(void);
extern int OS_DisableIrq(void);
extern int OS_RestoreIrq(int state);
extern void DC_InvalidateRange(void *p, unsigned int size);
extern void func_02053c48(WmEvent *event);

void func_0205376c(WmDataSharing *sharing, int leaveOut) {
    WmWork *work = WMi_GetSystemWork();
    WmStatus *status = work->status;
    int irq = OS_DisableIrq();

    if (sharing->sets[sharing->fillIndex].aids == 0) {
        u16 cleared;
        u16 full;
        u16 ready;
        u16 next;
        int result;

        DC_InvalidateRange(&status->unk86, sizeof(status->unk86));
        ready = status->unk86;
        full = sharing->fillIndex;
        next = (full + 1) & 3;
        if (sharing->isDouble == 1) {
            cleared = (next + 1) & 3;
        } else {
            cleared = next;
        }
        MI_CpuClear16(&sharing->sets[cleared], sizeof(WmSharedSet));
        sharing->sets[cleared].aids = sharing->aids & (ready | 1);
        sharing->fillIndex = next;
        sharing->sets[full].aids = sharing->aids;
        if (leaveOut == 1) {
            sharing->sets[full].aids &= ~1;
        }
        OS_RestoreIrq(irq);
        result = WM_SetMPDataToPortEx(func_02053c48, sharing, &sharing->sets[full],
            sharing->setSize, sharing->aids & ready, sharing->port, 1);
        if (result == 7) {
            sharing->sequences[full] = 0xffff;
            sharing->sentIndex = (sharing->sentIndex + 1) & 3;
        } else if (result == 0) {
            return;
        } else if (result != 2) {
            sharing->status = 5;
        }
    } else {
        OS_RestoreIrq(irq);
    }
}
