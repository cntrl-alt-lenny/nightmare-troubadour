typedef unsigned short u16;

typedef struct File {
    char pad0[0x14];
    int result;
} File;

typedef struct Archive {
    char pad0[0xc];
    u16 syncQueue;
    u16 waitQueue;
    unsigned int flags;
    char pad14[4];
    File *pendingList;
} Archive;

extern int OS_DisableIrq(void);
extern void OS_WakeupThread(u16 *queue);
extern int OS_RestoreIrq(int state);
extern void FSi_ReleaseCommand(File *file, int result);
extern File *FSi_NextCommand(Archive *archive);
extern void FSi_ExecuteAsyncCommand(File *self);

static inline int is_async(Archive *archive) {
    return (archive->flags & 0x100) ? 1 : 0;
}

void func_0204dc48(Archive *archive, int result) {
    if (is_async(archive) != 0U) {
        File *file = archive->pendingList;
        File *next;

        archive->flags &= ~0x100;
        FSi_ReleaseCommand(file, result);
        next = FSi_NextCommand(archive);
        if (next == 0) {
            return;
        }
        FSi_ExecuteAsyncCommand(next);
    } else {
        File *file = archive->pendingList;
        int irq = OS_DisableIrq();

        file->result = result;
        archive->flags &= ~0x200;
        OS_WakeupThread(&archive->syncQueue);
        OS_RestoreIrq(irq);
    }
}
