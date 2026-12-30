#include "game/file_system.h"
#include <nitro/fs_inner.h>
#include <nitro/os_sync.h>

extern int OS_DisableIrq(void);
extern int OS_RestoreIrq(int state);
extern void func_0204e8c8(FsQueueLink *node, FsQueueLink *list);

static inline int is_sync(FsFile *file) {
    if (file->flags & 4) {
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
int FSi_SendCommand(FsFile *file, int command) {
    FSArchive *archive = file->archive;
    int bit = 1u << command;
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
    func_0204e8c8(&file->link, (FsQueueLink *)&archive->unk14);
    if (is_suspended(archive) == 0U && is_running(archive) == 0U) {
        archive->flags |= 0x10;
        OS_RestoreIrq(irq);
        if (archive->modeBits & 0x200) {
            ((FsArchiveProc *)archive->procHandler)(file, 9);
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
            OS_SleepThread(&file->queue.waiting);
        } while (!(file->flags & 0x40));
        OS_RestoreIrq(irq);
    }
    return FSi_ExecuteSyncCommand(file);
}
