#include "../game/model_matrices.h"
#include "../game/library_objects.h"
#include "../game/ov000_object.h"
#include <nitro/vec.h>
#include "../game/ov000_shared.h"
#include "../game/model_globals.h"

extern void func_020355c8(const Vec3 *src);
extern void func_020355f0(const Vec3 *src);
extern void MI_Copy36B(const void *src, void *dst);
extern void NNS_G3dGlbFlushP(void);

void func_ov015_0227910c(int index, Vec3 *scale, Vec3 *pos, const struct MtxFx33 *rotation) {
    func_020355c8(scale);
    func_020355f0(pos);
    MI_Copy36B(rotation, &gG3dGlobal_ModelRotation);
    gG3dGlobal.flags &= ~0xa4;
    NNS_G3dGlbFlushP();
    func_ov000_021b6b14(&data_ov015_0227f178[index]);
}
