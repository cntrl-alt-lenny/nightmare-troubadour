#include "../game/file_system.h"
extern int OS_DisableIrq(void);
extern int OS_RestoreIrq(int state);

static inline int isBusy(const FsFile *file) {
    return (file->flags & 1) ? 1u : 0u;
}

void func_0204d70c(FsFile *file) {
    int state = OS_DisableIrq();

    if (isBusy(file)) {
        file->flags |= 2;
        file->archive->flags |= 0x20;
    }
    OS_RestoreIrq(state);
}
