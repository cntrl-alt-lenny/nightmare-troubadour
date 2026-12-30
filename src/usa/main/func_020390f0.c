typedef struct {
    unsigned int signature;
    unsigned char pad4[8];
    unsigned short headerSize;
    unsigned short blockCount;
} G3dResFile;

typedef struct {
    unsigned char pad0[6];
    unsigned short unk6;
} G3dResDict;

typedef struct {
    unsigned short unk0;
    unsigned short unk2;
    unsigned char unk4[4];
} G3dResDictEntries;

typedef struct {
    unsigned char pad0[8];
    G3dResDict unk8;
} G3dResMdlSet;

static inline void *GetMdlSet(G3dResFile *file) {
    unsigned short headerSize = file->headerSize;
    int blockOffset = *(int *)((char *)file + headerSize);

    return (char *)file + blockOffset;
}

static inline void *GetDictData(G3dResDict *dict, int index) {
    G3dResDictEntries *entries = (G3dResDictEntries *)((char *)dict + dict->unk6);

    return entries->unk4 + entries->unk0 * index;
}

void *func_020390f0(G3dResFile *file, int index) {
    G3dResMdlSet *set = GetMdlSet(file);
    int *offset = GetDictData(&set->unk8, index);

    if (offset != 0) {
        return (char *)set + *offset;
    }
    return 0;
}
