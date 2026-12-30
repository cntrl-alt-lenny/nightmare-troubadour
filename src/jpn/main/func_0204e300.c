#include "../game/file_system.h"
int func_0204e300(FsOverlayInfo *info) {
    FsFile file;
    int size;

    FS_InitFile(&file);
    if (!FS_OpenFileFast(&file, FS_GetOverlayFileID(info))) {
        return 0;
    }
    size = FSi_GetOverlayBinarySize((unsigned char *)info);
    FS_ClearOverlayImage(info);
    if (size != FS_ReadFile(&file, info->ramStart, size)) {
        FS_CloseFile(&file);
        return 0;
    }
    FS_CloseFile(&file);
    return 1;
}
