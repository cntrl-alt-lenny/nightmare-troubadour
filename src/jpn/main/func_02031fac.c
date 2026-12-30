#include "game/fs_file.h"
#include <nitro/fs_archive.h>

/* This archive has an extra pointer at 0x58, beyond the common 0x50-byte header. */
typedef struct {
    FSArchive archive;
    unsigned char pad50[8];
    unsigned char *unk58;
} FsArchive;

void *func_02031fac(const char *path) {
    FsFile file;
    void *result = 0;

    FS_InitFile(&file);
    if (FS_OpenFile(&file, path) != 0) {
        result = ((FsArchive *)file.archive)->unk58 + file.open.file.top;
        FS_CloseFile(&file);
    }
    return result;
}
