typedef unsigned short u16;

typedef union {
    short s;
    u16 u;
} FillValue;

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
    unsigned char pad0[0x86];
    u16 unk86;
} WmStatus;

typedef struct {
    void *unk0;
    WmStatus *status;
} WmWork;

typedef void (*WmCallback)(void *event);

extern void *WMi_GetSystemWork(void);
extern int OS_DisableIrq(void);
extern int OS_RestoreIrq(int state);
extern void DC_InvalidateRange(void *p, unsigned int size);
extern void MIi_CpuClear16(unsigned short value, void *dst, int size);
extern int WM_SetMPDataToPortEx(WmCallback callback, void *arg, void *data, int size, unsigned short aids, unsigned short port, unsigned short priority);
extern void func_02054914(void *event);

void func_02054438(WmDataSharing *sharing, int leaveOut) {
    WmWork *work = WMi_GetSystemWork();
    WmStatus *status = work->status;
    int irq = OS_DisableIrq();

    if (sharing->sets[sharing->fillIndex].aids == 0) {
        u16 cleared;
        u16 full;
        u16 ready;
        u16 next;
        int result;
        FillValue fill;

        DC_InvalidateRange(&status->unk86, sizeof(status->unk86));
        ready = status->unk86;
        full = sharing->fillIndex;
        next = (full + 1) & 3;
        if (sharing->isDouble == 1) {
            cleared = (next + 1) & 3;
        } else {
            cleared = next;
        }
        fill.s = 0;
        MIi_CpuClear16(fill.u, &sharing->sets[cleared], sizeof(WmSharedSet));
        sharing->sets[cleared].aids = sharing->aids & (ready | 1);
        sharing->fillIndex = next;
        sharing->sets[full].aids = sharing->aids;
        if (leaveOut == 1) {
            sharing->sets[full].aids &= ~1;
        }
        OS_RestoreIrq(irq);
        result = WM_SetMPDataToPortEx(func_02054914, sharing, &sharing->sets[full],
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
