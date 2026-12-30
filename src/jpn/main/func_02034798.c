#include "../game/model_resources.h"
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern void func_02034aa0(G3dModel *model);
extern void func_02034884(G3dModel *model);

void func_02034798(ModelSet *set) {
    u32 i;

    for (i = 0; i < set->models.entryCount; i++) {
        G3dDictEntries *entries =
            (G3dDictEntries *)((u8 *)&set->models + set->models.entriesOffset);
        u32 offset = *(u32 *)(entries->data + entries->entrySize * i);
        void *model = (u8 *)set + offset;

        func_02034aa0(model);
        func_02034884(model);
    }
}
