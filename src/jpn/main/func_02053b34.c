#include "../game/wireless_library.h"
#include "game/wm_sharing.h"
typedef unsigned short u16;

extern int OS_DisableIrq(void);
extern int OS_RestoreIrq(int state);
extern void func_020538f8(WmDataSharing *sharing, int aid, void *src);
extern void func_0205376c(WmDataSharing *sharing, int leaveOut);

void func_02053b34(WmEvent *message) {
    WmPortEvent *event = &message->port;
    WmDataSharing *sharing = event->arg;

    if (sharing == 0) {
        return;
    }
    if (event->error == 0) {
        switch (event->state) {
        case 0x15:
            func_020538f8(sharing, event->aid, event->data);
            func_0205376c(sharing, 0);
            return;
        case 7:
            func_0205376c(sharing, 0);
            return;
        case 9: {
            u16 aid = event->aid;
            unsigned int mask = 1 << aid;
            int irq = OS_DisableIrq();
            u16 index = sharing->fillIndex;

            sharing->sets[index].aids &= ~mask;
            if (sharing->isDouble == 1) {
                index = (index + 1) & 3;
                sharing->sets[index].aids &= ~mask;
            }
            OS_RestoreIrq(irq);
            func_0205376c(sharing, 0);
            if (sharing->isDouble == 1) {
                func_0205376c(sharing, 0);
            }
            return;
        }
        }
    } else {
        sharing->status = 5;
    }
}
