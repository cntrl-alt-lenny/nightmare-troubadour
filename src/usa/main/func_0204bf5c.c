#include "../game/file_system.h"
#include <nitro/fs_inner.h>

int func_0204bf5c(FsFile *file) {
    FSArchive *archive = file->archive;
    unsigned int id = file->arg.openById.fileId;
    unsigned int entry[2];
    TableCursor cursor;

    if (id * 8 >= archive->region1Size) {
        return 1;
    }
    cursor.archive = archive;
    cursor.pos = (char *)archive->region1Ptr + id * 8;
    func_0204c864(&cursor, entry, sizeof(entry));
    file->arg.openDirect.top = entry[0];
    file->arg.openDirect.bottom = entry[1];
    file->arg.openDirect.id = id;
    return FSi_TranslateCommand(file, 7);
}
