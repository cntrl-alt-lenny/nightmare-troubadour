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
    u32 materialOffset; /* to the G3dMaterialSet, from the model */
} G3dModel;

typedef struct {
    u16 texDictOffset;
    u16 plttDictOffset;
    G3dDictionary materials;
} G3dMaterialSet;

typedef struct {
    u16 listOffset;
    u8 count;
    u8 flags; /* bit 0: bound */
} G3dBindList;

extern void func_02034c34(G3dMaterialSet *materials, G3dBindList *list);

void func_02034aa0(G3dModel *model) {
    G3dMaterialSet *materials = (G3dMaterialSet *)((u8 *)model + model->materialOffset);
    G3dDictionary *dict = (G3dDictionary *)((u8 *)materials + materials->texDictOffset);
    u32 i;

    for (i = 0; i < dict->entryCount; i++) {
        G3dDictEntries *entries = (G3dDictEntries *)((u8 *)dict + dict->entriesOffset);
        G3dBindList *list = (G3dBindList *)(entries->data + entries->entrySize * i);

        if (list->flags & 1) {
            func_02034c34(materials, list);
        }
    }
}
