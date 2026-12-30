#ifndef GAME_SOUND_ARCHIVE_H_
#define GAME_SOUND_ARCHIVE_H_

#include <nitro/fs.h>

/* An open sound archive. */
typedef struct {
    unsigned char unk00[0x10];
    int symbolOffset;           /* 0x10 */
    int symbolSize;
    int infoOffset; /* 0x18 */
    int infoSize;
    int fatOffset; /* 0x20 */
    int fatSize;
    unsigned char unk28[8];
    int fileOpen;           /* 0x30 */
    unsigned char file[0x44]; /* 0x34: an open file */
    FsFileId fileId;          /* 0x78 */
    void *fat;                /* 0x80 */
    void *symbols;
    void *info;
} SndArc; /* 0x8c bytes */

extern SndArc *gSndArcCurrent;
SndArc *NNS_SndArcSetCurrent(SndArc *archive);

/* Both sets of offsets are relative to the start of archive->info. */
typedef struct {
    char unk00[8];
    int tableOffsets[8];
} SndArcInfo;

typedef struct {
    int count;
    int entryOffsets[1];   /* count offsets, zero for a missing entry */
} SndArcInfoTable;

#endif
