typedef unsigned short u16;

typedef struct Archive Archive;
struct Archive {
    char pad0[0xc];
    u16 syncQueue;
    u16 waitQueue;
    unsigned int flags;
    char pad14[0x30];
    int (*read)(Archive *archive, void *dest, char *pos, int size);
};

typedef struct TableCursor {
    Archive *archive;
    char *pos;
} TableCursor;

extern int OS_DisableIrq(void);
extern void OS_SleepThread(u16 *queue);
extern int OS_RestoreIrq(int state);

static inline int is_waiting(Archive *archive) {
    if (archive->flags & 0x200) {
        return 1;
    } else {
        return 0;
    }
}

void func_0204d48c(TableCursor *cursor, void *dest, int size) {
    Archive *archive = cursor->archive;

    archive->flags |= 0x200;
    switch (archive->read(archive, dest, cursor->pos, size)) {
    case 0:
    case 1:
        archive->flags &= ~0x200;
        break;
    case 6: {
        int irq = OS_DisableIrq();

        while (is_waiting(archive) != 0U) {
            OS_SleepThread(&archive->syncQueue);
        }
        OS_RestoreIrq(irq);
        break;
    }
    }
    cursor->pos += size;
}
