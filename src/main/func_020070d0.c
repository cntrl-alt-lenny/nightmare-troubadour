#include <nitro/fs.h>
#include "game/fs_file.h"

int func_020070d0(const char *name) {
    FsFile file;
    int opened;

    FS_InitFile(&file);
    opened = FS_OpenFile(&file, name);
    if (opened) {
        FS_CloseFile(&file);
    }
    return opened;
}
