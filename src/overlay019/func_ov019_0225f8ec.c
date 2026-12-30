#include "game/ov019_shared.h"
#include "game/ov000_shared.h"
#include <nitro/mi.h>
#include "game/model_globals.h"
#include "game/model_matrices.h"
#include <nitro/vec.h>

extern const Vec3 data_ov019_0225fdfc;
extern const Vec3 data_ov019_0225fe14;

struct MtxFx33;
extern void MTX_Identity33_(struct MtxFx33 *dst);
extern void func_02037754(const Vec3 *src);
extern void func_0203777c(const Vec3 *src);
extern void NNS_G3dGlbFlushP(void);
extern void func_0203a024(G3dRenderObj *obj);

void func_ov019_0225f8ec(Ov019_0225fb00 *arg0, int unused2, int unused3, int unused4)
{
    if (arg0->unk0 == 0) {
        return;
    }
    func_ov000_021b8c98(arg0->unkC[0], 1);
    func_ov000_021b8c80(arg0->unkC[0], 1);
    func_ov000_021b8cec(arg0->unkC[0]);
    func_ov000_021b8c98(arg0->unkC[2], 1);
    func_ov000_021b8c80(arg0->unkC[2], 1);
    func_ov000_021b8cec(arg0->unkC[2]);
    {
        Vec3 scale = data_ov019_0225fdfc;
        Vec3 pos = data_ov019_0225fe14;
        int rotation[9];

        MTX_Identity33_((struct MtxFx33 *)rotation);
        MI_Copy36B(rotation, &gG3dGlobal_ModelRotation);
        gG3dGlobal.flags &= ~0xa4;
        func_02037754(&scale);
        func_0203777c(&pos);
        NNS_G3dGlbFlushP();
        func_0203a024(&arg0->unk1c);
    }
}
