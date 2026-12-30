#include <nnsys/fnd_heap.h>
#include "../game/library_objects.h"
#include "../game/main_shared.h"
#include "../game/ov000_shared.h"

extern void *func_02006cbc(const char *path, int mode);
extern unsigned char func_ov000_021b6eac(G3dResFile *file);
extern void func_02007488(void *arg0, int arg1);
extern void func_020350d8(G3dRenderObj *render, G3dAnmObj *obj);

static inline void *AllocClear(int size) {
    void *block = NNS_FndAllocFromExpHeapEx(data_020956a4.unk2c, size, 4);

    if (block != 0) {
        func_02007488(block, 0);
    }
    return block;
}

int func_ov000_021b6d78(Ov000_021b8e24 *arg0) {
    G3dResFile *file;
    int count;
    G3dModel **unk8;
    G3dRenderObj *unk10;
    void *unk14;
    int i;
    Ov000Unk **objs;
    int *ids;
    Ov015WorkPartC9C *out;

    *arg0->unk4 = func_02006cbc(arg0->unk0, 4);
    file = *arg0->unk4;
    unk8 = arg0->unk8;
    objs = arg0->unkC;
    unk10 = arg0->unk10;
    unk14 = arg0->unk14;
    ids = arg0->unk18;
    out = arg0->unk20;
    count = func_ov000_021b6eac(file);
    for (i = 0; i < count; i++) {
        void *res;

        *objs = AllocClear(sizeof(Ov000Unk));
        func_ov000_021b6d40(*objs);
        res = func_ov000_021b6edc(file, i, &unk8[*ids], &(*objs)->unk0, unk14);
        if (arg0->unk1c_0 == 0) {
            func_020350d8(&unk10[*ids], (*objs)->unk0);
        }
        if (arg0->unk20 != 0) {
            out->unk0 = *objs;
            out->unk4 = res;
            out++;
        }
        objs++;
        ids++;
    }
    return count;
}
