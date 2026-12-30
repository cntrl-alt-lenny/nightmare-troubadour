typedef struct FileId {
    void *archive;
    unsigned int fileId;
} FileId;

typedef struct OverlayInfo {
    char pad0[0x20];
    int processor;
    int fileTop;
    int fileSize;
} OverlayInfo;

typedef struct File {
    char pad0[0x20];
    int top;
    int bottom;
    char pad28[0x20];
} File;

extern void FS_InitFile(void *file);
extern int func_0204e5e0(File *file, void *archive, int top, int bottom, int id);
extern int func_0204e3a0(void *file, void *dst, int length);
extern int FS_CloseFile(void *file);
extern FileId FS_GetOverlayFileID(const OverlayInfo *info);
extern int FS_OpenFileFast(void *file, FileId id);

int func_0204f180(OverlayInfo *info, int processor, unsigned int id, void *archive,
    unsigned int arm9Offset, unsigned int arm9Size, unsigned int arm7Offset,
    unsigned int arm7Size) {
    File file;
    unsigned int position;
    unsigned int tableOffset;
    unsigned int tableSize;

    if (processor == 0) {
        tableSize = arm9Size;
        tableOffset = arm9Offset;
    } else {
        tableSize = arm7Size;
        tableOffset = arm7Offset;
    }
    position = id * 0x20;
    if (position >= tableSize) {
        return 0;
    }
    FS_InitFile(&file);
    if (func_0204e5e0(&file, archive, tableOffset + position, tableOffset + tableSize, -1) == 0) {
        return 0;
    }
    if (func_0204e3a0(&file, info, 0x20) != 0x20) {
        FS_CloseFile(&file);
        return 0;
    }
    FS_CloseFile(&file);
    info->processor = processor;
    if (FS_OpenFileFast(&file, FS_GetOverlayFileID(info)) == 0) {
        return 0;
    }
    info->fileTop = file.top;
    info->fileSize = file.bottom - file.top;
    FS_CloseFile(&file);
    return 1;
}
