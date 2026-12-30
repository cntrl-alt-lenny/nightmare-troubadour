#include "game/fs_file.h"
typedef FsFile File;

/* Whether the file exists. */
int File_Exists(const char *path) {
    File file;
    int opened;

    FS_InitFile(&file);
    opened = FS_OpenFile(&file, path);
    if (opened != 0) {
        FS_CloseFile(&file);
    }
    return opened;
}
