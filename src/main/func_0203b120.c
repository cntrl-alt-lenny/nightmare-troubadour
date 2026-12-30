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
    char pad0[0xc];
    Dict dict;
} Resource;

void *func_0203b120(Resource *res, u32 index) {
    DictEntries *entries = (DictEntries *)((u8 *)&res->dict + res->dict.entriesOffset);

    return &entries->data[entries->entrySize * index];
}
