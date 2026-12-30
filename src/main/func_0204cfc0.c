typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Archive Archive;

typedef struct DirPosition {
    Archive *archive;
    u16 dirId;
    u16 index;
    u32 position;
} DirPosition;

typedef struct FileId {
    Archive *archive;
    u32 fileId;
} FileId;

typedef struct DirEntry {
    union {
        FileId file;
        DirPosition dir;
    } id;
    int isDirectory;
    int nameLength;
    char name[0x80];
} DirEntry;

typedef struct File {
    char pad0[8];
    Archive *archive;
    u32 flags;
    int command;
    int result;
    char pad18[4];
    DirPosition unk1c;
    int unk28;
    union {
        DirPosition seekDir;
        struct {
            DirEntry *entry;
            int skipName;
        } readDir;
        struct {
            DirPosition position;
            const unsigned char *path;
            int directory;
            void *out;
        } find;
    } arg;
} File;

extern int FSi_TranslateCommand(File *file, int command);
extern int func_0204d458(File *file, int dirId);
extern int func_0204d3f4(const unsigned char *a, const unsigned char *b, int n);

static inline int isNameChar(int c) {
    int result = 0;

    if (c != 0 && c != '/' && c != '\\') {
        result = 1;
    }
    return result;
}

int func_0204cfc0(File *file) {
    DirEntry entry;
    const unsigned char *path = file->arg.find.path;
    int directory = file->arg.find.directory;
    int needDirectory;
    int length;

    FSi_TranslateCommand(file, 2);
    for (; *path; path += *path != 0) {
        for (length = 0; isNameChar(needDirectory = path[length]); length++) {}
        if (needDirectory != 0 || directory != 0) {
            needDirectory = 1;
        }
        if (length == 0) {
            return 1;
        }
        if (path[0] == '.') {
            if (length == 1) {
                path++;
                continue;
            }
            if ((length == 2) & (path[1] == '.')) {
                if (file->unk1c.dirId != 0) {
                    func_0204d458(file, file->unk28);
                }
                path += 2;
                continue;
            }
        }
        if (length > (int)sizeof(entry.name) - 1) {
            return 1;
        }
        file->arg.readDir.entry = &entry;
        file->arg.readDir.skipName = 0;
        for (;;) {
            if (FSi_TranslateCommand(file, 3) != 0) {
                return 1;
            }
            if (needDirectory != entry.isDirectory) {
                continue;
            }
            if (length != entry.nameLength) {
                continue;
            }
            if (func_0204d3f4(path, (const unsigned char *)entry.name, length) != 0) {
                continue;
            }
            break;
        }
        if (needDirectory != 0) {
            file->arg.seekDir = entry.id.dir;
            path += length;
            FSi_TranslateCommand(file, 2);
        } else {
            if (directory != 0) {
                return 1;
            }
            *(FileId *)file->arg.find.out = entry.id.file;
            return 0;
        }
    }
    {
        int result;

        if (directory == 0) {
            result = 1;
        } else {
            *(DirPosition *)file->arg.find.out = file->unk1c;
            result = 0;
        }
        return result;
    }
}
