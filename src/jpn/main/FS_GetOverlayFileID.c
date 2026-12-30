#include "../game/file_archives.h"
#include "../game/file_system.h"

/* FS_GetOverlayFileID: the archive and number of an overlay's file. */

FsFileId FS_GetOverlayFileID(const FsOverlayInfo *info) {
    FsFileId id;

    id.archive = &gFsRomArchive;
    id.fileId = info->fileId;
    return id;
}
