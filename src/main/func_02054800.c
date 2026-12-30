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
    u16 unk81e;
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
    void *arg;
} WmPortEvent;

extern int OS_DisableIrq(void);
extern int OS_RestoreIrq(int state);
extern void func_020545c4(WmDataSharing *sharing, int aid, void *src);
extern void func_02054438(WmDataSharing *sharing, int leaveOut);

void func_02054800(WmPortEvent *event) {
    WmDataSharing *sharing = event->arg;

    if (sharing == 0) {
        return;
    }
    if (event->error == 0) {
        switch (event->state) {
        case 0x15:
            func_020545c4(sharing, event->aid, event->data);
            func_02054438(sharing, 0);
            return;
        case 7:
            func_02054438(sharing, 0);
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
            func_02054438(sharing, 0);
            if (sharing->isDouble == 1) {
                func_02054438(sharing, 0);
            }
            return;
        }
        }
    } else {
        sharing->status = 5;
    }
}
