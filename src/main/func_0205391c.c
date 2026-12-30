typedef struct {
    unsigned char pad000[0xc];
    int mpStarted;
    unsigned char pad010[0x17e];
    unsigned short mpSendSize;
} WmStatus;

typedef struct {
    void *unk0;
    WmStatus *status;
} WmWork;

extern void *WMi_GetSystemWork(void);
extern int WMi_CheckStateEx(int count, ...);
extern void DC_InvalidateRange(void *p, unsigned int size);

int func_0205391c(void) {
    WmWork *work = WMi_GetSystemWork();

    if (WMi_CheckStateEx(2, 7, 8) != 0) {
        return 0;
    }
    DC_InvalidateRange(&work->status->mpStarted, sizeof(work->status->mpStarted));
    if (work->status->mpStarted == 1) {
        return 0;
    }
    DC_InvalidateRange(&work->status->mpSendSize, 4);
    return (work->status->mpSendSize + 0x1f) & ~0x1f;
}
