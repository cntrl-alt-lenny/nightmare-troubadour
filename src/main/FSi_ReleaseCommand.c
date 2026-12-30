typedef struct Link {
    struct Link *prev;
    struct Link *next;
} Link;

typedef struct ThreadQueue {
    void *head;
} ThreadQueue;

typedef struct File {
    Link link;
    void *archive;
    unsigned int flags;
    int unk10;
    int result;
    ThreadQueue queue;
} File;

extern int OS_DisableIrq(void);
extern void func_0204e910(Link *link);
extern void OS_WakeupThread(ThreadQueue *queue);
extern int OS_RestoreIrq(int state);

void FSi_ReleaseCommand(File *file, int result) {
    int irq = OS_DisableIrq();

    func_0204e910(&file->link);
    file->flags &= ~0x4f;
    file->result = result;
    OS_WakeupThread(&file->queue);
    OS_RestoreIrq(irq);
}
