#include "../game/wireless_library.h"
#include "game/wm_sharing.h"
#include <nitro/mi.h>

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern void *WMi_GetSystemWork(void);
extern int WMi_CheckStateEx(int count, ...);
extern void DC_InvalidateRange(void *p, unsigned int size);
extern u8 Math_CountSetBits(u32 bits);
extern void func_02053b74(WmEvent *event);
extern void func_02053c88(WmEvent *event);
extern void func_02053a44(WmEvent *event);

int WM_StartDataSharing(WmDataSharing *sharing, u32 port, u32 aids, int stride, int isDouble) {
    int i;
    int result;
    int ownAid;
    u16 allAids;
    u16 count;
    u16 readyAids = 1;
    WmStatus *status = ((WmWork *)WMi_GetSystemWork())->status;

    result = WMi_CheckStateEx(2, 9, 10);
    if (result != 0) {
        return result;
    }
    DC_InvalidateRange(&status->mpStarted, 4);
    if (status->mpStarted == 0) {
        return 3;
    }
    if (sharing == 0) {
        return 6;
    }
    if (port >= 16) {
        return 6;
    }
    if (aids == 0) {
        return 6;
    }
    DC_InvalidateRange(&status->ownAid, 2);
    ownAid = status->ownAid;
    if (ownAid == 0) {
        DC_InvalidateRange(&status->unk86, 2);
        readyAids = status->unk86;
    }
    MI_CpuClearFast(sharing, sizeof(WmDataSharing));
    sharing->fillIndex = 0;
    sharing->sentIndex = 0;
    sharing->readIndex = 0;
    sharing->stride = stride;
    sharing->port = port;
    sharing->aids = 0;
    sharing->isDouble = isDouble != 0 ? 1 : 0;
    allAids = aids | (1 << ownAid);
    sharing->aids = allAids;
    count = Math_CountSetBits(allAids);
    sharing->count = count;
    sharing->setSize = stride * count;
    if (sharing->setSize > sizeof(sharing->sets[0].data)) {
        sharing->aids = 0;
        return 6;
    }
    sharing->setSize += 4;
    sharing->status = 1;
    if (ownAid == 0) {
        for (i = 0; i < 4; i++) {
            sharing->sets[i].aids = sharing->aids & (readyAids | 1);
        }
        func_02052d14(port, func_02053b74, sharing);
        for (i = 0; i < (sharing->isDouble == 1 ? 2 : 1); i++) {
            u16 receivers;

            sharing->fillIndex = (sharing->fillIndex + 1) & 3;
            receivers = sharing->aids & readyAids;
            result = WM_SetMPDataToPortEx(func_02053c88, sharing, &sharing->sets[i],
                sharing->setSize, receivers, sharing->port, 1);
            if (result == 7) {
                sharing->sequences[i] = 0xffff;
                sharing->sentIndex = (sharing->sentIndex + 1) & 3;
            } else if (result != 0 && result != 2) {
                sharing->status = 5;
                return 1;
            }
        }
    } else {
        sharing->sentIndex = 3;
        func_02052d14(port, func_02053a44, sharing);
    }
    return 0;
}
