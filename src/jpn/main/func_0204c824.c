#include <nitro/os_irq.h>
#include "../game/file_system.h"
#include <nitro/os_sync.h>

typedef int TableRead(FSArchive *archive, void *dest, const void *pos, int size);

static inline int is_waiting(FSArchive *archive) {
    if (archive->flags & 0x200) {
        return 1;
    } else {
        return 0;
    }
}

void func_0204c824(TableCursor *cursor, void *dest, int size) {
    FSArchive *archive = cursor->archive;

    archive->flags |= 0x200;
    switch (((TableRead *)archive->callbackC)(archive, dest, cursor->pos, size)) {
    case 0:
    case 1:
        archive->flags &= ~0x200;
        break;
    case 6: {
        int irq = OS_DisableIrq();

        while (is_waiting(archive) != 0U) {
            OS_SleepThread(&archive->syncQueue.waiting);
        }
        OS_RestoreIrq(irq);
        break;
    }
    }
    cursor->pos += size;
}
