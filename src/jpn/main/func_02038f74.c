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
    Dict dict;
} AnmSet;

void *func_02038f74(AnmSet *set, u32 index) {
    DictEntries *entries = (DictEntries *)((u8 *)&set->dict + set->dict.entriesOffset);

    return (u8 *)set + *(u32 *)&entries->data[entries->entrySize * index];
}
