#include "../game/wireless_library.h"
#include "game/wm_sharing.h"
#include <nitro/mi.h>
typedef unsigned short u16;

extern void *WMi_GetSystemWork(void);
extern void DC_InvalidateRange(void *p, unsigned int size);

void func_02053a04(WmEvent *message) {
    WmPortEvent *event = &message->port;
    WmWork *work = WMi_GetSystemWork();
    WmStatus *status = work->status;
    WmDataSharing *sharing = event->arg;

    if (!sharing) {
        return;
    }
    if (event->error == 0) {
        switch (event->state) {
        case 7:
            return;
        case 9:
            return;
        case 0x15: {
            unsigned int size;
            unsigned int aids;
            u16 *data;
            int aid;

            data = event->data;
            aids = *data;
            size = event->length;
            DC_InvalidateRange(&status->ownAid, sizeof(status->ownAid));
            aid = status->ownAid;
            if (size != sharing->setSize && size > sizeof(WmSharedSet)) {
                size = sizeof(WmSharedSet);
            }
            if (size < 4) {
                return;
            }
            if (!(aids & (1 << aid))) {
                return;
            }
            MIi_CpuCopy16(data, &sharing->sets[sharing->fillIndex], size);
            sharing->sequences[sharing->fillIndex] = event->sequence >> 1;
            sharing->fillIndex = (sharing->fillIndex + 1) & 3;
            return;
        }
        }
    } else {
        sharing->status = 5;
    }
}
