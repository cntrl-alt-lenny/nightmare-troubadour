#include "game/types.h"
#include "../game/library_objects.h"

extern void bindMdlTex_Internal_(G3dMaterialSet *materials, G3dBindList *list, G3dTex *tex, G3dTexDictData *data);

static inline void *GetEntryData(G3dDictionary *dict, u32 index) {
    G3dDictEntries *entries = (G3dDictEntries *)((u8 *)dict + dict->entriesOffset);
    return entries->data + entries->entrySize * index;
}

int func_02034b08(G3dModel *model, G3dTex *tex, u32 listIndex, u32 texIndex) {
    G3dMaterialSet *materials = (G3dMaterialSet *)((u8 *)model + model->materialOffset);
    G3dDictionary *dict = (G3dDictionary *)((u8 *)materials + materials->texDictOffset);
    G3dTexDictData *data = GetEntryData(&tex->texDict, texIndex);
    G3dBindList *list = GetEntryData(dict, listIndex);

    if (list) {
        bindMdlTex_Internal_(materials, list, tex, data);
        return 1;
    }
    return 0;
}
