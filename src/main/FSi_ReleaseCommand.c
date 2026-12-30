#include "game/file_system.h"
#include <nitro/fs_inner.h>
#include <nitro/os_sync.h>

extern int OS_DisableIrq(void);
extern void func_0204e910(FsQueueLink *link);
extern int OS_RestoreIrq(int state);

void FSi_ReleaseCommand(FsFile *file, int result) {
    int irq = OS_DisableIrq();

    func_0204e910(&file->link);
    file->flags &= ~0x4f;
    file->result = result;
    OS_WakeupThread(&file->queue.waiting);
    OS_RestoreIrq(irq);
}
