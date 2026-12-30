#include <nnsys/fnd_heap.h>
#include "../game/library_objects.h"
#include "../game/main_shared.h"
#include "../game/ov016_shared.h"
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

extern void func_0203847c(G3dResFile *file);
extern void func_02007214(void *p);
extern void *func_ov000_021b6e4c(const char *path);
extern unsigned char func_ov000_021b6dc0(G3dResFile *file);
extern void *NNS_G3dGetMdlSet(G3dResFile *file);
extern void func_02035268(G3dRenderObj *object, G3dModel *model);

static inline void *GetDictData(const G3dDict *dict, u32 index) {
    G3dDictEntryHeader *header = (G3dDictEntryHeader *)((u8 *)dict + dict->ofsEntry);

    return header->data + header->sizeUnit * index;
}

static inline void *GetModel(G3dMdlSet *set, u32 index) {
    return (u8 *)set + *(u32 *)GetDictData(&set->dict, index);
}

void func_ov016_02275508(int index) {
    Ov016Work *work = &data_ov016_0227dec0;
    Ov016Record *record = &data_ov016_02277d70[work->unk898_0];
    int first = work->unk898_20;
    int i;
    G3dResFile *old;
    G3dResFile *file;
    int count;

    func_0203847c(work->unk670);
    old = work->unk670;
    func_02007214(old);
    NNS_FndFreeToExpHeap(data_02095644.unk2c, old);
    file = func_ov000_021b6e4c(record->unk8[index]);
    count = func_ov000_021b6dc0(file);
    work->unk670 = file;
    for (i = first; i < first + count; i++) {
        work->unk5e8[i] = GetModel(NNS_G3dGetMdlSet(file), i - first);
        func_02035268(&work->unk0[i], work->unk5e8[i]);
    }
}
