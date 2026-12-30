#include "game/memory_clear.h"

typedef unsigned int u32;
typedef struct G3dResFile G3dResFile;
typedef struct Unk021b9034 Unk021b9034;

typedef struct {
    char pad0[0x54];
} RenderObj;

typedef struct {
    char pad0[0xe];
    unsigned short ofsEntry;
} G3dMdlSet;

typedef struct {
    char pad0[0xc];
    u32 unkc;
} ModelSetEntry;

typedef struct {
    RenderObj obj;
    void *model;
    Unk021b9034 *unk58;
    int unk5c, unk60;
    char pad64[0xc];
    int unk70[9];
    char pad94[0x1c];
    G3dResFile *unkb0;
    u32 unkb4_0 : 1;
    u32 unkb4_1 : 1;
} Unk021ba204;

extern const char data_ov000_02257f58[];
extern void *func_ov000_021b8ff8(const char *path);
extern void *NNS_G3dGetMdlSet(G3dResFile *file);
extern int func_ov000_021b9034(void *obj, Unk021b9034 *arg1, int arg2, int arg3);
extern void func_020373f4(void *obj, void *model);
extern void MTX_Identity33_(int *);

void func_ov000_021ba204(Unk021ba204 *obj, Unk021b9034 *arg1) {
    G3dMdlSet *set;
    ModelSetEntry *entry;
    G3dResFile *file = func_ov000_021b8ff8(data_ov000_02257f58);
    MI_CpuClear32(obj, sizeof(*obj));
    obj->unkb0 = file;
    set = NNS_G3dGetMdlSet(file);
    entry = (ModelSetEntry *)((char *)set + set->ofsEntry);
    obj->model = (char *)set + entry->unkc;
    if (arg1) {
        func_ov000_021b9034(obj->model, arg1, 0, 0);
        obj->unk58 = arg1;
        obj->unkb4_1 = 1;
    }
    func_020373f4(&obj->obj, obj->model);
    obj->unk5c = 0x8000;
    obj->unk60 = 0x8000;
    MTX_Identity33_(obj->unk70);
}
