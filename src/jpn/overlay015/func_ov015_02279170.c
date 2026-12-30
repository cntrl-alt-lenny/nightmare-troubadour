#include "../game/model_globals.h"
#include "../game/model_matrices.h"
#include <nitro/vec.h>
#include "../game/ov000_shared.h"

extern Ov000Unk *data_ov015_0227fc78[4];

extern void func_020355c8(const Vec3 *src);
extern void func_020355f0(const Vec3 *src);
extern void MI_Copy36B(const void *src, void *dst);
extern void NNS_G3dGlbFlushP(void);

void func_ov015_02279170(int index, int resource, int value, Vec3 *scale, Vec3 *pos, const struct MtxFx33 *rotation) {
    func_020355c8(scale);
    func_020355f0(pos);
    MI_Copy36B(rotation, &gG3dGlobal_ModelRotation);
    gG3dGlobal.flags &= ~0xa4;
    NNS_G3dGlbFlushP();
    func_ov000_021b6ac8(data_ov015_0227fc78[resource], value);
    func_ov000_021b6b14(&data_ov015_0227f178[index]);
}
