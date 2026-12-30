#include "game/library_objects.h"
#include "game/main_shared.h"
#include "game/ov016_shared.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 sizeUnit;
    u16 ofsName;
    u8 data[4];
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

extern Ov016Work data_ov016_02269080;
extern Ov016Record data_ov016_02262f4c[];
extern HeapInfo data_02096f64;
extern void func_0203a608(G3dResFile *file);
extern void func_02007320(void *p);
extern void NNS_FndFreeToExpHeap(char *o, void *p);
extern void *func_ov000_021b8ff8(const char *path);
extern unsigned char func_ov000_021b8f6c(G3dResFile *file);
extern void *NNS_G3dGetMdlSet(G3dResFile *file);
extern void func_020373f4(Ov016RenderObj *obj, void *model);

static inline void *GetDictData(const G3dDict *dict, u32 index) {
    G3dDictEntryHeader *header = (G3dDictEntryHeader *)((u8 *)dict + dict->ofsEntry);

    return header->data + header->sizeUnit * index;
}

static inline void *GetModel(G3dMdlSet *set, u32 index) {
    return (u8 *)set + *(u32 *)GetDictData(&set->dict, index);
}

void func_ov016_022606c8(int index) {
    Ov016Work *work = &data_ov016_02269080;
    Ov016Record *record = &data_ov016_02262f4c[work->unk898_0];
    int first = work->unk898_20;
    int i;
    G3dResFile *old;
    G3dResFile *file;
    int count;

    func_0203a608(work->unk670);
    old = work->unk670;
    func_02007320(old);
    NNS_FndFreeToExpHeap(data_02096f64.unk2c, old);
    file = func_ov000_021b8ff8(record->unk8[index]);
    count = func_ov000_021b8f6c(file);
    work->unk670 = file;
    for (i = first; i < first + count; i++) {
        work->unk5e8[i] = GetModel(NNS_G3dGetMdlSet(file), i - first);
        func_020373f4(&work->unk0[i], work->unk5e8[i]);
    }
}
