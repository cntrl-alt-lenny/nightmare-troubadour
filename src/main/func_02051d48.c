typedef struct {
    char pad0[0x34];
    unsigned int flags;
    char pad38[0x98];
    void *requestThread;
} CardService;

extern CardService data_021b4fe0;
extern void OS_WakeupThreadDirect(void *thread);

void func_02051d48(int tag, int data, int flag) {
    if (tag != 11) {
        return;
    }
    if (flag == 0) {
        return;
    }
    /* the casts are needed: without them the load of requestThread moves before the store */
    ((CardService *)(char *)&data_021b4fe0)->flags &= ~0x20;
    OS_WakeupThreadDirect(data_021b4fe0.requestThread);
}
