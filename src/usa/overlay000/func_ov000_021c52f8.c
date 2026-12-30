#include "../game/ov000_shared.h"
#include <nitro/mi.h>
#include "../game/model_globals.h"
#include "../game/model_matrices.h"
#include <nitro/vec.h>

extern const Vec3 data_ov000_022714a4;

extern void func_02041500(struct MtxFx33 *, int, int);
extern void func_02035608(const Vec3 *src);
extern void func_02035630(const Vec3 *src);
extern void NNS_G3dGlbFlushP(void);
extern void func_02037ed8(G3dRenderObj *obj);

void func_ov000_021c52f8(Ov000_021c7654 *arg0, int x, int y, int unused) {
    Ov000_0225dcc4 *state = &data_ov000_02274ce4;
    int index;

    if (arg0->unk0 == 0) {
        return;
    }
    index = state->unk48;
    func_ov000_021b6bec(arg0->unkC[index], 1);
    func_ov000_021b6bd4(arg0->unkC[index], 1);
    func_ov000_021b6c40(arg0->unkC[index]);
    func_ov000_021b6bec(arg0->unk14, 1);
    func_ov000_021b6bd4(arg0->unk14, 1);
    func_ov000_021b6c40(arg0->unk14);
    {
        Vec3 scale = data_ov000_022714a4;
        Vec3 pos = {0, 0, 0};
        int rotation[9];

        pos.x = x << 12;
        pos.y = y << 12;
        func_02041500((struct MtxFx33 *)rotation, 0xfc2, -0x2c7);
        MI_Copy36B(rotation, &gG3dGlobal_ModelRotation);
        gG3dGlobal.flags &= ~0xa4;
        func_02035608(&scale);
        func_02035630(&pos);
        NNS_G3dGlbFlushP();
        func_02037ed8(&arg0->unk1C);
    }
}
