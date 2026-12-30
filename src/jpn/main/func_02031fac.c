typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x58];
    u8 *unk58;
} FsArchive;

typedef struct {
    u8 pad0[8];
    FsArchive *archive;
    u8 padC[0x14];
    u32 top;
    u8 pad24[0x1c];
} FsFile;

extern void FS_InitFile(void *file);
extern int FS_OpenFile(void *file, const char *name);
extern int FS_CloseFile(void *file);

void *func_02031fac(const char *path) {
    FsFile file;
    void *result = 0;

    FS_InitFile(&file);
    if (FS_OpenFile(&file, path) != 0) {
        result = file.archive->unk58 + file.top;
        FS_CloseFile(&file);
    }
    return result;
}
