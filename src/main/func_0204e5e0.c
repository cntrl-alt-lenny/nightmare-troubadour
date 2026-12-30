typedef struct {
    char pad0[8];
    void *archive;
    unsigned int flags;
    char pad10[0x1c];
    int top;
    int bottom;
    int id;
} File;

extern int FSi_SendCommand(File *file, int command);

int func_0204e5e0(File *file, void *archive, int top, int bottom, int id) {
    file->archive = archive;
    file->id = id;
    file->top = top;
    file->bottom = bottom;
    if (FSi_SendCommand(file, 7) == 0) {
        return 0;
    }
    file->flags |= 0x10;
    file->flags &= ~0x20;
    return 1;
}
