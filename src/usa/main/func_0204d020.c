#include <nitro/os_sync.h>
#include <nitro/fs_inner.h>
#include "../game/file_system.h"

extern FsFile *func_0204d308(FSArchive *archive);
extern void func_0204d26c(FsFile *self);

extern void func_0204caa4(struct FsFile *file, int result);

extern int OS_DisableIrq(void);
extern int OS_RestoreIrq(int state);

static inline int is_async(FSArchive *archive) {
    return (archive->flags & FS_ARCHIVE_ASYNC_WAIT) ? 1 : 0;
}

void func_0204d020(FSArchive *archive, int result) {
    if (is_async(archive) != 0U) {
        FsFile *file = archive->pendingList;
        FsFile *next;

        archive->flags &= ~FS_ARCHIVE_ASYNC_WAIT;
        func_0204caa4(file, result);
        next = func_0204d308(archive);
        if (next == 0) {
            return;
        }
        func_0204d26c(next);
    } else {
        FsFile *file = archive->pendingList;
        int irq = OS_DisableIrq();

        file->result = result;
        archive->flags &= ~FS_ARCHIVE_SYNC_WAIT;
        OS_WakeupThread(&archive->syncQueue.waiting);
        OS_RestoreIrq(irq);
    }
}
