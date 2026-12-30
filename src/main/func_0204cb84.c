typedef struct Archive {
    char pad0[0x20];
    char *unk20;
    unsigned int unk24;
} Archive;

typedef struct File {
    char pad0[8];
    Archive *archive;
    char padc[0x20];
    unsigned int unk2c;
    unsigned int unk30;
    unsigned int unk34;
} File;

typedef struct TableCursor {
    Archive *archive;
    char *pos;
} TableCursor;

extern void func_0204d48c(TableCursor *cursor, void *dest, int size);
extern int FSi_TranslateCommand(void *file, int command);

int func_0204cb84(File *file) {
    Archive *archive = file->archive;
    unsigned int id = file->unk30;
    unsigned int entry[2];
    TableCursor cursor;

    if (id * 8 >= archive->unk24) {
        return 1;
    }
    cursor.archive = archive;
    cursor.pos = archive->unk20 + id * 8;
    func_0204d48c(&cursor, entry, sizeof(entry));
    file->unk2c = entry[0];
    file->unk30 = entry[1];
    file->unk34 = id;
    return FSi_TranslateCommand(file, 7);
}
