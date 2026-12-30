typedef struct {
    char pad0[0x20];
    int top;
    int bottom;
    int position;
} File;

int func_0204e334(File *file, int offset, int origin) {
    switch (origin) {
    case 0:
        offset += file->top;
        break;
    case 1:
        offset += file->position;
        break;
    case 2:
        offset += file->bottom;
        break;
    default:
        return 0;
    }
    if (offset < file->top) {
        offset = file->top;
    }
    if (offset > file->bottom) {
        offset = file->bottom;
    }
    file->position = offset;
    return 1;
}
