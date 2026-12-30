typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 sizeUnit;
    u16 ofsName;
    u8 data[4];
} DictEntryHeader;

typedef struct {
    u8 revision;
    u8 numEntry;
    u16 sizeDictBlk;
    u16 pad4;
    u16 ofsEntry;
} Dictionary;

typedef struct {
    char pad0[8];
    Dictionary dict;
} AnmResource;

typedef struct {
    u32 info;
    u32 offset;
} Track;

typedef struct {
    Track scaleS;
    Track scaleT;
    Track rot;
    Track transS;
    Track transT;
} SrtAnmData;

typedef struct {
    u32 flags;
    char pad4[0x14];
    int scaleS;
    int scaleT;
    u16 rotSin;
    u16 rotCos;
    int transS;
    int transT;
} MaterialResult;

extern int func_0203d09c(void *resource, u32 info, u32 offset, u32 frame);
extern u32 func_0203cf90(void *resource, u32 info, u32 offset, u32 frame);

static inline void *GetDictData(Dictionary *dict, u32 index) {
    DictEntryHeader *entry = (DictEntryHeader *)((u8 *)dict + dict->ofsEntry);
    return entry->data + entry->sizeUnit * index;
}

void func_0203ce90(void *resource, u16 index, int frame, MaterialResult *result) {
    SrtAnmData *anm = GetDictData(&((AnmResource *)resource)->dict, index);
    u32 flags = result->flags;
    int s;
    int t;
    u32 rot;

    s = func_0203d09c(resource, anm->transS.info, anm->transS.offset, frame);
    t = func_0203d09c(resource, anm->transT.info, anm->transT.offset, frame);
    if (s == 0 && t == 0) {
        flags |= 4;
    } else {
        result->transS = s;
        result->transT = t;
        flags &= ~4;
    }

    rot = func_0203cf90(resource, anm->rot.info, anm->rot.offset, frame);
    if (rot == 0x10000000) {
        flags |= 2;
    } else {
        result->rotSin = rot;
        result->rotCos = rot >> 16;
        flags &= ~2;
    }

    s = func_0203d09c(resource, anm->scaleS.info, anm->scaleS.offset, frame);
    t = func_0203d09c(resource, anm->scaleT.info, anm->scaleT.offset, frame);
    if (s == 0x1000 && t == 0x1000) {
        flags |= 1;
    } else {
        result->scaleS = s;
        result->scaleT = t;
        flags &= ~1;
    }
    result->flags = flags;
}
