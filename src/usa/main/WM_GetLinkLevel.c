#include "../game/wireless_library.h"

extern void *WMi_GetSystemWork(void);
extern int WMi_CheckInitialized(void);
extern void DC_InvalidateRange(void *p, unsigned int size);

int WM_GetLinkLevel(void) {
    WmWork *work = WMi_GetSystemWork();

    if (WMi_CheckInitialized() != 0) {
        return 0;
    }
    DC_InvalidateRange(&work->status->state, sizeof(work->status->state));
    switch (work->status->state) {
    case 9:
        DC_InvalidateRange(&work->status->childAids, sizeof(work->status->childAids));
        if (work->status->childAids == 0) {
            return 0;
        }
        /* fall through */
    case 10:
    case 11:
        DC_InvalidateRange(&work->status->linkLevel, sizeof(work->status->linkLevel));
        return work->status->linkLevel;
    }
    return 0;
}
