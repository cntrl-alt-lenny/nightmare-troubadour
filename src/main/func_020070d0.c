typedef struct FSFile {
    unsigned int pad0[0x12];
} FSFile;

extern void FS_InitFile(void *file);
extern int FS_OpenFile(void *file, const char *name);
extern int FS_CloseFile(void *arg);

int func_020070d0(const char *name) {
    FSFile file;
    int opened;

    FS_InitFile(&file);
    opened = FS_OpenFile(&file, name);
    if (opened) {
        FS_CloseFile(&file);
    }
    return opened;
}
