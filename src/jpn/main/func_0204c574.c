#include "../game/file_system.h"

int func_0204c574(FsFile *file) {
    FsDirEntry *entry = file->arg.readDir.entry;
    TableCursor cursor;
    u16 dirId;
    u8 header;

    cursor.archive = file->archive;
    cursor.pos = (char *)file->open.directory.next.position;
    func_0204c824(&cursor, &header, 1);
    entry->nameLength = header & 0x7f;
    entry->isDirectory = (header >> 7) & 1;
    if (entry->nameLength == 0) {
        return 1;
    }
    if (file->arg.readDir.skipName == 0) {
        func_0204c824(&cursor, entry->name, entry->nameLength);
        entry->name[entry->nameLength] = 0;
    } else {
        cursor.pos += entry->nameLength;
    }
    if (entry->isDirectory != 0) {
        func_0204c824(&cursor, &dirId, 2);
        entry->id.dir.archive = file->archive;
        entry->id.dir.dirId = dirId & 0xfff;
        entry->id.dir.fileId = 0;
        entry->id.dir.position = 0;
    } else {
        entry->id.file.archive = file->archive;
        entry->id.file.fileId = file->open.directory.next.fileId;
        file->open.directory.next.fileId++;
    }
    file->open.directory.next.position = (unsigned int)cursor.pos;
    return 0;
}
