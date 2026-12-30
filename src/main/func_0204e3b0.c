typedef struct {
    char pad0[0x10];
    unsigned int flags;
} Archive;

typedef struct {
    char pad0[8];
    Archive *archive;
    unsigned int flags;
} File;

extern int OS_DisableIrq(void);
extern int OS_RestoreIrq(int state);

static inline int isBusy(const File *file) {
    return (file->flags & 1) ? 1u : 0u;
}

void func_0204e3b0(File *file) {
    int state = OS_DisableIrq();

    if (isBusy(file)) {
        file->flags |= 2;
        file->archive->flags |= 0x20;
    }
    OS_RestoreIrq(state);
}
