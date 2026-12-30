typedef unsigned short u16;
typedef unsigned int u32;

typedef struct FSArchive FSArchive;
typedef struct FsFile FsFile;

struct FsFile {
    void *unk0;
    FsFile *next;
    FSArchive *archive;
    u32 flags;
    int command;
    int result;
    u16 queue[2];
    char pad1C[0x24];
};

typedef int (*FsArchiveProc)(FsFile *file, int command);

struct FSArchive {
    char pad0[0xe];
    u16 waitQueue;
    u32 flags;
    char pad14[4];
    FsFile *pendingList;
    char pad1C[0x2c];
    FsArchiveProc procHandler;
    u32 modeBits;
};

extern int OS_DisableIrq(void);
extern int OS_RestoreIrq(int state);
extern void FSi_ReleaseCommand(FsFile *file, int result);
extern void OS_WakeupThread(u16 *queue);
extern void FS_InitFile(void *file);

static inline int is_cancelled(FsFile *file) {
    if (file->flags & 2) {
        return 1;
    } else {
        return 0;
    }
}

static inline int is_sync(FsFile *file) {
    if (file->flags & 4) {
        return 1;
    } else {
        return 0;
    }
}

static inline int is_cancelling(FSArchive *archive) {
    if (archive->flags & 0x20) {
        return 1;
    } else {
        return 0;
    }
}

static inline int is_suspending(FSArchive *archive) {
    const u32 *flags = &archive->flags;

    if (*flags & 0x40) {
        return 1;
    } else {
        return 0;
    }
}

static inline int is_suspended(const FSArchive *archive) {
    if (archive->flags & 8) {
        return 1;
    } else {
        return 0;
    }
}

static inline int is_running(FSArchive *archive) {
    if (archive->flags & 0x10) {
        return 1;
    } else {
        return 0;
    }
}

FsFile *FSi_NextCommand(FSArchive *archive) {
    int irq;
    FsFile *file;
    FsFile *next;
    int started;

    irq = OS_DisableIrq();
    if (is_cancelling(archive) != 0U) {
        archive->flags &= ~0x20;
        file = archive->pendingList;
        while (file) {
            next = file->next;
            if (is_cancelled(file) != 0U) {
                if (archive->pendingList == file) {
                    archive->pendingList = next;
                }
                FSi_ReleaseCommand(file, 3);
                if (!next) {
                    next = archive->pendingList;
                }
            }
            file = next;
        }
    }
    if (is_suspending(archive) == 0U && is_suspended(archive) == 0U) {
        file = archive->pendingList;
        if (file) {
            started = is_running(archive) == 0U;
            if (started) {
                archive->flags |= 0x10;
            }
            OS_RestoreIrq(irq);
            if (started && (archive->modeBits & 0x200)) {
                archive->procHandler(file, 9);
            }
            irq = OS_DisableIrq();
            file->flags |= 0x40;
            if (is_sync(file) != 0U) {
                OS_WakeupThread(file->queue);
                OS_RestoreIrq(irq);
                return 0;
            }
            OS_RestoreIrq(irq);
            return file;
        }
    }
    if (is_running(archive) != 0U) {
        archive->flags &= ~0x10;
        if (archive->modeBits & 0x400) {
            FsFile event;

            FS_InitFile(&event);
            event.archive = archive;
            archive->procHandler(&event, 10);
        }
    }
    if (is_suspending(archive) != 0U) {
        archive->flags &= ~0x40;
        archive->flags |= 8;
        OS_WakeupThread(&archive->waitQueue);
    }
    OS_RestoreIrq(irq);
    return 0;
}
