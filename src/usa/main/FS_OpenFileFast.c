#include <nitro/fs_inner.h>
#include "../game/file_system.h"

extern int func_0204d0b0(struct FsFile *file, int command);

int FS_OpenFileFast(FsFile *file, FsFileId id) {
    if (id.archive == 0) {
        return 0;
    }
    file->archive = id.archive;
    file->arg.openById = id;
    if (func_0204d0b0(file, FS_COMMAND_OPEN_BY_ID) == 0) {
        return 0;
    }
    file->flags |= FS_FILE_IS_FILE;
    file->flags &= ~FS_FILE_IS_DIR;
    return 1;
}
