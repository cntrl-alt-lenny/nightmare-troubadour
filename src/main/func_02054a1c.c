typedef void (*WmCallback)(void *);

typedef struct {
    unsigned char pad000[0x80e];
    unsigned short aids;
    unsigned char pad810[6];
    unsigned short port;
    unsigned char pad818[4];
    unsigned short state;
} WmDataSharing;

typedef struct {
    unsigned char pad00[0xc0];
    WmCallback portCallbacks[16];
} WmWork;

extern void *WMi_GetSystemWork(void);
extern int WMi_CheckStateEx(int count, ...);
extern int func_020539a0(int port, WmCallback callback, int arg);
extern void func_02054800(void *arg);
extern void func_020546d0(void *arg);

int func_02054a1c(WmDataSharing *sharing) {
    WmWork *work = WMi_GetSystemWork();
    int result;

    result = WMi_CheckStateEx(2, 9, 10);
    if (result != 0) {
        return result;
    }
    if (sharing == 0) {
        return 6;
    }
    if (sharing->aids == 0 || (work->portCallbacks[sharing->port] != func_02054800
            && work->portCallbacks[sharing->port] != func_020546d0)) {
        return 3;
    }
    func_020539a0(sharing->port, 0, 0);
    sharing->aids = 0;
    sharing->state = 0;
    return 0;
}
