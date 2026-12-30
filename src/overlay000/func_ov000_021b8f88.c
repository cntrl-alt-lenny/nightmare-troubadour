#include <nnsys/fnd_heap.h>
#include "game/main_shared.h"
#include "game/object3d.h"
#include "game/library_objects.h"
#include "game/ov000_shared.h"

extern void *func_0203b23c(G3dResFile *file, int index);
extern int func_02037508(const u8 *anm, const Model *model);
extern void func_02007564(void *arg0, int arg1);
typedef struct AnmHeader AnmHeader;
extern void func_0203745c(G3dAnmObj *obj, AnmHeader *header, void *model, void *texture);

void *func_ov000_021b8f88(void *arg0, int arg1, G3dModel **arg2, G3dAnmObj **arg3, void *arg4) {
    void *unk = *arg2;
    void *res = func_0203b23c(arg0, arg1);
    void *obj = NNS_FndAllocFromExpHeapEx(data_02096f64.unk2c, func_02037508(res, unk), 4);

    if (obj != 0) {
        func_02007564(obj, 0);
    }
    func_0203745c(obj, res, unk, arg4);
    *arg3 = obj;
    return obj;
}
