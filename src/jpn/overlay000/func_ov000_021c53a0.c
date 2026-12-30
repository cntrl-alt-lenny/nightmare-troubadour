#include <nitro/os_format.h>
#include "../game/library_objects.h"
#include "../game/ov000_shared.h"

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

extern const char data_ov000_0226f4d4[];
extern const char data_ov000_0226f4e0[];
extern const char data_ov000_0226f4ec[];
extern const char data_ov000_0226f4f8[];
extern const char data_ov000_0226f508[];

extern void *func_ov000_021b6e4c(const char *path);
extern void *NNS_G3dGetMdlSet(G3dResFile *file);
extern void func_02035268(G3dRenderObj *object, G3dModel *model);
extern void G3d_SetAllCullModes(G3dModel *model, int cull);
extern void G3d_SetAllLightMasks(G3dModel *model, int lights);

static inline void *GetDictData(const G3dDict *dict, u32 index) {
    G3dDictEntryHeader *header = (G3dDictEntryHeader *)((u8 *)dict + dict->ofsEntry);

    return header->data + header->sizeUnit * index;
}

static inline void *GetModel(G3dMdlSet *set, u32 index) {
    return (u8 *)set + *(u32 *)GetDictData(&set->dict, index);
}

void func_ov000_021c53a0(Ov000_021c798c *arg0, const char *name) {
    char text[0x20];

    func_ov000_021c5534((Ov000_021c798c *)arg0);
    OS_SPrintf(text, data_ov000_0226f4d4, name);
    arg0->unk0 = func_ov000_021b6e4c(text);
    arg0->unk18 = GetModel(NNS_G3dGetMdlSet(arg0->unk0), 0);
    func_02035268(&arg0->unk1c, arg0->unk18);
    G3d_SetAllCullModes(arg0->unk18, 3);
    {
    int zero[2] = {0, 0};
    Ov000_021b8e24 first;
    Ov000_021b8e24 second;

    OS_SPrintf(text, data_ov000_0226f4e0, name);
    func_ov000_021b7abc(&first);
    first.unk0 = text;
    first.unk4 = &arg0->unk4[0];
    first.unk8 = &arg0->unk18;
    first.unkC = &arg0->unkC[0];
    first.unk10 = &arg0->unk1c;
    first.unk18 = zero;
    func_ov000_021b6c78(&first);

    switch (data_ov000_02272b04.unk40) {
    case 0:
        OS_SPrintf(text, data_ov000_0226f4ec, name);
        break;
    case 1:
    case 2:
        OS_SPrintf(text, data_ov000_0226f4f8, name);
        break;
    case 3:
    case 4:
        OS_SPrintf(text, data_ov000_0226f508, name);
        break;
    }

    func_ov000_021b7abc(&second);
    second.unk0 = text;
    second.unk4 = &arg0->unk4[1];
    second.unk8 = &arg0->unk18;
    second.unkC = &arg0->unkC[2];
    second.unk10 = &arg0->unk1c;
    second.unk18 = zero;
    func_ov000_021b6c78(&second);
    }
    G3d_SetAllLightMasks(arg0->unk18, 7);
}
