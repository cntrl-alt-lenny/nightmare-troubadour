typedef struct {
    unsigned char pad0[8];
    int tableOffsets[8];
} SndArcInfo;

typedef struct {
    unsigned int count;
    int entryOffsets[1];
} SndArcInfoTable;

typedef struct {
    unsigned char pad0[0x88];
    SndArcInfo *info;
} SndArc;

extern SndArc *gSndArcCurrent;

void *func_020408b0(int idx) {
    SndArc *archive = gSndArcCurrent;
    SndArcInfo *info = archive->info;
    int tableOffset = info->tableOffsets[7];
    SndArcInfoTable *table;
    int entryOffset;

    if (tableOffset == 0) {
        table = 0;
    } else {
        table = (SndArcInfoTable *)((char *)info + tableOffset);
    }
    if (table == 0) {
        return 0;
    }
    if (idx < 0) {
        return 0;
    }
    if ((unsigned int)idx >= table->count) {
        return 0;
    }
    entryOffset = table->entryOffsets[idx];
    info = archive->info;
    if (entryOffset == 0) {
        return 0;
    }
    return (char *)info + entryOffset;
}
