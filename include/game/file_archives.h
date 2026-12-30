#ifndef GAME_FILE_ARCHIVES_H_
#define GAME_FILE_ARCHIVES_H_

#include <nitro/fs_archive.h>

/* The header of an archive file (NARC). */
typedef struct NarcHeader {
    unsigned int magic;
    unsigned short byteOrder, version;
    unsigned int size;
    unsigned short headerSize, blockCount;
} NarcHeader;

typedef struct NarcBlock {
    unsigned int magic;
    int size; /* with these two words */
} NarcBlock;

/* An archive file in memory, mounted by Archive_MountImage. */
typedef struct MountedArchive {
    FSArchive archive;
    NarcHeader *file;      /* 0x50 */
    struct NarcBlock *fat; /* 0x54 */
    char *image;           /* 0x58 */
} MountedArchive;          /* 0x5c bytes */

int Archive_MountImage(MountedArchive *self, const char *name, NarcHeader *file);

extern FSArchive *gFsArchiveList;
extern FSArchive gFsRomArchive;    /* the archive of the game card */

#endif /* GAME_FILE_ARCHIVES_H_ */
