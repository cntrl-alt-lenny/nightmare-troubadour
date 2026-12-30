#include "../game/file_system.h"

int Fs_RejectRomWrite(FSArchive *archive, const void *src, unsigned int offset, int size) {
    return 1;
}
