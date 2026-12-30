#include <nitro/os_format.h>
#include "../game/library_objects.h"
#include "../game/ov000_shared.h"
#include "../game/ov019_shared.h"

typedef struct {
    u16 sizeUnit;
    u16 ofsName;
    u8 data[4]; /* First entry. The dictionary stores sizeUnit bytes per entry. */
} G3dDictEntryHeader;

typedef struct {
    u8 revision;
    u8 numEntry;
    u16 sizeDictBlk;
    u16 unk4;
    u16 ofsEntry;
} G3dDict;

typedef struct {
    u32 kind;
    u32 size;
    G3dDict dict;
} G3dMdlSet;

extern const char data_ov019_02276e6c[];
extern const char data_ov019_02276e78[];
extern const char data_ov019_02276e84[];

extern void *func_ov000_021b6f4c(const char *path);
extern void *NNS_G3dGetMdlSet(G3dResFile *file);
extern void func_020352a8(G3dRenderObj *object, G3dModel *model);
extern void G3d_SetAllCullModes(G3dModel *model, int cull);
extern void G3d_SetAllLightMasks(G3dModel *model, int lights);

static inline void *GetDictData(const G3dDict *dict, u32 index) {
    G3dDictEntryHeader *header = (G3dDictEntryHeader *)((u8 *)dict + dict->ofsEntry);

    return header->data + header->sizeUnit * index;
}

static inline void *GetModel(G3dMdlSet *set, u32 index) {
    return (u8 *)set + *(u32 *)GetDictData(&set->dict, index);
}

void func_ov019_0227697c(Ov019_0225fb00 *arg0, const char *name) {
    char text[0x20];

    func_ov019_02276ab4((Ov019_0225fb00 *)arg0);
    OS_SPrintf(text, data_ov019_02276e6c, name);
    arg0->unk0 = func_ov000_021b6f4c(text);
    arg0->unk18 = GetModel(NNS_G3dGetMdlSet(arg0->unk0), 0);
    func_020352a8(&arg0->unk1c, arg0->unk18);
    G3d_SetAllCullModes(arg0->unk18, 3);
    {
        int zero[2] = {0, 0};
        Ov000_021b8e24 first;
        Ov000_021b8e24 second;

        OS_SPrintf(text, data_ov019_02276e78, name);
        func_ov000_021b7bbc(&first);
        first.unk0 = text;
        first.unk4 = &arg0->unk4[0];
        first.unk8 = &arg0->unk18;
        first.unkC = &arg0->unkC[0];
        first.unk10 = &arg0->unk1c;
        first.unk18 = zero;
        func_ov000_021b6d78(&first);

        OS_SPrintf(text, data_ov019_02276e84, name);
        func_ov000_021b7bbc(&second);
        second.unk0 = text;
        second.unk4 = &arg0->unk4[1];
        second.unk8 = &arg0->unk18;
        second.unkC = &arg0->unkC[2];
        second.unk10 = &arg0->unk1c;
        second.unk18 = zero;
        func_ov000_021b6d78(&second);
    }
    G3d_SetAllLightMasks(arg0->unk18, 3);
}
