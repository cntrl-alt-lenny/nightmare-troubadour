#include <nitro/os_irq.h>
#include "../game/file_system.h"

extern FsFile *func_0204d2c8(FSArchive *archive);
extern void func_0204d22c(FsFile *self);

int FS_ResumeArchive(FSArchive *archive) {
    FsFile *file = 0;
    int irq = OS_DisableIrq();
    int locked = (archive->flags & FS_ARCHIVE_SUSPENDED) ? 1 : 0;
    int unlocked = (locked == 0) ? 1 : 0;
    if (!unlocked) {
        archive->flags &= ~FS_ARCHIVE_SUSPENDED;
        file = func_0204d2c8(archive);
    }
    OS_RestoreIrq(irq);
    if (file != 0) {
        func_0204d22c(file);
    }
    return unlocked;
}
