#include <nitro/os_sync.h>
#include <nitro/fs_archive.h>
typedef unsigned short u16;

extern int OS_DisableIrq(void);
extern int OS_RestoreIrq(int state);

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

static inline int is_suspending(FSArchive *archive) {
    if (archive->flags & 0x40) {
        return 1;
    } else {
        return 0;
    }
}

int FS_SuspendArchive(FSArchive *archive) {
    int acquired;
    int irq;

    irq = OS_DisableIrq();
    acquired = is_suspended(archive) == 0U ? 1 : 0;
    if (acquired != 0) {
        int running = is_running(archive);

        if (running != 0) {
            archive->flags |= 0x40;
            do {
                OS_SleepThread(&archive->waitQueue.waiting);
            } while (is_suspending(archive) != 0U);
        } else {
            archive->flags |= 8;
        }
    }
    OS_RestoreIrq(irq);
    return acquired;
}
