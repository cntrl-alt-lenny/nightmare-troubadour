typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u8 unk0;
    u8 entryCount;
    u16 unk2;
    u16 unk4;
    u16 entriesOffset; /* from the dictionary */
} G3dDictionary;

typedef struct {
    u16 entrySize;
    u16 namesOffset;
    u8 data[4]; /* entrySize bytes for each entry */
} G3dDictEntries;

typedef struct {
    u32 unk0;
    u32 unk4;
    G3dDictionary models; /* the data of an entry is an offset from the set */
} G3dModelSet;

extern void func_02036c2c(void *obj);
extern void func_02036a10(void *obj);

void func_02036924(G3dModelSet *set) {
    u32 i;

    for (i = 0; i < set->models.entryCount; i++) {
        G3dDictEntries *entries =
            (G3dDictEntries *)((u8 *)&set->models + set->models.entriesOffset);
        u32 offset = *(u32 *)(entries->data + entries->entrySize * i);
        void *model = (u8 *)set + offset;

        func_02036c2c(model);
        func_02036a10(model);
    }
}
