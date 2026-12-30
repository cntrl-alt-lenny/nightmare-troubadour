typedef unsigned short u16;

typedef struct {
    u16 unk0;
    u16 unk2;
    void **unk4;
    int unk8;
    int unkc;
    int unk10;
} MessageQueue;

extern int OS_DisableIrq(void);
extern int OS_RestoreIrq(int state);
extern void func_02048614(u16 *queue);
extern void func_020485a0(u16 *queue);

int func_02048e1c(MessageQueue *queue, void *message, int flags) {
    int irq = OS_DisableIrq();

    if (queue->unk8 <= queue->unk10) {
        flags &= 1;
        do {
            if (flags == 0) {
                OS_RestoreIrq(irq);
                return 0;
            }
            func_02048614(&queue->unk0);
        } while (queue->unk8 <= queue->unk10);
    }
    queue->unk4[(queue->unkc + queue->unk10) % queue->unk8] = message;
    queue->unk10++;
    func_020485a0(&queue->unk2);
    OS_RestoreIrq(irq);
    return 1;
}
