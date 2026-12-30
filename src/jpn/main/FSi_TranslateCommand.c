#include "../game/file_system.h"
#include <nitro/fs_inner.h>
#include <nitro/os_sync.h>

extern void func_0204ca64(struct FsFile *file, int result);

extern int (*data_02066d60[])(FsFile *file);
extern int OS_DisableIrq(void);
extern int OS_RestoreIrq(int state);

static inline int is_sync(FsFile *file) {
    if (file->flags & 4) {
        return 1;
    } else {
        return 0;
    }
}

static inline int is_waiting(FSArchive *archive) {
    if (archive->flags & 0x200) {
        return 1;
    } else {
        return 0;
    }
}

int FSi_TranslateCommand(FsFile *file, int command) {
    int result;
    FSArchive *archive = file->archive;
    unsigned int bit = 1u << command;

    if (is_sync(file) != 0U) {
        archive->flags |= 0x200;
    } else {
        archive->flags |= 0x100;
    }
    if (archive->modeBits & bit) {
        result = ((FsArchiveProc *)archive->procHandler)(file, command);
        switch (result) {
        case 0:
        case 1:
        case 4:
            file->result = result;
            break;
        case 8:
            archive->modeBits &= ~bit;
            result = 7;
            break;
        }
    } else {
        result = 7;
    }
    if (result == 7) {
        result = data_02066d60[command](file);
    }
    if (result == 6) {
        if (is_sync(file) != 0U) {
            int irq = OS_DisableIrq();

            while (is_waiting(archive) != 0U) {
                OS_SleepThread(&archive->syncQueue.waiting);
            }
            result = file->result;
            OS_RestoreIrq(irq);
        }
    } else if (is_sync(file) != 0U) {
        archive->flags &= ~0x200;
        file->result = result;
    } else {
        archive->flags &= ~0x100;
        func_0204ca64(file, result);
    }
    return result;
}
