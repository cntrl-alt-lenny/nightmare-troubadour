#include "../game/library_objects.h"
#include <nitro/mi.h>
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    char pad0[8];
    G3dDictionary unk8;
} MaterialAnm;

typedef struct {
    char pad0[4];
    G3dDictionary unk4;
} MaterialSet;

typedef struct {
    char pad0[8];
    u32 unk8;
    char padC[0xb];
    u8 unk17;
    u8 unk18;
} Model;

typedef struct AnmObj {
    int unk0;
    int unk4;
    void *unk8;
    void *unkC;
    struct AnmObj *next;
    char pad14[5];
    u8 unk19;
    u16 unk1A[];
} AnmObj;

extern void *data_02091e58;

extern int func_02038c7c(const G3dDictionary *dict, const G3dResName *name);

static inline G3dResName *GetDictName(G3dDictionary *dict, u32 index) {
    G3dDictEntries *entries = (G3dDictEntries *)((u8 *)dict + dict->entriesOffset);

    return (G3dResName *)((u8 *)entries + entries->namesOffset) + index;
}

void func_0203a8c8(AnmObj *obj, MaterialAnm *anm, Model *model) {
    MaterialSet *materials = (MaterialSet *)((u8 *)model + model->unk8);
    u32 i;

    obj->unkC = data_02091e58;
    obj->unk19 = model->unk18;
    MI_CpuClear16(obj->unk1A, obj->unk19 * sizeof(u16));
    for (i = 0; i < anm->unk8.entryCount; i++) {
        int index = func_02038c7c(&materials->unk4, GetDictName(&anm->unk8, i));

        if (index >= 0) {
            obj->unk1A[index] = i | 0x100;
        }
    }
}
