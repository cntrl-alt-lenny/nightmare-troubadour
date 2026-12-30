typedef struct WmEvent {
    unsigned short unk0;
    unsigned short unk2;
    unsigned short unk4;
    unsigned short unk6;
} WmEvent;

typedef void (*WmCallback)(WmEvent *event);

typedef struct WmSystemWork {
    char pad0[0x15c];
    int unk15C;
    char unk160[4];
} WmSystemWork;

extern void *WMi_GetSystemWork(void);
extern int WMi_CheckStateEx(int count, ...);
extern int func_02054a1c(void *arg0);

int func_02054da0(WmCallback callback) {
    WmEvent event;
    WmSystemWork *work = WMi_GetSystemWork();
    int result = WMi_CheckStateEx(2, 9, 0xa);

    if (result != 0) {
        return result;
    }
    if (work->unk15C == 0) {
        return 3;
    }
    result = func_02054a1c(work->unk160);
    work->unk15C = 0;
    event.unk0 = 0x16;
    event.unk2 = result;
    callback(&event);
    return 2;
}
