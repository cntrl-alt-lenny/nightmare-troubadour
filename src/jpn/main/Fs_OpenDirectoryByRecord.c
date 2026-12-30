#include <nitro/fs_inner.h>
#include "../game/file_system.h"

extern int func_0204d070(struct FsFile *file, int command);

int Fs_OpenDirectoryByRecord(FsFile *file, FsDirPosition *dir) {
    file->archive = dir->archive;
    file->arg.seekDir = *dir;
    if (func_0204d070(file, FS_COMMAND_SEEK_DIR) == 0) {
        return 0;
    }
    file->flags |= FS_FILE_IS_DIR;
    return 1;
}
