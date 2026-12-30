typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 entrySize;
    u16 unk2;
    u8 data[4];
} DictEntries;

typedef struct {
    char pad0[6];
    u16 entriesOffset;
} Dict;

typedef struct {
    char pad0[8];
    Dict unk8;
} MaterialAnm;

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 unkC;
    u32 unk10;
} MaterialTracks;

typedef struct {
    int unk0;
    int unk4;
    MaterialAnm *unk8;
} AnmObj;

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 unkC;
} MaterialResult;

extern u32 func_0203aab8(void *anm, u32 track, u32 frame);
extern u16 func_0203a9c4(void *anm, u32 track, u32 frame);

static inline void *GetDictData(Dict *dict, u16 index) {
    DictEntries *entries = (DictEntries *)((u8 *)dict + dict->entriesOffset);

    return &entries->data[entries->entrySize * index];
}

void func_0203a838(MaterialResult *result, AnmObj *obj, u32 index) {
    MaterialAnm *anm = obj->unk8;
    u32 frame = obj->unk0 >> 12;
    MaterialTracks *tracks = GetDictData(&anm->unk8, index);
    u32 low;
    u32 high;

    low = func_0203aab8(anm, tracks->unk0, frame);
    high = func_0203aab8(anm, tracks->unk4, frame);
    result->unk4 = (result->unk4 & 0x8000) | low | (high << 16);
    high = func_0203aab8(anm, tracks->unkC, frame);
    low = func_0203aab8(anm, tracks->unk8, frame);
    result->unk8 = (result->unk8 & 0x8000) | low | (high << 16);
    result->unkC = (result->unkC & ~0x1f0000) | (func_0203a9c4(anm, tracks->unk10, frame) << 16);
}
