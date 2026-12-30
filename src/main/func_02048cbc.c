typedef unsigned short u16;

typedef struct ThreadQueue {
    u16 unk0;
    u16 unk2;
} ThreadQueue;

typedef struct MessageQueue {
    ThreadQueue unk0;
    void **unk4;
    int unk8;
    int unkc;
    int unk10;
} MessageQueue;

extern int OS_DisableIrq(void);
extern int OS_RestoreIrq(int state);
extern void func_02048614(u16 *queue);
extern void func_020485a0(u16 *queue);

int func_02048cbc(MessageQueue *queue, void *message, int flags) {
    int irq = OS_DisableIrq();

    while (queue->unk8 <= queue->unk10) {
        if (!(flags & 1)) {
            OS_RestoreIrq(irq);
            return 0;
        }
        func_02048614(&queue->unk0.unk0);
    }
    queue->unkc = (queue->unkc + queue->unk8 - 1) % queue->unk8;
    queue->unk4[queue->unkc] = message;
    queue->unk10++;
    func_020485a0(&queue->unk0.unk2);
    OS_RestoreIrq(irq);
    return 1;
}
