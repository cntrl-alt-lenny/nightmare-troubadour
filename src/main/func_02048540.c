typedef struct Thread {
    char pad0[0x64];
    int unk64;
    struct Thread *unk68;
} Thread;

typedef struct ThreadInfo {
    char pad0[0xc];
    Thread *unkc;
} ThreadInfo;

extern ThreadInfo data_021b2dd8;

Thread *func_02048540(void) {
    Thread *thread = data_021b2dd8.unkc;

    while (thread != 0 && thread->unk64 != 1) {
        thread = thread->unk68;
    }
    return thread;
}
