#include "../game/file_system.h"

int func_0204bef4(FsFile *file) {
    file->open.file.top = file->arg.openDirect.top;
    file->open.file.position = file->arg.openDirect.top;
    file->open.file.bottom = file->arg.openDirect.bottom;
    file->open.file.id = file->arg.openDirect.id;
    return 0;
}
