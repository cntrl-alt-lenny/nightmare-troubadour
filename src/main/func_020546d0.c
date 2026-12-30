typedef unsigned short u16;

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
} WmDataSharing;

typedef struct {
    u16 unk0;
    u16 error;
    u16 state;
    u16 unk6;
    void *unk8;
    u16 *data;
    u16 length;
    u16 aid;
    unsigned char pad14[6];
    u16 sequence;
    WmDataSharing *arg;
} WmPortEvent;

typedef struct {
    unsigned char pad0[0x184];
    u16 aid;
} WmStatus;

typedef struct {
    void *unk0;
    WmStatus *status;
} WmWork;

extern void *WMi_GetSystemWork(void);
extern void DC_InvalidateRange(void *p, unsigned int size);
extern void MIi_CpuCopy16(const void *src, void *dst, int size);

void func_020546d0(WmPortEvent *event) {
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
            DC_InvalidateRange(&status->aid, sizeof(status->aid));
            aid = status->aid;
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
