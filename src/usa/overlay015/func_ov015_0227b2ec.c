#include "../game/model_matrices.h"
#include "../game/library_objects.h"
#include "../game/ov000_object.h"
#include <nitro/vec.h>
#include "../game/ov000_shared.h"
#include "../game/model_globals.h"

extern void func_02035608(const Vec3 *src);
extern void func_02035630(const Vec3 *src);
extern void MI_Copy36B(const void *src, void *dst);
extern void NNS_G3dGlbFlushP(void);

void func_ov015_0227b2ec(int index, Vec3 *scale, Vec3 *pos, const struct MtxFx33 *rotation) {
    func_02035608(scale);
    func_02035630(pos);
    MI_Copy36B(rotation, &gG3dGlobal_ModelRotation);
    gG3dGlobal.flags &= ~0xa4;
    NNS_G3dGlbFlushP();
    func_ov000_021b6c14(&data_ov015_022813b8[index]);
}
