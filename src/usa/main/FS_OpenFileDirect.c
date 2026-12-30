#include "../game/file_system.h"

#include <nitro/fs_inner.h>

extern int func_0204d0b0(struct FsFile *file, int command);

int FS_OpenFileDirect(FsFile *file, FSArchive *archive, int start, int end, int id) {
    file->archive = archive;
    file->arg.openDirect.id = id;
    file->arg.openDirect.top = start;
    file->arg.openDirect.bottom = end;
    if (func_0204d0b0(file, 7) == 0) {
        return 0;
    }
    file->flags |= 16;
    file->flags &= ~32;
    return 1;
}
