#include "game/memory_clear.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef void (*WmCallback)(void *event);

typedef struct {
    u16 aids;
    u16 receivedAids;
    unsigned char data[0x1fc];
} WmSharedSet;

typedef struct {
    WmSharedSet sets[4];
    u16 sequences[4];
    u16 fillIndex;
    u16 sentIndex;
    u16 readIndex;
    u16 aids;
    u16 stride;
    u16 count;
    u16 setSize;
    u16 port;
    u16 isDouble;
    u16 readSequence;
    u16 status;
    u16 unk81e;
} WmDataSharing;

typedef struct {
    char pad0[0xc];
    int unkC;
    char pad10[0x76];
    u16 unk86;
    char pad88[0xfc];
    u16 unk184;
} WmStatus;

typedef struct {
    char pad0[4];
    WmStatus *unk4;
} WmSystemWork;

extern void *WMi_GetSystemWork(void);
extern int WMi_CheckStateEx(int count, ...);
extern void DC_InvalidateRange(void *p, unsigned int size);
extern u8 Math_CountSetBits(u32 bits);
extern int func_020539a0(int port, WmCallback callback, void *arg);
extern int WM_SetMPDataToPortEx(WmCallback callback, void *arg, void *data, int size,
    unsigned short aids, unsigned short port, unsigned short priority);
extern void func_02054800(void *event);
extern void func_02054914(void *event);
extern void func_020546d0(void *event);

int WM_StartDataSharing(WmDataSharing *sharing, u32 port, u32 aids, int stride, int isDouble) {
    int i;
    int result;
    int ownAid;
    u16 allAids;
    u16 count;
    u16 readyAids = 1;
    WmStatus *status = ((WmSystemWork *)WMi_GetSystemWork())->unk4;

    result = WMi_CheckStateEx(2, 9, 10);
    if (result != 0) {
        return result;
    }
    DC_InvalidateRange(&status->unkC, 4);
    if (status->unkC == 0) {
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
    DC_InvalidateRange(&status->unk184, 2);
    ownAid = status->unk184;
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
        func_020539a0(port, func_02054800, sharing);
        for (i = 0; i < (sharing->isDouble == 1 ? 2 : 1); i++) {
            u16 receivers;

            sharing->fillIndex = (sharing->fillIndex + 1) & 3;
            receivers = sharing->aids & readyAids;
            result = WM_SetMPDataToPortEx(func_02054914, sharing, &sharing->sets[i],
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
        func_020539a0(port, func_020546d0, sharing);
    }
    return 0;
}
