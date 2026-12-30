typedef struct {
    int unk0;
    int unk4;
} UnkOffsets_021ab294;

typedef struct {
    union {
        UnkOffsets_021ab294 *offsets;
        int *words;
    } unk0;
    char *unk4;
    char *unk8;
} UnkStruct_021ab294;

extern UnkStruct_021ab294 *data_021a99d4;

char *func_02026904(int index) {
    UnkStruct_021ab294 *files = data_021a99d4;

    /* Indexing the pairs as words keeps the original two shifts. */
    return files->unk4 + files->unk0.words[index * 2];
}
