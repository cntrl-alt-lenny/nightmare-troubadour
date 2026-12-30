#include <nitro/fs_inner.h>
#include "../game/file_system.h"

extern FsFile *func_0204d308(FSArchive *archive);
extern void func_0204d26c(FsFile *self);

extern void func_0204caa4(struct FsFile *file, int result);

/* Runs a command in the caller's thread, then lets the archive's next one start. Returns 1 on
 * success. */
int FSi_ExecuteSyncCommand(FsFile *file) {
    int result;
    FsFile *next;

    result = FSi_TranslateCommand(file, file->command);
    func_0204caa4(file, result);
    next = func_0204d308(file->archive);
    if (next != 0) {
        func_0204d26c(next);
    }
    return file->result == FS_RESULT_OK;
}
