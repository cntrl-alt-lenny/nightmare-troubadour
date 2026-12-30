typedef struct Archive {
    char pad0[0x28];
    char *unk28;
} Archive;

typedef struct DirPosition {
    Archive *archive;
    unsigned short dirId;
    unsigned short fileId;
    unsigned int position;
} DirPosition;

typedef struct File {
    char pad0[8];
    Archive *archive;
    char padc[0x10];
    DirPosition next;
    unsigned int parent;
    DirPosition seekDir;
} File;

typedef struct DirectoryTableEntry {
    unsigned int offset;
    unsigned short firstFile;
    unsigned short parent;
} DirectoryTableEntry;

typedef struct TableCursor {
    Archive *archive;
    char *pos;
} TableCursor;

extern void func_0204d48c(TableCursor *cursor, void *dest, int size);

int func_0204d2ec(File *file) {
    Archive *archive = file->archive;
    DirPosition *src = &file->seekDir;
    DirectoryTableEntry entry;
    TableCursor cursor;

    cursor.archive = archive;
    cursor.pos = archive->unk28 + src->dirId * 8;
    func_0204d48c(&cursor, &entry, sizeof(entry));
    file->next = *src;
    if (src->fileId == 0 && src->position == 0) {
        file->next.fileId = entry.firstFile;
        file->next.position = (unsigned int)(archive->unk28 + entry.offset);
    }
    file->parent = entry.parent & 0xfff;
    return 0;
}
