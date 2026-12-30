#include "game/file_system.h"

extern int OS_DisableIrq(void);
extern void OS_WakeupThread(OSThreadQueue *queue);
extern int OS_RestoreIrq(int state);
extern void FSi_ReleaseCommand(FsFile *file, int result);

static inline int is_async(FSArchive *archive) {
    return (archive->flags & FS_ARCHIVE_ASYNC_WAIT) ? 1 : 0;
}

void func_0204dc48(FSArchive *archive, int result) {
    if (is_async(archive) != 0U) {
        FsFile *file = archive->pendingList;
        FsFile *next;

        archive->flags &= ~FS_ARCHIVE_ASYNC_WAIT;
        FSi_ReleaseCommand(file, result);
        next = FSi_NextCommand(archive);
        if (next == 0) {
            return;
        }
        FSi_ExecuteAsyncCommand(next);
    } else {
        FsFile *file = archive->pendingList;
        int irq = OS_DisableIrq();

        file->result = result;
        archive->flags &= ~FS_ARCHIVE_SYNC_WAIT;
        OS_WakeupThread(&archive->syncQueue);
        OS_RestoreIrq(irq);
    }
}
