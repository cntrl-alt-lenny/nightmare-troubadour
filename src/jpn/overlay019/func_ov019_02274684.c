#include "../game/ov019_shared.h"
#include "../game/ov000_shared.h"
#include <nitro/mi.h>
#include "../game/model_globals.h"
#include "../game/model_matrices.h"
#include <nitro/vec.h>

extern const Vec3 data_ov019_02274b7c;
extern const Vec3 data_ov019_02274b94;

struct MtxFx33;
extern void MTX_Identity33_(struct MtxFx33 *dst);
extern void func_020355c8(const Vec3 *src);
extern void func_020355f0(const Vec3 *src);
extern void NNS_G3dGlbFlushP(void);
extern void func_02037e98(G3dRenderObj *obj);

void func_ov019_02274684(Ov019_0225fb00 *arg0, int unused2, int unused3, int unused4)
{
    if (arg0->unk0 == 0) {
        return;
    }
    func_ov000_021b6aec(arg0->unkC[0], 1);
    func_ov000_021b6ad4(arg0->unkC[0], 1);
    func_ov000_021b6b40(arg0->unkC[0]);
    func_ov000_021b6aec(arg0->unkC[2], 1);
    func_ov000_021b6ad4(arg0->unkC[2], 1);
    func_ov000_021b6b40(arg0->unkC[2]);
    {
        Vec3 scale = data_ov019_02274b7c;
        Vec3 pos = data_ov019_02274b94;
        int rotation[9];

        MTX_Identity33_((struct MtxFx33 *)rotation);
        MI_Copy36B(rotation, &gG3dGlobal_ModelRotation);
        gG3dGlobal.flags &= ~0xa4;
        func_020355c8(&scale);
        func_020355f0(&pos);
        NNS_G3dGlbFlushP();
        func_02037e98(&arg0->unk1c);
    }
}
