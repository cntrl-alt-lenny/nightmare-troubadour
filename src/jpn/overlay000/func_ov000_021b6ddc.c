#include <nnsys/fnd_heap.h>
#include "../game/main_shared.h"
#include "../game/object3d.h"
#include "../game/library_objects.h"
#include "../game/ov000_shared.h"

extern void *func_020390b0(G3dResFile *file, int index);
extern int func_0203537c(const u8 *anm, const G3dModel *model);
extern void func_02007458(void *arg0, int arg1);
extern void func_020352d0(G3dAnmObj *obj, struct G3dAnmData *header, void *model, void *texture);

void *func_ov000_021b6ddc(void *arg0, int arg1, G3dModel **arg2, G3dAnmObj **arg3, void *arg4) {
    void *unk = *arg2;
    void *res = func_020390b0(arg0, arg1);
    void *obj = NNS_FndAllocFromExpHeapEx(data_02095644.unk2c, func_0203537c(res, unk), 4);

    if (obj != 0) {
        func_02007458(obj, 0);
    }
    func_020352d0(obj, res, unk, arg4);
    *arg3 = obj;
    return obj;
}
