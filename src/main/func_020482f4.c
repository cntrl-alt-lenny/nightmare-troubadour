typedef void (*SwitchCallback)(void *from, void *to);

typedef struct ThreadInfo {
    char pad0[0x10];
    SwitchCallback unk10;
} ThreadInfo;

extern ThreadInfo data_021b2dd8;
extern int OS_DisableIrq(void);
extern int OS_RestoreIrq(int state);

SwitchCallback func_020482f4(SwitchCallback callback) {
    int saved = OS_DisableIrq();
    SwitchCallback previous = data_021b2dd8.unk10;
    data_021b2dd8.unk10 = callback;
    OS_RestoreIrq(saved);
    return previous;
}
