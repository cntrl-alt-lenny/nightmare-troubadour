#include "game/model_globals.h"
#include "game/model_matrices.h"
#include <nitro/vec.h>
#include "game/ov000_shared.h"

extern Ov000Unk *data_ov015_0226b018[4];

extern void func_02037754(const Vec3 *src);
extern void func_0203777c(const Vec3 *src);
extern void MI_Copy36B(const void *src, void *dst);
extern void NNS_G3dGlbFlushP(void);

void func_ov015_0226433c(int index, int resource, int value, Vec3 *scale, Vec3 *pos, const struct MtxFx33 *rotation) {
    func_02037754(scale);
    func_0203777c(pos);
    MI_Copy36B(rotation, &gG3dGlobal_ModelRotation);
    gG3dGlobal.flags &= ~0xa4;
    NNS_G3dGlbFlushP();
    func_ov000_021b8c74(data_ov015_0226b018[resource], value);
    func_ov000_021b8cc0(&data_ov015_0226a518[index]);
}
