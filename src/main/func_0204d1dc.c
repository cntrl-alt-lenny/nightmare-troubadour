typedef unsigned char u8;
typedef unsigned short u16;

typedef struct Archive Archive;

typedef struct TableCursor {
    Archive *archive;
    char *pos;
} TableCursor;

typedef struct DirEntry {
    Archive *archive;
    union {
        struct {
            u16 dirId;
            u16 fileId;
            char *pos;
        } dir;
        unsigned int fileId;
    } id;
    unsigned int isDirectory;
    unsigned int nameLength;
    char name[1];
} DirEntry;

typedef struct File {
    char pad0[8];
    Archive *archive;
    char padC[0x16];
    u16 fileId;
    char *pos;
    char pad28[4];
    DirEntry *entry;
    int skipName;
} File;

extern void func_0204d48c(TableCursor *cursor, void *dest, int size);

int func_0204d1dc(File *file) {
    DirEntry *entry = file->entry;
    TableCursor cursor;
    u16 dirId;
    u8 header;

    cursor.archive = file->archive;
    cursor.pos = file->pos;
    func_0204d48c(&cursor, &header, 1);
    entry->nameLength = header & 0x7f;
    entry->isDirectory = (header >> 7) & 1;
    if (entry->nameLength == 0) {
        return 1;
    }
    if (file->skipName == 0) {
        func_0204d48c(&cursor, entry->name, entry->nameLength);
        entry->name[entry->nameLength] = 0;
    } else {
        cursor.pos += entry->nameLength;
    }
    if (entry->isDirectory != 0) {
        func_0204d48c(&cursor, &dirId, 2);
        entry->archive = file->archive;
        entry->id.dir.dirId = dirId & 0xfff;
        entry->id.dir.fileId = 0;
        entry->id.dir.pos = 0;
    } else {
        entry->archive = file->archive;
        entry->id.fileId = file->fileId;
        file->fileId++;
    }
    file->pos = cursor.pos;
    return 0;
}
