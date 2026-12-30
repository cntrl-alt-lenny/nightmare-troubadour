#include "../game/file_system.h"

typedef struct DirectoryTableEntry {
    unsigned int offset;
    unsigned short firstFile;
    unsigned short parent;
} DirectoryTableEntry;

int func_0204c6c4(FsFile *file) {
    FSArchive *archive = file->archive;
    FsDirPosition *src = &file->arg.seekDir;
    DirectoryTableEntry entry;
    TableCursor cursor;

    cursor.archive = archive;
    cursor.pos = (char *)archive->region2Ptr + src->dirId * 8;
    func_0204c864(&cursor, &entry, sizeof(entry));
    file->open.directory.next = *src;
    if (src->fileId == 0 && src->position == 0) {
        file->open.directory.next.fileId = entry.firstFile;
        file->open.directory.next.position = (unsigned int)((char *)archive->region2Ptr + entry.offset);
    }
    file->open.directory.parent = entry.parent & 0xfff;
    return 0;
}
