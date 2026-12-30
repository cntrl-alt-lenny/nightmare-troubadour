typedef void (*WmCallback)(void *);

typedef struct {
    unsigned char pad000[0x800];
    unsigned short unk800[4];
    unsigned char pad808[2];
    unsigned short unk80a;
    unsigned char pad80c[2];
    unsigned short aids;
    unsigned char pad810[6];
    unsigned short port;
    unsigned char pad818[4];
    unsigned short state;
} WmDataSharing;

typedef struct {
    unsigned char pad000[0x184];
    unsigned short unk184;
} WmStatus;

typedef struct {
    unsigned char pad00[4];
    WmStatus *status;
    unsigned char pad08[0xb8];
    WmCallback portCallbacks[16];
    WmDataSharing *portArgs[16];
} WmWork;

typedef struct {
    unsigned short unk00;
    unsigned short unk02;
    unsigned char pad04[6];
    unsigned short port;
    unsigned char pad0c[0xe];
    unsigned short unk1a;
    unsigned char pad1c[4];
    WmDataSharing *arg;
} WmSentEvent;

extern void *WMi_GetSystemWork(void);
extern void DC_InvalidateRange(void *p, unsigned int size);
extern void func_02054800(void *arg);
extern void func_020546d0(void *arg);

void func_02054914(WmSentEvent *event) {
    WmWork *work = WMi_GetSystemWork();
    WmStatus *status = work->status;
    WmCallback callback = work->portCallbacks[event->port];
    WmDataSharing *sharing = work->portArgs[event->port];
    int aid;

    if (callback != func_02054800 && callback != func_020546d0) {
        return;
    }
    if (sharing == 0) {
        return;
    }
    if (sharing != event->arg) {
        return;
    }
    DC_InvalidateRange(&status->unk184, 2);
    aid = status->unk184;
    if (event->unk02 == 0) {
        if (aid != 0) {
            return;
        }
        sharing->unk800[sharing->unk80a] = event->unk1a >> 1;
        sharing->unk80a = (sharing->unk80a + 1) & 3;
    } else if (event->unk02 == 10) {
        if (aid != 0) {
            sharing->unk80a = (sharing->unk80a + 3) & 3;
        }
        sharing->state = 4;
    } else {
        sharing->state = 5;
    }
}
