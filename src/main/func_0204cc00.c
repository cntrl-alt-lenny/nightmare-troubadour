typedef struct Archive {
    unsigned int unk0;
} Archive;

typedef struct DirEntry {
    Archive *archive;
    union {
        unsigned int fileId;
        unsigned short dirId;
    } id;
    int unk8;
    int isDirectory;
    unsigned int nameLength;
    char name[0x80];
} DirEntry;

typedef struct PathOutput {
    char *buffer;
    unsigned int capacity;
    unsigned short size;
    unsigned short dirId;
} PathOutput;

typedef struct File {
    char pad0[8];
    Archive *archive;
    unsigned int flags;
    char pad10[0xc];
    union {
        unsigned int fileId;
        struct {
            Archive *archive;
            unsigned short dirId;
            unsigned short unk22;
            unsigned int unk24;
            unsigned int parent;
        } dir;
    } open;
    union {
        struct {
            DirEntry *entry;
            int skipName;
        } readDir;
        PathOutput path;
        char pad0[0x18];
    } arg;
} File;

extern const char data_020939fc[];
extern void FS_InitFile(void *file);
extern int func_0204d458(File *file, int dirId);
extern int FSi_TranslateCommand(File *file, int command);
extern void MI_CpuCopyBytes(const void *src, void *dst, unsigned int size);

static inline int isDirectory(File *file) {
    if (file->flags & 0x20) {
        return 1;
    } else {
        return 0;
    }
}

int func_0204cc00(File *file) {
    DirEntry entry;
    File ctx;
    Archive *archive;
    PathOutput *out;
    unsigned int dirId;
    unsigned int fileId;
    char *buffer;
    unsigned int size;
    unsigned int parent, length, pos, len;

    archive = file->archive;
    out = &file->arg.path;
    FS_InitFile(&ctx);
    ctx.archive = file->archive;
    if (isDirectory(file) != 0U) {
        dirId = file->open.dir.dirId;
        fileId = 0x10000;
    } else {
        fileId = file->open.fileId;
        if (out->size) {
            dirId = out->dirId;
        } else {
            unsigned int i = 0, count = 0;

            dirId = 0x10000;
            do {
                func_0204d458(&ctx, i);
                if (i == 0) {
                    count = ctx.open.dir.parent;
                }
                ctx.arg.readDir.entry = &entry;
                ctx.arg.readDir.skipName = 1;
                while (FSi_TranslateCommand(&ctx, 3) == 0) {
                    if (entry.isDirectory == 0 && entry.id.fileId == fileId) {
                        dirId = ctx.open.dir.dirId;
                        break;
                    }
                }
                if (dirId != 0x10000) {
                    break;
                }
                i++;
            } while (i < count);
        }
    }
    if (dirId == 0x10000) {
        out->size = 0;
        return 1;
    }
    if (out->size == 0) {
        length = 0;
        if (archive->unk0 <= 0xff) {
            length += 1;
        } else if (archive->unk0 <= 0xff00) {
            length += 2;
        } else {
            length += 3;
        }
        length += 2;
        if (fileId != 0x10000) {
            length += entry.nameLength;
        }
        parent = dirId;
        if (dirId != 0) {
            func_0204d458(&ctx, dirId);
            do {
                func_0204d458(&ctx, ctx.open.dir.parent);
                ctx.arg.readDir.entry = &entry;
                ctx.arg.readDir.skipName = 1;
                while (FSi_TranslateCommand(&ctx, 3) == 0) {
                    if (entry.isDirectory != 0 && entry.id.dirId == parent) {
                        length += entry.nameLength + 1;
                        break;
                    }
                }
                parent = ctx.open.dir.dirId;
            } while (parent != 0);
        }
        out->size = length + 1;
        out->dirId = dirId;
    }
    buffer = out->buffer;
    if (buffer == 0) {
        return 0;
    }
    size = out->size;
    if (out->capacity < size) {
        return 1;
    }
    pos = 0;
    if (archive->unk0 <= 0xff) {
        len = 1;
    } else if (archive->unk0 <= 0xff00) {
        len = 2;
    } else {
        len = 3;
    }
    MI_CpuCopyBytes(archive, buffer, len);
    pos += len;
    MI_CpuCopyBytes(data_020939fc, buffer + pos, 2);
    func_0204d458(&ctx, dirId);
    if (fileId != 0x10000) {
        ctx.arg.readDir.entry = &entry;
        ctx.arg.readDir.skipName = 0;
        while (FSi_TranslateCommand(&ctx, 3) == 0) {
            if (entry.isDirectory == 0 && entry.id.fileId == fileId) {
                break;
            }
        }
        len = entry.nameLength + 1;
        MI_CpuCopyBytes(entry.name, buffer + size - len, len);
        size -= len;
    } else {
        *(buffer + size - 1) = 0;
        size--;
    }
    if (dirId != 0) {
        do {
            func_0204d458(&ctx, ctx.open.dir.parent);
            ctx.arg.readDir.entry = &entry;
            ctx.arg.readDir.skipName = 0;
            *(buffer + size - 1) = '/';
            size--;
            while (FSi_TranslateCommand(&ctx, 3) == 0) {
                if (entry.isDirectory != 0 && entry.id.dirId == dirId) {
                    len = entry.nameLength;
                    MI_CpuCopyBytes(entry.name, buffer + size - len, len);
                    size -= len;
                    break;
                }
            }
            dirId = ctx.open.dir.dirId;
        } while (dirId != 0);
    }
    return 0;
}
