typedef unsigned short u16;

typedef struct File File;

typedef struct Archive {
    char pad0[0xc];
    u16 syncQueue;
    u16 waitQueue;
    unsigned int flags;
    char pad14[0x34];
    int (*proc)(File *file, int command);
    unsigned int procMask;
} Archive;

struct File {
    char pad0[8];
    Archive *archive;
    unsigned int flags;
    int command;
    int result;
};

extern int (*data_020679d8[])(File *file);
extern int OS_DisableIrq(void);
extern void OS_SleepThread(u16 *queue);
extern int OS_RestoreIrq(int state);
extern void FSi_ReleaseCommand(File *file, int result);

static inline int is_sync(File *file) {
    if (file->flags & 4) {
        return 1;
    } else {
        return 0;
    }
}

static inline int is_waiting(Archive *archive) {
    if (archive->flags & 0x200) {
        return 1;
    } else {
        return 0;
    }
}

int FSi_TranslateCommand(File *file, int command) {
    int result;
    Archive *archive = file->archive;
    unsigned int bit = 1 << command;

    if (is_sync(file) != 0U) {
        archive->flags |= 0x200;
    } else {
        archive->flags |= 0x100;
    }
    if (archive->procMask & bit) {
        result = archive->proc(file, command);
        switch (result) {
        case 0:
        case 1:
        case 4:
            file->result = result;
            break;
        case 8:
            archive->procMask &= ~bit;
            result = 7;
            break;
        }
    } else {
        result = 7;
    }
    if (result == 7) {
        result = data_020679d8[command](file);
    }
    if (result == 6) {
        if (is_sync(file) != 0U) {
            int irq = OS_DisableIrq();

            while (is_waiting(archive) != 0U) {
                OS_SleepThread(&archive->syncQueue);
            }
            result = file->result;
            OS_RestoreIrq(irq);
        }
    } else if (is_sync(file) != 0U) {
        archive->flags &= ~0x200;
        file->result = result;
    } else {
        archive->flags &= ~0x100;
        FSi_ReleaseCommand(file, result);
    }
    return result;
}
