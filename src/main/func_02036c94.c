#include "game/library_objects.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u8 unk0;
    u8 entryCount;
    u16 unk2;
    u16 unk4;
    u16 entriesOffset;
} G3dDictionaryView;

typedef struct {
    u16 entrySize;
    u16 namesOffset;
    u8 data[];
} G3dDictEntriesView;

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 materialOffset;
} G3dModelView;

typedef struct {
    u16 texDictOffset;
    u16 plttDictOffset;
    G3dDictionaryView materials;
} G3dMaterialSetView;

typedef struct {
    u16 listOffset;
    u8 count;
    u8 flags;
} G3dBindListView;

typedef struct {
    u8 pad0[0x34];
    u16 plttDictOffset;
    u8 pad36[6];
    G3dDictionaryView texDict;
} G3dTexView;

typedef struct {
    u32 texImageParam;
    u32 size;
} G3dTexDictDataView;

extern void bindMdlTex_Internal_(G3dMaterialSet *materials, G3dBindList *list, G3dTex *tex, G3dTexDictData *data);

static inline void *GetEntryData(G3dDictionaryView *dict, u32 index) {
    G3dDictEntriesView *entries = (G3dDictEntriesView *)((u8 *)dict + dict->entriesOffset);
    return entries->data + entries->entrySize * index;
}

int func_02036c94(G3dModelView *model, G3dTexView *tex, u32 listIndex, u32 texIndex) {
    G3dMaterialSetView *materials = (G3dMaterialSetView *)((u8 *)model + model->materialOffset);
    G3dDictionaryView *dict = (G3dDictionaryView *)((u8 *)materials + materials->texDictOffset);
    G3dTexDictDataView *data = GetEntryData(&tex->texDict, texIndex);
    G3dBindListView *list = GetEntryData(dict, listIndex);

    if (list) {
        bindMdlTex_Internal_((G3dMaterialSet *)materials, (G3dBindList *)list, (G3dTex *)tex, (G3dTexDictData *)data);
        return 1;
    }
    return 0;
}
