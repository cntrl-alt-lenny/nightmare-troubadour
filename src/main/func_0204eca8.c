#include "game/file_system.h"

extern int func_0204efcc(FsOverlayInfo *info);

int func_0204eca8(int processor, unsigned int id) {
    FsOverlayInfo info;

    if (FS_LoadOverlayInfo(&info, processor, id) == 0 || func_0204efcc(&info) == 0) {
        return 0;
    }
    FS_StartOverlay(&info);
    return 1;
}
