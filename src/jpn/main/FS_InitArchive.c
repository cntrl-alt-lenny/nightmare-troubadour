/* FS_InitArchive: clears the archive and empties its two thread queues. */
#include "../game/file_system.h"
#include <nitro/mi.h>

void FS_InitArchive(FSArchive *archive) {
    MI_CpuFill8(archive, 0, sizeof(*archive));
    archive->syncQueue.waiting = 0;
    archive->waitQueue.waiting = 0;
}
