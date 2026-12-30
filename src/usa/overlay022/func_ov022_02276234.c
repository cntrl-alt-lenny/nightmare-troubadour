#include <nitro/os_format.h>
#include <nnsys/fnd_heap.h>
#include "../game/library_objects.h"
#include "../game/main_shared.h"
#include "../game/ov022_shared.h"
#include "../game/ov000_shared.h"
#include "../game/object3d.h"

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

extern const char data_ov022_0227ea88[];
extern const char data_ov022_0227ea94[];

extern void func_ov022_02276340(Ov022_0225f320 *arg0);
extern void *func_ov000_021b6f4c(const char *path);
extern void *NNS_G3dGetMdlSet(G3dResFile *file);
extern void func_020352a8(G3dRenderObj *object, G3dModel *model);
extern void G3d_SetAllCullModes(G3dModel *model, int cull);
extern void *func_02006cbc(const char *path, int mode);
extern void *func_02038f98(void *file);
typedef struct AnmSet AnmSet;
extern void *func_02038fb4(AnmSet *set, u32 index);
extern int func_020353bc(const u8 *anm, const Model *model);
extern void func_02007488(void *arg0, int arg1);
extern void func_02035310(G3dAnmObj *obj, struct G3dAnmData *header, void *model, void *texture);
extern void func_020350d8(G3dRenderObj *render, G3dAnmObj *obj);
extern void G3d_SetAllLightMasks(G3dModel *model, int lights);

static inline void *GetDictData(const G3dDict *dict, u32 index) {
    G3dDictEntryHeader *header = (G3dDictEntryHeader *)((u8 *)dict + dict->ofsEntry);

    return header->data + header->sizeUnit * index;
}

static inline void *GetModel(G3dMdlSet *set, u32 index) {
    return (u8 *)set + *(u32 *)GetDictData(&set->dict, index);
}

static inline void *AllocCleared(int size, int align) {
    void *p = NNS_FndAllocFromExpHeapEx(data_020956a4.unk2c, size, align);

    if (p != 0) {
        func_02007488(p, 0);
    }
    return p;
}

void func_ov022_02276234(Ov022_0225f320 *arg0, const char *name) {
    char text[0x20];
    void *animation;

    func_ov022_02276340(arg0);
    OS_SPrintf(text, data_ov022_0227ea88, name);
    arg0->unk0 = func_ov000_021b6f4c(text);
    arg0->unkC = GetModel(NNS_G3dGetMdlSet(arg0->unk0), 0);
    func_020352a8(&arg0->unk10, arg0->unkC);
    G3d_SetAllCullModes(arg0->unkC, 3);
    OS_SPrintf(text, data_ov022_0227ea94, name);
    arg0->unk4 = func_02006cbc(text, 4);
    animation = func_02038fb4(func_02038f98(arg0->unk4), 0);
    arg0->unk8 = AllocCleared(func_020353bc(animation, (const Model *)arg0->unkC), 0x10);
    func_02035310(arg0->unk8, animation, arg0->unkC, 0);
    func_020350d8(&arg0->unk10, arg0->unk8);
    G3d_SetAllLightMasks(arg0->unkC, 3);
}
