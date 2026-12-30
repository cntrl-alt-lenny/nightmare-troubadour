typedef struct {
    char pad0[0xc];
    unsigned int flags;
    char pad10[0x14];
    int bottom;
    int position;
    void *buffer;
    int requested;
    int size;
} File;

extern int FSi_SendCommand(File *file, int command);
extern int FS_WaitAsync(File *file);

int func_0204e67c(File *file, void *buffer, int size, int async) {
    int old = file->position;
    int rest = file->bottom - old;
    int requested = size;

    if (size > rest) {
        size = rest;
    }
    if (size < 0) {
        size = 0;
    }
    file->buffer = buffer;
    file->requested = requested;
    file->size = size;
    if (!async) {
        file->flags |= 4;
    }
    FSi_SendCommand(file, 0);
    if (!async) {
        if (FS_WaitAsync(file)) {
            size = file->position - old;
        } else {
            size = -1;
        }
    }
    return size;
}
