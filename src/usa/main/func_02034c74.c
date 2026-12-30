#include "../game/library_objects.h"
#include "game/types.h"

void func_02034c74(G3dMaterialSet *materials, G3dBindList *list) {
    u8 *indices = (u8 *)materials + list->listOffset;
    u32 i;

    for (i = 0; i < list->count; i++) {
        G3dDictEntries *entries =
            (G3dDictEntries *)((u8 *)&materials->materials + materials->materials.entriesOffset);
        u32 *offset = (u32 *)(entries->data + entries->entrySize * indices[i]);
        G3dMaterial *material = (G3dMaterial *)((u8 *)materials + *offset);

        material->texImageParam &= 0xc00f0000;
        material->magW = 0x1000;
        material->magH = material->magW;
    }
    list->flags &= ~1;
}
