typedef unsigned short u16;

typedef struct File File;

typedef struct Node {
    struct Node *prev;
    struct Node *next;
} Node;

typedef struct Archive {
    char pad0[0xc];
    u16 syncQueue;
    u16 waitQueue;
    unsigned int flags;
    Node list;
    char pad1c[0x2c];
    int (*proc)(File *file, int command);
    unsigned int procMask;
} Archive;

struct File {
    Node link;
    Archive *archive;
    unsigned int flags;
    int command;
    int result;
    u16 queue;
};

extern int OS_DisableIrq(void);
extern int OS_RestoreIrq(int state);
extern void OS_SleepThread(u16 *queue);
extern void FSi_ReleaseCommand(File *file, int result);
extern void func_0204e8c8(Node *node, Node *list);
extern void FSi_ExecuteAsyncCommand(File *file);
extern int FSi_ExecuteSyncCommand(File *file);

static inline int is_sync(File *file) {
    if (file->flags & 4) {
        return 1;
    } else {
        return 0;
    }
}

static inline int is_suspended(const Archive *archive) {
    if (archive->flags & 8) {
        return 1;
    } else {
        return 0;
    }
}

static inline int is_running(Archive *archive) {
    if (archive->flags & 0x10) {
        return 1;
    } else {
        return 0;
    }
}
int FSi_SendCommand(File *file, int command) {
    Archive *archive = file->archive;
    int bit = 1 << command;
    int irq;

    file->command = command;
    file->result = 2;
    file->flags |= 1;
    irq = OS_DisableIrq();
    if (archive->flags & 0x80) {
        FSi_ReleaseCommand(file, 3);
        OS_RestoreIrq(irq);
        return 0;
    }
    if (bit & 0x1fc) {
        file->flags |= 4;
    }
    func_0204e8c8(&file->link, &archive->list);
    if (is_suspended(archive) == 0U && is_running(archive) == 0U) {
        archive->flags |= 0x10;
        OS_RestoreIrq(irq);
        if (archive->procMask & 0x200) {
            archive->proc(file, 9);
        }
        irq = OS_DisableIrq();
        file->flags |= 0x40;
        if (is_sync(file) == 0U) {
            OS_RestoreIrq(irq);
            FSi_ExecuteAsyncCommand(file);
            return 1;
        }
        OS_RestoreIrq(irq);
    } else {
        if (is_sync(file) == 0U) {
            OS_RestoreIrq(irq);
            return 1;
        }
        do {
            OS_SleepThread(&file->queue);
        } while (!(file->flags & 0x40));
        OS_RestoreIrq(irq);
    }
    return FSi_ExecuteSyncCommand(file);
}
