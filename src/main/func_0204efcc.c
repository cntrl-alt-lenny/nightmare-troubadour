typedef struct {
    void *archive;
    unsigned int fileId;
} FsFileId;

typedef struct {
    unsigned int id;
    unsigned char *ramStart;
} FsOverlayInfo;

typedef struct {
    int unk00[0x11];
} File;

extern void FS_InitFile(void *file);
extern FsFileId FS_GetOverlayFileID(const FsOverlayInfo *info);
extern int FS_OpenFileFast(void *file, FsFileId id);
extern unsigned int FSi_GetOverlayBinarySize(FsOverlayInfo *info);
extern void FS_ClearOverlayImage(FsOverlayInfo *info);
extern int func_0204e3a0(void *file, void *dst, int length);
extern int FS_CloseFile(void *file);

int func_0204efcc(FsOverlayInfo *info) {
    File file;
    int size;

    FS_InitFile(&file);
    if (!FS_OpenFileFast(&file, FS_GetOverlayFileID(info))) {
        return 0;
    }
    size = FSi_GetOverlayBinarySize(info);
    FS_ClearOverlayImage(info);
    if (size != func_0204e3a0(&file, info->ramStart, size)) {
        FS_CloseFile(&file);
        return 0;
    }
    FS_CloseFile(&file);
    return 1;
}
