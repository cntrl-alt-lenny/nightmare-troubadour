#include <nitro/mi.h>
#include "../game/ov000_object.h"
#include "../game/ov000_shared.h"
#include "../game/library_objects.h"

typedef unsigned int u32;
typedef struct G3dResFile G3dResFile;

typedef struct {
    char pad0[0xe];
    unsigned short ofsEntry;
} G3dMdlSet;

typedef struct {
    char pad0[0xc];
    u32 unkc;
} ModelSetEntry;

extern const char data_ov000_02254a18[];
extern void *func_ov000_021b6e4c(const char *path);
extern void *NNS_G3dGetMdlSet(G3dResFile *file);
extern void func_02035268(G3dRenderObj *object, G3dModel *model);
struct MtxFx33;
extern void MTX_Identity33_(struct MtxFx33 *dst);

void func_ov000_021b8058(Ov000Object *obj, Ov000Texture *arg1) {
    G3dMdlSet *set;
    ModelSetEntry *entry;
    G3dResFile *file = func_ov000_021b6e4c(data_ov000_02254a18);
    MI_CpuClear32(obj, 0xb8); /* Stop before the callback and motion fields. */
    obj->unkB0 = file;
    set = NNS_G3dGetMdlSet(file);
    entry = (ModelSetEntry *)((char *)set + set->ofsEntry);
    obj->unk54 = (char *)set + entry->unkc;
    if (arg1) {
        func_ov000_021b6e88(obj->unk54, arg1, 0, 0);
        obj->unk58 = arg1;
        obj->unkB4_1 = 1;
    }
    func_02035268(&obj->render, obj->unk54);
    obj->unk5c = 0x8000;
    obj->unk60 = 0x8000;
    MTX_Identity33_((struct MtxFx33 *)obj->unk70);
}
