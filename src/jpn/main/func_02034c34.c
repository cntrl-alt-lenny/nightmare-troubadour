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
    u16 texDictOffset;
    u16 plttDictOffset;
    G3dDictionary materials;
} G3dMaterialSet;

typedef struct {
    u16 listOffset;
    u8 count;
    u8 flags; /* bit 0: bound */
} G3dBindList;

typedef struct {
    u8 pad0[0x14];
    u32 unk14;
    u8 pad18[0xC];
    int unk24;
    int unk28;
} G3dMaterial;

void func_02034c34(G3dMaterialSet *materials, G3dBindList *list) {
    u8 *indices = (u8 *)materials + list->listOffset;
    u32 i;

    for (i = 0; i < list->count; i++) {
        G3dDictEntries *entries =
            (G3dDictEntries *)((u8 *)&materials->materials + materials->materials.entriesOffset);
        u32 *offset = (u32 *)(entries->data + entries->entrySize * indices[i]);
        G3dMaterial *material = (G3dMaterial *)((u8 *)materials + *offset);

        material->unk14 &= 0xc00f0000;
        material->unk24 = 0x1000;
        material->unk28 = material->unk24;
    }
    list->flags &= ~1;
}
