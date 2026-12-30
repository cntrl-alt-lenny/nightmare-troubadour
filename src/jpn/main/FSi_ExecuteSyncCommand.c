#include <nitro/fs_inner.h>
#include "../game/file_system.h"

extern FsFile *func_0204d2c8(FSArchive *archive);
extern void func_0204d22c(FsFile *self);

extern void func_0204ca64(struct FsFile *file, int result);

/* Runs a command in the caller's thread, then lets the archive's next one start. Returns 1 on
 * success. */
int FSi_ExecuteSyncCommand(FsFile *file) {
    int result;
    FsFile *next;

    result = FSi_TranslateCommand(file, file->command);
    func_0204ca64(file, result);
    next = func_0204d2c8(file->archive);
    if (next != 0) {
        func_0204d22c(next);
    }
    return file->result == FS_RESULT_OK;
}
