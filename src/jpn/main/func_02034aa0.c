#include "../game/library_objects.h"
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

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
