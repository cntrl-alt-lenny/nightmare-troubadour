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

extern void *WmGetSharedDataAddress(WmDataSharing *grid, int mask, unsigned char *data, int bits);
extern void MIi_CpuCopy16(const void *src, void *dst, int size);
extern void MIi_CpuClear16(unsigned short value, void *dst, int size);
extern int OS_DisableIrq(void);
extern int OS_RestoreIrq(int state);

void func_020545c4(WmDataSharing *sharing, int aid, void *src) {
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
        FillValue fill;

        fill.s = 0;
        MIi_CpuClear16(fill.u, dst, sharing->stride);
    }
    irq = OS_DisableIrq();
    sharing->sets[index].aids &= ~mask;
    sharing->sets[index].receivedAids |= mask;
    OS_RestoreIrq(irq);
}
