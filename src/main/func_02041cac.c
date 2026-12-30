struct SndArcStrmPlayer;

typedef struct StreamCommand {
    void *prev;
    void *next;
    struct SndArcStrmPlayer *player;
} StreamCommand;

extern int OS_DisableIrq(void);
extern int OS_RestoreIrq(int state);
extern void *NNS_FndGetNextListObject(void *list, void *object);
extern void NNS_FndRemoveListObject(void *list, void *object);
extern void FreeCommandBuffer(struct StreamCommand *buffer);

void func_02041cac(void *list, struct SndArcStrmPlayer *target) {
    int irq;
    StreamCommand *node;
    StreamCommand *next;

    irq = OS_DisableIrq();

    node = NNS_FndGetNextListObject(list, 0);
    while (node != 0) {
        next = NNS_FndGetNextListObject(list, node);
        if (node->player == target) {
            NNS_FndRemoveListObject(list, node);
            FreeCommandBuffer(node);
        }
        node = next;
    }

    OS_RestoreIrq(irq);
}
