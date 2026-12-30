#include "../game/file_system.h"

extern void MI_CpuCopyBytes(const void *src, void *dst, unsigned int size); /* copies bytes */

/* Reads a table that was loaded to memory. */
int FSi_ReadMemoryCore(FSArchive *archive, void *dst, const void *source, int size) {
    MI_CpuCopyBytes(source, dst, size);
    return FS_RESULT_OK;
}
