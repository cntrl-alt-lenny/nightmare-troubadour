#include "../game/file_system.h"

extern int func_0204e300(FsOverlayInfo *info);

int func_0204dfdc(int processor, unsigned int id) {
    FsOverlayInfo info;

    if (FS_LoadOverlayInfo(&info, processor, id) == 0 || func_0204e300(&info) == 0) {
        return 0;
    }
    FS_StartOverlay(&info);
    return 1;
}
