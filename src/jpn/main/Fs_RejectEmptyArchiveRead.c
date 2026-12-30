#include "../game/file_system.h"

int Fs_RejectEmptyArchiveRead(FSArchive *archive, void *dst, unsigned int offset, int size) {
    return 1;
}
