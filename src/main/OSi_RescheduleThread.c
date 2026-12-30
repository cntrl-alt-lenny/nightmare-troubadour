typedef unsigned short u16;

typedef struct Thread {
    char pad0[0x64];
    int unk64;
    struct Thread *unk68;
} Thread;

typedef struct ThreadInfo {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    Thread *unk8;
    Thread *unkc;
    void (*unk10)(Thread *old, Thread *next);
} ThreadInfo;

extern int data_021b2dc8;
extern Thread **data_021b2dcc;
extern void (*data_021b2dd4)(Thread *old, Thread *next);
extern ThreadInfo gOsThreadInfo;
extern int func_02049f4c(void);
extern Thread *OS_SelectThread(void);
extern int func_02048aa4(Thread *thread);
extern void func_02048af0(Thread *thread);

void OSi_RescheduleThread(void) {
    ThreadInfo *info = &gOsThreadInfo;
    Thread *old;
    Thread *next;

    if (data_021b2dc8 != 0) {
        return;
    }
    if (info->unk4 != 0 || func_02049f4c() == 0x12) {
        info->unk0 = 1;
        return;
    }
    old = *data_021b2dcc;
    next = OS_SelectThread();
    if (old == next) {
        return;
    }
    if (next == 0) {
        return;
    }
    if (func_02048aa4(old) != 0) {
        return;
    }
    if (data_021b2dd4 != 0) {
        data_021b2dd4(old, next);
    }
    if (info->unk10 != 0) {
        info->unk10(old, next);
    }
    gOsThreadInfo.unk8 = next;
    func_02048af0(next);
}
