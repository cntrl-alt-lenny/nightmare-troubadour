typedef struct {
    unsigned char pad000[0xc];
    int mpStarted;
    unsigned char pad010[0xe4];
    unsigned short maxChildren;
    unsigned char pad0f6[0x8e];
    unsigned short isChild;
    unsigned char pad186[0xa];
    unsigned short mpReceiveSize;
} WmStatus;

typedef struct {
    void *unk0;
    WmStatus *status;
} WmWork;

extern void *WMi_GetSystemWork(void);
extern int WMi_CheckStateEx(int count, ...);
extern void DC_InvalidateRange(void *p, unsigned int size);

int func_02052ba4(void) {
    WmWork *work = WMi_GetSystemWork();
    int isParent;
    int packetSize;

    if (WMi_CheckStateEx(2, 7, 8) != 0) {
        return 0;
    }
    DC_InvalidateRange(&work->status->mpStarted, sizeof(work->status->mpStarted));
    if (work->status->mpStarted == 1) {
        return 0;
    }
    DC_InvalidateRange(&work->status->isChild, sizeof(work->status->isChild));
    isParent = (work->status->isChild == 0);
    DC_InvalidateRange(&work->status->mpReceiveSize, sizeof(work->status->mpReceiveSize));
    packetSize = work->status->mpReceiveSize;
    if (isParent != 1) {
        return ((packetSize + 0x51) & ~0x1f) << 1;
    }
    DC_InvalidateRange(&work->status->maxChildren, sizeof(work->status->maxChildren));
    return (((packetSize + 12) * work->status->maxChildren + 0x29) & ~0x1f) << 1;
}
