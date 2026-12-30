typedef struct OSThread {
    char pad0[0x64];
    int unk64;
    struct OSThread *unk68;
    int unk6c;
} OSThread;

typedef struct ThreadInfo {
    char pad0[0xc];
    OSThread *unkc;
} ThreadInfo;

extern ThreadInfo data_021b2dd8;

void func_02048960(OSThread *thread) {
    OSThread *cur = data_021b2dd8.unkc;
    OSThread *prev = 0;

    while (cur != 0 && cur != thread) {
        prev = cur;
        cur = cur->unk68;
    }
    if (prev == 0) {
        data_021b2dd8.unkc = thread->unk68;
    } else {
        prev->unk68 = thread->unk68;
    }
}
