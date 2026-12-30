#include <nitro/fs_inner.h>
#include "../game/file_system.h"

extern int func_0204d0b0(struct FsFile *file, int command);

int FS_CloseFile(void *arg) {
    FsFile *file = arg;

    if (func_0204d0b0(file, FS_COMMAND_CLOSE) == 0) {
        return 0;
    }
    file->archive = 0;
    file->command = FS_COMMAND_NONE;
    file->flags &= ~(FS_FILE_IS_FILE | FS_FILE_IS_DIR);
    return 1;
}
